#include "ble_module.h"
#include "config.h"
#include "sd_module.h"
#include "datetime_utils.h"

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEClient.h>
#include <BLERemoteCharacteristic.h>

static BLEClient* pClient = nullptr;
static BLERemoteCharacteristic* pWrite = nullptr;

static BLEUUID serviceUUID("0000fff0-0000-1000-8000-00805f9b34fb");
static BLEUUID charWriteUUID("0000fff2-0000-1000-8000-00805f9b34fb");
static BLEUUID charNotifyUUID("0000fff1-0000-1000-8000-00805f9b34fb");

static bool bleConnected = false;
static bool commandSent = false;

static unsigned long lastCmdTs = 0;

// buffer para resposta textual do ELM327
static String respBuffer = "";

// ----------------------
// PROCESSA RESPOSTA COMPLETA (SIMPLIFICADO)
// ----------------------
void parseELM327(String resp) {
    resp.trim();
    if (resp.length() < 4) return;

    // Velocidade 010D → 41 0D XX
    if (resp.startsWith("41 0D")) {
        int A;
        if (sscanf(resp.c_str(), "41 0D %x", &A) == 1) {
            vehicleSpeed = A;
            Serial.printf("➡️ Velocidade: %d km/h\n", vehicleSpeed);
            saveLog(vehicleSpeed, rpmValue, coolantTemp);
        }
        return;
    }

    // RPM 010C → 41 0C AA BB
    if (resp.startsWith("41 0C")) {
        int A, B;
        if (sscanf(resp.c_str(), "41 0C %x %x", &A, &B) == 2) {
            rpmValue = ((A * 256) + B) / 4;
            Serial.printf("➡️ RPM: %d rpm\n", rpmValue);
            saveLog(vehicleSpeed, rpmValue, coolantTemp);
        }
        return;
    }

    // Temperatura 0105 → 41 05 XX
    if (resp.startsWith("41 05")) {
        int A;
        if (sscanf(resp.c_str(), "41 05 %x", &A) == 1) {
            coolantTemp = A - 40;
            Serial.printf("➡️ Temperatura: %d °C\n", coolantTemp);
            saveLog(vehicleSpeed, rpmValue, coolantTemp);
        }
        return;
    }

    // Outras respostas (ATZ, ATE0, ATI, etc)
    Serial.printf("📄 Resposta: %s\n", resp.c_str());
    writeLog("Resposta ELM: " + resp);
}

// ----------------------
// CALLBACK DE NOTIFICAÇÃO
// ----------------------
static void notifyCB(BLERemoteCharacteristic* pChr, uint8_t* data, size_t len, bool isNotify) {
    if (!data || len == 0) return;

    for (size_t i = 0; i < len; i++) {
        char c = (char)data[i];

        if (c == '\r' || c == '\n' || c == '>') {
            if (respBuffer.length() > 0) {
                parseELM327(respBuffer);
                respBuffer = "";
                commandSent = false;  // Libera para próximo comando
            }
        } else {
            respBuffer += c;
        }
    }

    lastCmdTs = millis();
}

// ----------------------
// CALLBACKS DO CLIENTE
// ----------------------
class ClientCB : public BLEClientCallbacks {
    void onConnect(BLEClient*) override {
        bleConnected = true;
        Serial.println("✅ BLE conectado ao ELM327");
        writeLog("BLE conectado ao ELM327");
    }
    void onDisconnect(BLEClient*) override {
        bleConnected = false;
        commandSent = false;
        Serial.println("🔌 BLE desconectado");
        writeLog("BLE desconectado");
    }
};

// ----------------------
// INICIALIZA BLE
// ----------------------
void initBLE() {
    BLEDevice::init("ESP32_ELM327");
    Serial.println("✅ BLE inicializado localmente");
    writeLog("BLE inicializado localmente");
}

// ----------------------
// CONECTAR AO ELM327
// ----------------------
bool connectToELM327() {
    Serial.println("Tentando conectar ao ELM327...");
    writeLog("Tentando conectar ao ELM327 MAC: " + String(ELM327_MAC));

    if (!pClient) {
        pClient = BLEDevice::createClient();
        pClient->setClientCallbacks(new ClientCB());
    }

    if (!pClient->connect(BLEAddress(ELM327_MAC))) {
        Serial.println("❌ Falha ao conectar (BLE)");
        writeLog("Falha ao conectar (BLE)");
        return false;
    }

    delay(1000);

    BLERemoteService* svc = pClient->getService(serviceUUID);
    if (!svc) {
        Serial.println("❌ Serviço FFF0 não encontrado");
        writeLog("Serviço FFF0 não encontrado");
        return false;
    }

    pWrite = svc->getCharacteristic(charWriteUUID);
    BLERemoteCharacteristic* pNotify = svc->getCharacteristic(charNotifyUUID);

    if (!pWrite || !pNotify) {
        Serial.println("❌ Características necessárias não encontradas");
        writeLog("Características necessárias não encontradas");
        return false;
    }

    pNotify->registerForNotify(notifyCB);

    bleConnected = true;
    commandSent = false;
    lastCmdTs = millis();

    Serial.println("✅ Conexão BLE OK e notify registrado");
    writeLog("Conexão BLE OK e notify registrado.");
    return true;
}

bool isBLEConnected() {
    return bleConnected && pClient && pClient->isConnected();
}

// ----------------------
// ENVIAR COMANDO OBD
// ----------------------
bool sendOBDCommand(const char* cmd) {
    if (!isBLEConnected() || !pWrite || commandSent) return false;

    pWrite->writeValue((uint8_t*)cmd, strlen(cmd), true);

    commandSent = true;
    lastCmdTs = millis();

    Serial.printf("📤 Enviado: %s", cmd);
    writeLog(String("Enviado comando: ") + String(cmd));
    return true;
}

// ----------------------
// REGRAS PARA ENVIO
// ----------------------
bool canSendCommand(unsigned long now) {
    if (!isBLEConnected()) return false;

    // Permite enviar se não há comando pendente E passou o intervalo
    if (!commandSent && (now - lastCmdTs >= OBD_INTERVAL_MS)) {
        return true;
    }

    // Timeout: se comando pendente demorou muito, libera
    if (commandSent && (now - lastCmdTs >= OBD_TIMEOUT_MS)) {
        Serial.println("⏱️ Timeout - liberando comando pendente");
        writeLog("Timeout – liberando comando pendente");
        commandSent = false;
        return true;
    }

    return false;
}

// ----------------------
// MONITOR DE CONEXÃO
// ----------------------
void handleBLEState() {
    if (pClient && bleConnected && !pClient->isConnected()) {
        bleConnected = false;
        Serial.println("⚠️ BLE caiu. Tentando reconectar...");
        writeLog("BLE caiu. Tentando reconectar...");
        delay(2000);
        connectToELM327();
    }
}
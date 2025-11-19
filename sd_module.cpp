#include "sd_module.h"
#include "config.h"
#include "datetime_utils.h"
#include <SD_MMC.h>

int vehicleSpeed = 0;
int rpmValue = 0;
int coolantTemp = 0;

static bool sdReady = false;

void initSD() {
    Serial.println("Inicializando SD_MMC...");
    sdReady = SD_MMC.begin(); // ESP32-CAM padrão

    if (!sdReady) {
        Serial.println("❌ Falha ao iniciar SD_MMC");
        if (ENABLE_LOGS) Serial.println("Logs desabilitados (SD não disponível).");
        return;
    }

    Serial.println("✅ SD_MMC pronto");

    // cria cabeçalho no arquivo CSV caso não exista (abre em append)
    File f = SD_MMC.open(DATA_FILE, FILE_APPEND);
    if (f) {
        // verifica se arquivo estava vazio? simplificamos: sempre escreve cabeçalho na primeira execução
        // tentar abrir, se achar tamanho 0 escreve header
        if (f.size() == 0) {
            f.println("DataHora,Velocidade_km_h,RPM,Temperatura_C");
        }
        f.close();
    }

    // cria arquivo de logs (se não existir) e registra inicialização
    writeLog("SD inicializado com sucesso.");
}

void appendDataLine(const String &line) {
    if (!sdReady) {
        Serial.println("❌ SD não pronto — não foi possível salvar CSV");
        return;
    }

    File f = SD_MMC.open(DATA_FILE, FILE_APPEND);
    if (!f) {
        Serial.println("❌ Falha ao abrir DATA_FILE");
        return;
    }
    f.println(line);
    f.close();
}

void saveLog(int speed, int rpm, int temp) {
    String ts = getDateTime();
    String line = String(ts) + "," + String(speed) + "," + String(rpm) + "," + String(temp);
    appendDataLine(line);

    // também exibe no serial
    Serial.printf("%s | Vel: %d km/h | RPM: %d | Temp: %d C\n", ts.c_str(), speed, rpm, temp);
}

void writeLog(const String &msg) {
    if (!ENABLE_LOGS) return;
    if (!sdReady) {
        Serial.println("⚠️ writeLog: SD não inicializado, fallback para Serial");
        Serial.println(String("[LOG] ") + msg);
        return;
    }

    File f = SD_MMC.open(LOG_FILE, FILE_APPEND);
    if (!f) {
        Serial.println("❌ Não foi possível abrir LOG_FILE");
        return;
    }

    String ts = getDateTime();
    String line = "[" + ts + "] " + msg;
    f.println(line);
    f.close();

    // também printa no serial
    Serial.println("LOG -> " + line);
}


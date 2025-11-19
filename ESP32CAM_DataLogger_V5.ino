/**********************************************************************
 * Projeto: ESP32-CAM -> ELM327 BLE Data Logger (Modularizado)
 * Descrição: Conecta ao ELM327 via BLE, lê RPM/Velocidade, salva em SD
 * e registra Data/Hora no formato CSV.
 *
 * Autor: Tchiarley Alves

/**********************************************************************
 * ETRUTURA DO PROJETO:
  ESP32CAM_DataLogger
    │
    ├── ESP32CAM_DataLogger_V5.ino
    ├── config.h
    ├── ble_module.h
    ├── ble_module.cpp
    ├── sd_module.h
    ├── sd_module.cpp
    ├── datetime_utils.h
    ├── datetime_utils.cpp
 **********************************************************************/

#include <Arduino.h>
#include "config.h"
#include "ble_module.h"
#include "sd_module.h"
#include "datetime_utils.h"

static int commandIndex = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n=== ESP32-CAM OBD-II Data LOGGER (v5) ===");

    // Wi-Fi + NTP
    initWiFi();
    initDateTime();

    // SD e logs
    initSD();

    // BLE
    initBLE();
    connectToELM327();
}

void loop() {
    // Mantém BLE saudável / reconexões
    handleBLEState();

    if (isBLEConnected()) {
        unsigned long now = millis();

        if (canSendCommand(now)) {
            // envia comando atual da lista
            if (sendOBDCommand(OBD_COMMANDS[commandIndex])) {
                // avanço só se comando enviado
                commandIndex++;
                if (commandIndex >= OBD_COMMANDS_COUNT) {
                    commandIndex = OBD_REPEAT_FROM_INDEX;
                }
            }
        }
    }

    delay(80);
}

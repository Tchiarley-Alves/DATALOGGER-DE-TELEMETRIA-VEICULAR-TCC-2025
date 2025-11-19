#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// -------------------------
// Wi-Fi (NTP depende disso)
// -------------------------
#define WIFI_SSID       "Sua Rede"
#define WIFI_PASSWORD   "Sua Senha"

// -------------------------
// NTP / timezone
// -------------------------
#define NTP_SERVER           "pool.ntp.org"
#define GMT_OFFSET_SECONDS   (-3 * 3600)  // Brasil (GMT-3)
#define DAYLIGHT_OFFSET_SEC  0

// -------------------------
// SD / arquivos
// -------------------------
// ESP32-CAM normalmente usa SD_MMC; deixei pino por compatibilidade
#define SD_CS_PIN   5              // (não usado se SD_MMC)
#define DATA_FILE   "/telemetria.csv"
#define LOG_FILE    "/logs.txt"

// -------------------------
// OBD / ELM327
// -------------------------
#define ELM327_MAC "EB:F7:27:29:DE:C8" // Mac do seu adaptador BLE (substitua)

// Intervalos (ms)
#define OBD_INTERVAL_MS 1000   // intervalo entre envios de comandos (1s)
#define OBD_TIMEOUT_MS  2000   // tempo de timeout para liberar próximo comando

// -------------------------
// Lista de comandos OBD-II
// -------------------------
// Ordem: ATZ, ATE0, ATI, depois PIDs
static const char* OBD_COMMANDS[] = {
    "ATZ\r\n",    // reset ELM327
    "ATE0\r\n",   // echo off
    "ATI\r\n",    // identificacao do ELM
    "010D\r\n",   // 0x0D - Vehicle speed (km/h)
    "010C\r\n",   // 0x0C - Engine RPM
    "0105\r\n"    // 0x05 - Engine coolant temp (°C)
};
static const int OBD_COMMANDS_COUNT =
    sizeof(OBD_COMMANDS) / sizeof(OBD_COMMANDS[0]);

// Índice a partir do qual os PIDs são repetidos (ignorar comandos AT iniciais)
#define OBD_REPEAT_FROM_INDEX 3

// -------------------------
// Logs
// -------------------------
#define ENABLE_LOGS true   // habilita escrita em LOG_FILE

#endif

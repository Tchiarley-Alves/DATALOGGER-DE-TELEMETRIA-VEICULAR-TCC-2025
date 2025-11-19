#include "datetime_utils.h"
#include "config.h"
#include <WiFi.h>
#include "time.h"

void initWiFi() {
    Serial.print("Conectando Wi-Fi");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > 15000) { // 15s timeout visual
            Serial.println("\n⚠️ Timeout Wi-Fi (verifique credenciais)");
            break;
        }
        Serial.print(".");
        delay(500);
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✅ Wi-Fi conectado");
    }
}

void initDateTime() {
    configTime(GMT_OFFSET_SECONDS, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
    Serial.println("⏱️ NTP configurado. Aguardando sincronização...");

    delay(1500);  // pequena espera

    // tentativa de obter horário
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("⚠️ Falha ao sincronizar NTP");
    } else {
        Serial.println("⏱️ Data e hora sincronizadas!");
    }

    // Desativa Wi-Fi para economizar energia
    Serial.println("📴 Desligando Wi-Fi...");
    WiFi.disconnect(true);      
    WiFi.setSleep(true);      
}

String getDateTime() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        return "0000-00-00 00:00:00";
    }
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return String(buf);
}

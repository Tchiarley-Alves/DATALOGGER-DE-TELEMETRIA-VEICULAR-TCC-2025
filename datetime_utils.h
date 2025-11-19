#ifndef DATETIME_UTILS_H
#define DATETIME_UTILS_H

#include <Arduino.h>

void initWiFi();        // conecta WiFi (usa WIFI_SSID / WIFI_PASSWORD)
void initDateTime();    // configura NTP (usa NTP_SERVER / GMT offset)
String getDateTime();   // retorna "YYYY-MM-DD HH:MM:SS"

#endif

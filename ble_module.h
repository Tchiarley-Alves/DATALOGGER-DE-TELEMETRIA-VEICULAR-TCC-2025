#ifndef BLE_MODULE_H
#define BLE_MODULE_H

#include <Arduino.h>

void initBLE();                       // inicializa stack BLE
bool connectToELM327();               // conecta ao adaptador (usa ELM327_MAC)
bool isBLEConnected();                // retorna estado
bool sendOBDCommand(const char* cmd); // envia comando (obd/AT)
void handleBLEState();                // verifica e reconecta se necessário
bool canSendCommand(unsigned long now); // determina se pode enviar próximo comando

#endif

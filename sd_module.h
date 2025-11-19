#ifndef SD_MODULE_H
#define SD_MODULE_H

#include <Arduino.h>

// Inicializa SD (usa SD_MMC)
void initSD();

// salva uma linha no CSV (passar "ts,speed,rpm,temp")
void appendDataLine(const String &line);

// grava formato: timestamp,speed,rpm,temp (usa getDateTime())
void saveLog(int speed, int rpm, int temp);

// função para escrever mensagens de log (logs.txt)
void writeLog(const String &msg);

// processa respostas que chegam do ELM (parser de PIDs)
void processELMResponse(String resp);

// variáveis de leitura atuais (extern para uso em outros módulos se necessário)
extern int vehicleSpeed;
extern int rpmValue;
extern int coolantTemp;

#endif

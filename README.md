# Documentação Técnica do Firmware – Data Logger OBD-II (ESP32-CAM)

O firmware do projeto Data Logger OBD-II de Baixo Custo foi desenvolvido em C++ para ESP32, utilizando o framework Arduino.
A arquitetura segue um modelo modular, separando funcionalidades em arquivos .h (cabeçalhos) e .cpp (implementações), o que facilita manutenção, leitura e expansão futura.

📁 Estrutura Modular do Código

O projeto é dividido em cinco componentes principais:

1. Arquivo Principal

ESP32CAM_DataLogger_V5.ino
Responsável pelas funções setup() e loop().
Gerencia:

Inicialização dos módulos (SD, Wi-Fi/NTP, BLE)

Controle geral do fluxo de execução

Lógica sequencial de coleta e registro de dados

2. Configurações

config.h
Define constantes globais, como:

Credenciais Wi-Fi

Offset de fuso horário (GMT -3)

MAC Address do ELM327

Timeouts

Lista sequencial de comandos AT e PIDs OBD-II

3. Comunicação BLE

ble_module.h — ble_module.cpp
Responsável por:

Inicialização do stack BLE

Busca e conexão ao ELM327 por MAC Address fixo

Envio de comandos AT e PIDs

Tratamento de timeout, falha de resposta e reconexão automática

4. Data e Hora

datetime_utils.h — datetime_utils.cpp
Funções dedicadas à sincronização temporal:

Inicialização da conexão Wi-Fi

Obtenção de data/hora via NTP

Manutenção de timestamp absoluto para os registros

5. Armazenamento em Cartão SD

sd_module.h — sd_module.cpp
Gerencia todas as operações com o MicroSD:

Inicialização

Escrita em arquivos

Geração de:

logs.txt (eventos gerais)

telemetria.csv (dados OBD-II no formato CSV)

🔄 Fluxo de Execução Principal
1. Inicialização (setup())

Inicia Serial Monitor

Inicializa cartão SD

Conecta ao Wi-Fi e sincroniza NTP

Inicializa BLE e tenta conectar ao ELM327

2. Loop de Operação (loop())

Verifica a conexão BLE; tenta reconectar se necessário

Usa timer baseado em millis() para garantir envio a cada 1000 ms (OBD_INTERVAL_MS)

Envia:

Comandos AT na fase inicial

PIDs: 010D (velocidade), 010C (RPM) e 0105 (temperatura) em ciclo contínuo

Após coletar um ciclo completo:

Formata os dados com timestamp sincronizado via NTP

Registra no arquivo telemetria.csv

⚙️ Configurações Técnicas Importantes (config.h)

Wi-Fi: SSID e senha para acesso ao NTP

Timestamp:

Servidor: pool.ntp.org

GMT offset: -3 * 3600 (Brasil)

ELM327: Conexão direta via MAC Address para acelerar o pareamento

Intervalos e Segurança:

Intervalo entre comandos: 1000 ms

Timeout de resposta: 2000 ms para liberar o próximo comando e evitar travamentosndos de 1000ms (OBD_INTERVAL_MS) e um timeout de 2000ms (OBD_TIMEOUT_MS) para liberar o próximo comando em caso de falha de resposta do ELM327.

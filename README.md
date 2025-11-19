# Documentação Técnica do Firmware: Data Logger OBD-II (ESP32-CAM)
O firmware do projeto Data Logger OBD-II de Baixo Custo foi desenvolvido em C++ para a plataforma ESP32, utilizando o framework Arduino. A arquitetura do código é modular, dividida em arquivos de cabeçalho (.h) e implementação (.cpp), o que facilita a manutenção, a leitura e a expansão de funcionalidades.
Estrutura Modular do Código
O projeto é composto por quatro módulos principais, além do arquivo principal (.ino), cada um responsável por uma funcionalidade específica:
Módulo
Arquivos
Funcionalidade Principal
Principal
ESP32CAM_DataLogger_V5.ino
Contém as funções setup() e loop(). Gerencia o fluxo principal de execução, a inicialização dos módulos e a lógica de coleta de dados sequencial.
Configuração
config.h
Define todas as constantes do sistema, como credenciais Wi-Fi, offset de GMT, endereço MAC do ELM327, timeouts e a lista sequencial de comandos OBD-II (AT e PIDs).
Comunicação BLE
ble_module.h, ble_module.cpp
Responsável pela inicialização do stack BLE, busca e conexão ao ELM327 via endereço MAC fixo, envio de comandos OBD-II e tratamento de timeouts e reconexões.
Data e Hora
datetime_utils.h, datetime_utils.cpp
Gerencia a sincronização temporal. Inicializa a conexão Wi-Fi e utiliza o Protocolo NTP (Network Time Protocol) para obter e manter o timestamp absoluto (data e hora real) para os registros.
Armazenamento SD
sd_module.h, sd_module.cpp
Controla a inicialização do cartão MicroSD e as operações de escrita. Responsável por abrir, escrever e fechar os arquivos de log (logs.txt) e de dados (telemetria.csv) no formato CSV.
Fluxo de Execução Principal (ESP32CAM_DataLogger_V5.ino)
O firmware segue um fluxo de execução rigoroso para garantir a integridade dos dados:
Inicialização (setup()):
Inicializa o monitor serial para debugging.
Inicializa o módulo SD.
Inicializa o módulo Wi-Fi e, em seguida, o módulo NTP para sincronização temporal.
Inicializa o módulo BLE e tenta a conexão inicial com o ELM327.
Loop de Coleta (loop()):
Verifica o estado da conexão BLE e tenta reconectar em caso de falha.
Utiliza um timer baseado em millis() para garantir que o próximo comando OBD-II seja enviado após o intervalo definido em OBD_INTERVAL_MS (1000ms).
Envia sequencialmente os comandos AT (na inicialização) e os PIDs (010D, 010C, 0105) em um ciclo contínuo.
Após a coleta de um ciclo completo de PIDs, os dados são formatados com o timestamp atual (obtido via NTP) e gravados no arquivo telemetria.csv no cartão SD.
Configurações Técnicas Chave (config.h)
O arquivo de configuração é crucial para a operação do sistema:
Conectividade: Define o SSID e a senha do Wi-Fi para a sincronização NTP.
Timestamp: Define o servidor NTP (pool.ntp.org) e o offset de GMT (-3 * 3600 segundos para o Brasil).
Comunicação OBD-II: O adaptador ELM327 é endereçado diretamente pelo seu MAC Address (ELM327_MAC), garantindo uma tentativa de conexão mais rápida e específica.
Intervalos: O sistema opera com um intervalo de envio de comandos de 1000ms (OBD_INTERVAL_MS) e um timeout de 2000ms (OBD_TIMEOUT_MS) para liberar o próximo comando em caso de falha de resposta do ELM327.

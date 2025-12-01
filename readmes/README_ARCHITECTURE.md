# Combustão 3.0 — Visão de Arquitetura e Funções

Este documento resume os principais módulos, arquivos e funções do projeto, como se relacionam entre si e os fluxos de dados típicos (UI → Backend → NVS/SPIFFS → Tarefas). Use-o como mapa para navegar e evoluir o sistema.

## Visão Geral
- **Plataforma:** ESP32 (ESP-IDF/PlatformIO)
- **Persistência:** SPIFFS para arquivos JSON de configuração; NVS para flags e parâmetros críticos
- **Rede e UI:** Servidor HTTP embutido servindo páginas HTML/CSS/JS; APIs REST
- **Protocolos:** Modbus (RTU/TCP), MQTT, WiFi (AP/STA), WebServer
- **Tarefas:** Várias tasks (FreeRTOS) para sensores, MQTT, Modbus, etc.

## Estrutura de Pastas
- `src/`: Código principal (tarefas, webserver, gerência de filas, configs)
- `lib/`: Bibliotecas internas (gerenciadores: WiFi, Web, MQTT, Config, etc.)
- `components/`: Módulo FreeModbus e camadas (common/modbus/port/...)
- `data/`: Conteúdo do SPIFFS (HTML/CSS/JS e arquivos JSON de configuração)
- `include/`: Headers públicos compartilhados
- `readmes/`: Documentação de funcionalidades específicas

## Configurações (SPIFFS)
- `data/config/main_config.json`: Flags globais (ex.: `rtu_enabled`, `tcp_enabled`, `AP_enabled`, `sta_enabled`, `ethernet_enabled`, `web_enabled`, `log_*`)
- `data/config/network_config.json`: Configuração de rede (AP/STA)
- `data/config/rtu_config.json`: Parâmetros Modbus RTU
- `data/config/modbus_tcp_config.json`: Parâmetros Modbus TCP
- `data/config/ap_config.json` / `sta_config.json`: Credenciais e settings WiFi
- `data/config/main_config.json` é lido/gravado por rotas de API e por tarefas conforme necessário.

## Páginas Web (UI)
- `data/html/config_device.html`: Alternância de modos (AP/RTU/TCP/Ethernet) e status; sincroniza com backend via `/api/modbus/status` e `/api/config/toggle`.
- `data/html/mqtt_config.html`: Configuração MQTT; status via `/api/mqtt/status`; teste via `/api/mqtt/test`; botão Voltar para `/admin`.
- `data/css/styles.css`: Estilo compartilhado (cards, botões, formulários, info boxes).

## Principais Arquivos C (Backend)
- `src/webserver.c`
  - Inicializa servidor HTTP e registra rotas
  - Handlers de API:
    - `/api/config/toggle` → `config_toggle_handler`: Atualiza `main_config.json` com flags de ativo/inativo (AP, RTU, TCP, Ethernet, etc.)
    - `/api/modbus/status` → `modbus_status_api_handler`: Lê `main_config.json` e retorna `rtu_enabled`, `tcp_enabled`, `ap_enabled`, `ethernet_enabled`
    - `/api/config/download/*` → handlers de download de arquivos de configuração
    - `/api/mqtt/status` → `mqtt_status_api_handler`: Indica `connected`/`connecting`/`disconnected`
    - `/api/mqtt/test` (se implementado): testa configuração MQTT
  - Observação: `config.max_uri_handlers` foi aumentado (ex.: 80) para suportar mais rotas.

- `src/config_manager.c` + `include/config_manager.h`
  - Carrega e persiste parâmetros via SPIFFS/NVS
  - Funções utilitárias para JSON/cJSON

- `src/mqtt_client_task.c` + `include/mqtt_client_task.h`
  - Task MQTT: conexão ao broker, publicação/assinatura
  - Integração com `mqtt_status_api_handler` via estado global ou fila

- `src/modbus_slave_task.c` / `src/modbus_tcp_slave_task.c` + `include/modbus_*`
  - Tarefas Modbus RTU/TCP
  - Uso de `components/freemodbus` para pilha Modbus
  - Dependem dos flags e parâmetros carregados pelo `config_manager`

- `src/wifi_manager.c` + `include/wifi_manager.h`
  - Gerência AP/STA; leitura de `ap_config.json` / `sta_config.json`
  - Expõe estado para UI e outras tasks

- `src/webserver.c` + `lib/web_server_manager/`
  - Servem arquivos estáticos (HTML/CSS/JS) do SPIFFS
  - Fallbacks e utilitários de caminho (`/spiffs/...`)

- `src/queue_manager.c` + `include/queue_manager.h`
  - Filas e eventos; integração entre tasks (ex.: publicar leituras, atualizar status)

- `src/oxygen_sensor_task.c` + `include/oxygen_sensor_task.h`
  - Leitura do sensor CJ125/sonda lambda; integra-se com `lib/cj125/` e `lib/sonda/`

- `src/other_task.c` + `include/other_task.h`
  - Tarefas auxiliares ou temporárias

## Bibliotecas em `lib/`
- `lib/wifi_manager/`: Helpers de WiFi; abstrações sobre ESP-IDF WiFi
- `lib/web_server_manager/`: Helpers para servir UI, montar rotas, e uploads
- `lib/mqtt_client_manager/`: Configuração e ciclo de vida do cliente MQTT
- `lib/config_manager/`: Leitura/escrita de JSON; utilitários SPIFFS/NVS
- `lib/globalvar/`: Estado global para tasks (flags, configs carregadas)
- `lib/spiffs_file_manager/`: IO de arquivos, upload, listagem
- `lib/factory_reset/`: Rotinas de reset e restauração
- `lib/adcRio/`, `lib/dacMC/`, `lib/PID/`, `lib/controle/`: Sinais, controle e periféricos
- `lib/cj125/`, `lib/sonda/`: Drivers e lógica de sensor de oxigênio
- `lib/filas/`: Utilitários de filas/eventos

## Componentes Modbus (`components/freemodbus`)
- `common/`, `modbus/`, `port/`, `serial_master/`, `serial_slave/`, `tcp_master/`, `tcp_slave/`
- Integram com tarefas `modbus_*` em `src/`

## Fluxos de Dados (exemplos)
- UI → Toggle RTU
  1. Usuário clica em botão RTU em `config_device.html`
  2. JS chama `/api/config/toggle` com `{ feature: 'rtu_enabled', value: true|false }`
  3. `config_toggle_handler` atualiza `data/config/main_config.json`
  4. Tarefas RTU/TCP leem flag e ajustam execução

- UI → MQTT Status/Teste
  1. `mqtt_config.html` lê `/api/mqtt/status` e exibe badge
  2. Botão Teste envia payload a `/api/mqtt/test` (JSON) para validar conexão
  3. Resultado aparece no log da página

- UI → Download Config
  1. Botão chama `/api/config/download/main` (ou similar)
  2. `webserver.c` envia conteúdo do arquivo correspondente

## Padrões de UI
- `styles.css` provê:
  - Containers: `config-container`
  - Cards: `config-card`
  - Formulários: `config-form`, `config-form-group`, `config-input`, `config-label`
  - Botões: `btn-config` (`btn-primary`, `btn-secondary`, `btn-warning`)
  - Navegação: `.top-bar` + `.back-btn` em páginas de configuração
  - Info: `.info-box`, status badges, grids

## Relações e Dependências
- `config_manager` é base para todos os módulos que dependem de configurações
- `webserver.c` fornece as rotas que o front-end usa para ler/escrever estado
- `queue_manager` conecta tarefas (MQTT, Modbus, sensores) para troca de mensagens
- `wifi_manager` impacta disponibilidade de rede e conexões (MQTT, downloads)
- `globalvar` mantém flags que refletem `main_config.json`
- `spiffs_file_manager` dá suporte a upload e persistência de arquivos

## Convenções e Boas Práticas
- Adicionar novas rotas em `webserver.c`: verificar `max_uri_handlers`
- Evitar persistência automática na carga inicial da UI (usar flags como `persist=false` quando sincronizando estado)
- Padronizar páginas novas com `styles.css` e componentes existentes
- Validar erros e respostas de API (HTTP status + JSON `{success, message}`)

## Próximos Passos Sugeridos
- Consolidar endpoint de salvamento de configurações MQTT para JSON
- Adicionar flag `mqtt_enabled` em `main_config.json` e refletir no `mqtt_client_task`
- Monitoração: adicionar `/api/system/status` com métricas básicas (uptime, heap, tasks)

---
Este README cobre a arquitetura e as principais relações entre arquivos e funções. Para detalhes específicos (ex.: endpoints exatos, parâmetros), consulte os headers em `include/` e as implementações em `src/` e `lib/`. 
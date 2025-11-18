# Leitura do ADC ESP32

A biblioteca ADCRIO foi desenvolvida para facilitar a configuração e leitura dos valores do conversor analógico-digital (ADC) no ESP32. Ela utiliza a API [adc_oneshot](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/adc_oneshot.html) fornecida pelo framework ESP-IDF para realizar leituras precisas a partir de canais específicos do ADC do ESP32.

## Funcionalidades

### 1. Inicialização do Conversor ADC

    A função ````adc_init()```` inicializa oconversor analógico-digital (ADC) do ESP32. A função configura o ADC, define os canais e os pinos de leitura a serem usados. Abaixo está o detalhamento dos canais e pinos configurados:
    - ADC1 (Canal 1): Usado para leitura no pino GPIO32 (ADC_CHANNEL_4).
    - ADC1 (Canal 2): Usado para leitura no pino GPIO39 (ADC_CHANNEL_3).

    As configurações de cada canal incluem:
    - Atenuação de 12dB: Para uma tensão de referência de 3.3V.
    - Resolução de 12 bits: Para maior precisão nas leituras (4095 valores possíveis).

### 2. Ajuste no Valor Lido

    A função ````adjust_adc_result()```` aplica um ajuste no valor lido do ADC, realizando uma conversão do valor lido em relação à tensão de referência. O ajuste considera uma referência de entrada de 3.3V e uma saída desejada de 2.5V. A função realiza uma escala e limita o valor final para garantir que ele esteja dentro da resolução do ADC (12 bits, ou 4095).

### 3. Leitura do Valor ADC

    A função ````adc_get()```` lê e retorna o valor do ADC para o canal escolhido, utilizando o identificador de unidade ADC (adc_handle). O valor lido é obtido diretamente do conversor e retornado para o usuário.

## Detalhes Técnicos da Configuração

- Conversor ADC: Utiliza a API adc_oneshot do ESP32.

- Precisão: O ADC é configurado para utilizar uma resolução de 12 bits (4096 níveis), garantindo uma leitura precisa.

- Atenuação: Configurada para 12dB, proporcionando um alcance de leitura adequado para sinais de até 3.3V.

- Canais e Pinos: São configurados os seguintes canais:
  - Canal 4 (GPIO32): Para leitura de sinais no pino GPIO32.
  - Canal 3 (GPIO39): Para leitura de sinais no pino GPIO39.

## Exemplo de Uso

    ````C
        #include "adcRio.h"

        void app_main() {
            // Inicializa o ADC
            adc_oneshot_unit_handle_t adc_handle = adc_init();

            // Lê o valor do canal 4 (GPIO32)
            uint16_t adc_value = adc_get(adc_handle, ADC_CHANNEL_4);

            // Ajusta o valor do ADC
            uint16_t adjusted_value = adjust_adc_result(adc_value);

            // Exibe o valor ajustado
            printf("Valor ajustado: %u\n", adjusted_value);
        }
    ````

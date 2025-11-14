# Biblioteca do CJ125 para ESP32

Esta biblioteca permite a comunicação com o dispositivo CJ125 utilizando o barramento SPI do ESP32. O CJ125 é um sensor de oxigênio (O2) que se comunica via SPI e utiliza um conversor ADC (Analógico para Digital) para fornecer dados de leitura, como heat (aquecimento) e lambda (sensor de oxigênio).

## Funções Implementadas

### Inicilização do Barramento

A função  ````spi_buss_init```` inicializa o barramento SPI do ESP32. Configura os pinos MOSI, MISO, SCLK e CS para comunicação SPI. O barramento é configurado utilizando o SPI HSPI do ESP32, com um clock de 10 kHz (definido pela constante SPICLOCKSPEED).

Pinos SPI utilizados:

    - MOSI (Master Out Slave In): Pino 23
    - MISO (Master In Slave Out): Pino 19
    - SCLK (Clock): Pino 18
    - CS (Chip Select): Pino 5

### Inicializa o CJ125 no Barramento

A função ````cj125_init```` inicializa o dispositivo CJ125 no barramento SPI configurado. Ela define os parâmetros do dispositivo, incluindo a velocidade do clock SPI (10 kHz) e o modo de operação SPI (Modo 1, com CS configurado no pino 5). Após a configuração, o dispositivo é adicionado ao barramento SPI e um handle ````spi_device_handle_t spi_handle```` é retornado para interagir com o dispositivo.

### Escrever no Barramento para o CJ125

A função ````spi_write_single```` realiza a transmissão de um único byte de dados para o dispositivo SPI. Ela combina dois bytes em um único valor de 16 bits e realiza a transferência de dados utilizando a função spi_transfer_16. A resposta é armazenada no parâmetro rc_resposta.

### Escreve Mensagem de 16bits no Barramento

A função ````spi_transfer_16```` realiza a troca de 16 bits de dados entre o mestre (ESP32) e o dispositivo CJ125. A função prepara os dados a serem enviados e aguarda a resposta do dispositivo, retornando o valor lido no parâmetro ````rx_word````.

### Escreve e Recebe Mensagens no Barramento

A função ````cj125_rx_tx_byte```` envia e recebe um byte de dados do CJ125. Ela é usada para realizar leituras ou gravações nos registradores do dispositivo. O endereço (addr) e o dado (data) são passados para o dispositivo SPI e a função retorna o resultado da operação.

### Limpa o Barramento

A função ````cj125_err_clear```` é usada para limpar o barramento SPI do CJ125. Ela envia um comando de leitura do registrador de diagnóstico (CJ125DIAGREG) e garante que o barramento esteja limpo antes de realizar operações de leitura ou escrita.

### Modo Calibração CJ125

A função ````cj125_calib_mode```` coloca o CJ125 no modo de calibração. Isso é necessário para realizar ajustes finos na leitura dos sensores e garantir medições precisas. A função retorna true se o modo de calibração foi ativado corretamente, ou false caso contrário.

### Modo Sensor CJ125

O ````cj125_sensor_mode```` configura o CJ125 no modo de sensor, permitindo que ele forneça leituras de lambda e heat. A função limpa o barramento SPI e envia o comando para ativar o modo de sensor.

### Ler o Heat do CJ125

A função ````cj125_get_heat```` retorna a leitura de heat (aquecimento) do CJ125. O valor é lido pelo conversor ADC (utilizando a função ````adc_get````) no canal 1, que está conectado ao pino GPIO39. O valor é então retornado em formato digital.

### Ler o Lambda do CJ125

A função ````cj125_get_lambda```` retorna a leitura de lambda (sensor de oxigênio) do CJ125. O valor é lido pelo conversor ADC no canal 1 (````adc_get````), que está conectado ao pino GPIO32. A leitura passa pela função de ajuste adjust_adc_result para converter o valor lido para a faixa desejada.

### Calcula o Nível de Oxigenação

A função ````cj125_o2_calc```` calcula o % de O2 (oxigênio) a partir do valor de lambda lido. O cálculo é feito utilizando um modelo matemático baseado nas características do sensor CJ125. O valor de lambda é ajustado e, em seguida, é usado em uma fórmula para determinar a concentração de oxigênio no ar. O valor de O2 é calculado e retornado.

## Detalhes Técnicos da Comunicação SPI

A comunicação com o CJ125 é realizada utilizando o protocolo SPI (Serial Peripheral Interface), um barramento de comunicação síncrono de alta velocidade. O ESP32 atua como mestre SPI e o CJ125 como escravo.

### Etapas de Transferência SPI

- Inicia a Comunicação SPI: A função ````spi_buss_init```` configura o barramento SPI.

- Configura o CJ125: O dispositivo CJ125 é configurado no barramento SPI com a função ````cj125_init````.

- Escreve/Leitura no Barramento: A função ````spi_write_single```` envia dados para o CJ125 e recebe a resposta.

- Limpeza do Barramento: Após cada operação, o barramento é limpo com ````cj125_err_clear```` para evitar interferências de leituras anteriores.

- Leitura do CJ125: Para obter valores de leitura (como heat ou lambda), as funções ````cj125_get_heat```` e ````cj125_get_lambda```` utilizam o ADC do ESP32 para ler os dados analógicos gerados pelo CJ125.

### Considerações

- Precisão: O CJ125 usa a conversão analógica para digital (ADC) do ESP32 para ler os valores de heat e lambda.

- Calibração: O modo de calibração é essencial para garantir medições precisas. O CJ125 deve ser colocado em modo calibração antes de utilizar em modo de sensor.

- Taxa de Comunicação: O dispositivo CJ125 usa um clock SPI de 10 kHz (definido por SPICLOCKSPEED), adequado para a troca de dados do sensor com o ESP32.

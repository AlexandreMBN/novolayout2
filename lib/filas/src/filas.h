
#ifndef FILAS_H
#define FILAS_H
    #include <stdint.h>
    #include "freertos/FreeRTOS.h"
    #include "freertos/queue.h"
    #include "esp_log.h"
    #include "stdio.h"
    #include "esp_err.h"

    #define TAM_FILA_SONDA 50
    #define TEMPO_ESPERA_FILA 0

    // Variável global da fila que receberá dados da sonda
    extern QueueHandle_t filaDadosSonda;

    // Variável global da fila que receberá dados de configuração da sonda
    extern QueueHandle_t filaConfigSonda;

    // Estrutura de dados da sonda
    typedef struct {
        uint16_t heatValue;        // Valor do aquecedor
        int16_t lambdaValue;      // Valor do lambda
        uint16_t heatRef;          // Referência do aquecedor
        uint16_t lambdaRef;        // Referência do lambda
        uint16_t o2Percent;       // Percentual de oxigênio
        uint32_t controlValue;    // Saída do PID
    } sonda_data_t;
    
    // Estrutura de dados de configuração da Sonda
    typedef struct {
        uint16_t heatRef;          // Referência do aquecedor
        uint16_t lambdaRef;        // Referência do lambda
        float kp;
        float ki;
        float kd;
    } sonda_config_t;

    // Inicializa a fila para dados da sonda
    esp_err_t initFilaDadoSonda(void);

    // inicializa a fila para Configuração da sonda
    esp_err_t initFilaConfigSonda();

    // Preenche a estrutura de dados da sonda
    sonda_data_t preencheDadosSonda(uint16_t heatValue, int16_t lambdaValue, uint16_t heatRef, uint16_t lambdaRef, uint16_t o2Percent, uint32_t controlValue);

    // Preenche a estrutura de dados da configuração da sonda
    sonda_config_t preencheConfigSonda(uint16_t heatRef, uint16_t lambdaRef, float kp, float ki, float kd);

    // Escreve dados na fila da Sonda
    esp_err_t inserirFilaDadoSonda(uint16_t heatValue, int16_t lambdaValue, uint16_t heatRef, uint16_t lambdaRef, uint16_t o2Percent, uint32_t controlValue);
    
    // Escreve configurações na fila da Sonda
    esp_err_t inserirFilaConfigSonda(uint16_t heatRef, uint16_t lambdaRef, float kp, float ki, float kd);

    // Lê dados da fila da Sonda
    esp_err_t removerFilaSonda(uint16_t *heatValue, int16_t *lambdaValue, uint16_t *heatRef, uint16_t *lambdaRef, uint16_t *o2Percent, uint32_t *controlValue);
    
    // Lê a estrutura de dados da sonda
    esp_err_t removerFilaConfig(uint16_t *heatRef, uint16_t *lambdaRef, float *kp, float *ki, float *kd);

    // Retorna o número de elementos pendentes na fila da sonda
    uint32_t elementosFilaPendentes(QueueHandle_t fila);

#endif

#include "controle.h"
#include "filas.h"

void app_main() {
    // Inicializa as filas
    initFilaDadoSonda();
    
    // Criação das tasks
    xTaskCreate(&controleTask, "Controle da Sonda", 2048, NULL, 1, NULL);

    uint16_t heatValue;        // Valor do aquecedor
    int16_t lambdaValue;      // Valor do lambda
    uint16_t heatRef;          // Referência do aquecedor
    uint16_t lambdaRef;        // Referência do lambda
    uint16_t o2Percent;       // Percentual de oxigênio
    uint32_t controlValue;

    while(1) {
        // Pega valor da fila da sonda
        removerFilaSonda(&heatValue, &lambdaValue, &heatRef, &lambdaRef, &o2Percent, &controlValue);
        // Exibe os valores recebidos
        printf("Heat Value: %u, Lambda Value: %d, Heat Ref: %u, Lambda Ref: %u, O2 Percent: %u, Control Value: %lu\n",
               heatValue, lambdaValue, heatRef, lambdaRef, o2Percent, controlValue);
        // Loop principal pode ser usado para outras tarefas
        vTaskDelay(pdMS_TO_TICKS(1000)); // Aguarda 1 segundo
    }
 

}
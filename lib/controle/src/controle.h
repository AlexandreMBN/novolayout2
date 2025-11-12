#ifndef CONTROLE_H
#define CONTROLE_H
    #include <string.h>
    #include <stdio.h>
    #include "cj125.h"
    #include "globalvar.h"
    #include "sonda.h"
    #include "adcRio.h"
    #include "PID.h"
    #include "esp_log.h"
    // #include "mqtt_client_task.h"
    #include "Filas.h"
    
    // GPIO2, commonly used for onboard LED on ESP32
    #define LED_GPIO_PIN    GPIO_NUM_2  
    
    // Valor mínimo de saturação do controlador
    #define MAX_OUTPUT_VALUE 170000 
    
    // Valor máximo de saturação do controlador
    #define MIN_OUTPUT_VALUE 0
    
    // Tempo de amostragem do controle 10 ms
    #define DT 0.01f

    static const char *TAG = "SONDA_CONTROL";

    // Inicializa o controle da sonda
    void initControle(spi_device_handle_t spi_cj125, adc_oneshot_unit_handle_t adc_handle,  uint16_t *heatRef, uint16_t *lambdaRef);
    
    // Tarefa principal de controle da sonda
    void controleTask(void *pvParameters);
#endif
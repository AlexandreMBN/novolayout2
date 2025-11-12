#ifndef ADCRIO_H
#define ADCRIO_H
    #include "esp_adc/adc_oneshot.h"
       
    // inicializa o conversor AD
    adc_oneshot_unit_handle_t adc_init();

    // Aplica ajuste no valor lido do ADC
    uint16_t adjust_adc_result(uint16_t adc_result);
    
    // Retorna o valor lido do conversor pelo canal escolhido
    uint16_t adc_get(adc_oneshot_unit_handle_t adc_handle, adc_channel_t channel);
#endif
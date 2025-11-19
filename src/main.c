#include "wifi_manager.h"
#include "modbus_map.h"
#include "modbus_params.h"

void app_main() {
    // Inicia AP
    start_wifi_ap();
    
    // Escaneia redes
    wifi_scan();
    
    // Tenta conectar
    wifi_connect("MinhaRede", "MinhaSenha");
    
    // Verifica status
    wifi_status_t status = wifi_get_status();
    if (status.is_connected) {
        printf("Conectado em %s com IP %s\n", 
               status.current_ssid, status.ip_address);
    }
}
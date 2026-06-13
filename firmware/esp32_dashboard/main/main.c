// main.c - Main application entry point for ESP32-S3 dashboard firmware

#include <stdio.h>
#include "esp_log.h"
#include "nvs_manager.h"


static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "Starting ESP32-S3 Dashboard Firmware");
    
    // Initialize NVS manager
    ESP_ERROR_CHECK(nvs_manager_init());

    // Start Wi-Fi access point mode

    // 
    
    // Main application loop
    while (1) {
        // Placeholder for main application logic
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1 second
    }
}

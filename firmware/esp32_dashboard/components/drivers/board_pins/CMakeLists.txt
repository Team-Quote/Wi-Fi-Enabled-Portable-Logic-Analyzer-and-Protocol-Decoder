# CMakeLists.txt for board_pins component
# Centralized ESP32-S3 pin definitions for SPI, IRQ, LEDs, buttons, and debug UART

idf_component_register(
    SRCS "board_pins.c" 
    INCLUDE_DIRS "include"
    PRIV_REQUIRES esp_driver_gpio esp_driver_spi esp_driver_uart
)

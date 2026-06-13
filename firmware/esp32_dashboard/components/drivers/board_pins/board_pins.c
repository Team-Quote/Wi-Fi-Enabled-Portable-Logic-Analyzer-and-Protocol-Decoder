// board_pins.c - Centralized ESP32-S3 pin definitions
//
// Why this module exists:
// This module centralizes all ESP32-S3 pin definitions for the project, 
// including SPI, IRQ, LEDs, buttons, and debug UART. 
// This way, if we need to change any pin assignments, 
// we can do it in one place instead of hunting through the codebase.
// Goal:
// - define all board pin assignments in one place for easy maintenance and readability

#include "board_pins.h"
#include "drivers/gpio.h"


void gpio_init(void) {
    gpio_config_t io_conf = {};

}
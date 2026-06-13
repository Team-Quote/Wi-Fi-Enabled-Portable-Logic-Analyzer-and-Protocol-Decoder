// board_pins.c
// Centralized pin definitions for inputs, SPI, IRQ, UART debug, LEDs, and buttons.
#include "board_pins.h"
#include <stdio.h>
#include "hardware/gpio.h"

void board_pins_init(void) {
    // Initialize all available pins as inputs with pull-down resistors
    for (int pin = 0; pin <= 7; pin++) {
        // Check if the pin is in the available pins mask
        if (ALL_AVAILABLE_PINS_MASK & (1 << pin)) {
            gpio_init(pin);
            gpio_set_dir(pin, GPIO_IN);
            gpio_pull_down(pin); // Use pull-down resistors for inputs to ensure a defined state
        }
    }
}

void gpio_0_to_7(void) {
    // Read and pack into one byte for GPIO 0 - 7
    uint32_t all_pins = gpio_get_all();

    uint8_t pin0_7 = all_pins & 0xFF;

    printf("GPIO 0-7 byte value: 0x%02X\n", pin0_7);
}
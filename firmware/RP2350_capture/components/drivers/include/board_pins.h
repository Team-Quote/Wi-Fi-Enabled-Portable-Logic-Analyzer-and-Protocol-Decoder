// board_pins.h
// Centralized pin definitions for inputs, SPI, IRQ, UART debug, LEDs, and buttons.
#pragma once

#include <stdint.h>
#include "pico/stdlib.h"

// Mask for all 26 exposed, available pins on the RP2350 Capture board
// Pins 0-22 and 26-28, Pins 23-25 are used for onboard peripherals and are not available for general use
#define ALL_AVAILABLE_PINS_MASK 0x1C7FFFF

void board_pins_init(void);
void gpio_0_to_7(void);
#include <stdio.h>
#include "pico/stdlib.h"
#include "board_pins.h"

int main()
{
    stdio_init_all();
    board_pins_init();
    while (true) {
        gpio_0_to_7();
        sleep_ms(1000);
    }
}

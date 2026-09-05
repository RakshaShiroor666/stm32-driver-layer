#include "gpio.h"

void delay(volatile uint32_t count) {
    while (count--);
}

int main(void) {
    gpio_clock_enable(GPIOA);
    gpio_clock_enable(GPIOC);

    gpio_init(GPIOA, 5, GPIO_MODE_OUTPUT);
    gpio_init(GPIOC, 13, GPIO_MODE_INPUT);

    while (1) {
        if (gpio_read(GPIOC, 13) == 0) {
            gpio_write(GPIOA, 5, 1);
        } else {
            gpio_write(GPIOA, 5, 0);
        }
        delay(100000);
    }
}
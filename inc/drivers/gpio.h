#ifndef GPIO_H
#define GPIO_H

#include "stm32f4xx.h"

typedef enum {
    GPIO_MODE_INPUT  = 0x0,
    GPIO_MODE_OUTPUT = 0x1,
    GPIO_MODE_AF     = 0x2,
    GPIO_MODE_ANALOG = 0x3
} gpio_mode_t;

void gpio_clock_enable(GPIO_TypeDef *port);
void gpio_init(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode);
void gpio_write(GPIO_TypeDef *port, uint8_t pin, uint8_t state);
uint8_t gpio_read(GPIO_TypeDef *port, uint8_t pin);

#endif
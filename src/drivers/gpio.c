#include "gpio.h"

void gpio_clock_enable(GPIO_TypeDef *port) {
    if (port == GPIOA) RCC->AHB1ENR |= (1 <<0 );   // which bit for GPIOA?
    else if (port == GPIOB) RCC->AHB1ENR |= (1 <<1 );
    else if (port == GPIOC) RCC->AHB1ENR |= (1 <<2 );
}

void gpio_init(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode) {
    port->MODER &= ~(0x3 << (pin *2));   // clear step: what mask, what shift?
    port->MODER |= (mode << (pin * 2));    // set step: what value, what shift?
}

void gpio_write(GPIO_TypeDef *port, uint8_t pin, uint8_t state) {
    if (state) {
        port->ODR |= (1 <<pin);    // which pin's bit?
    } else {
        port->ODR &= ~(1 <<pin);   // clear that same bit
    }
}

uint8_t gpio_read(GPIO_TypeDef *port, uint8_t pin) {
    return (port->IDR >>pin) & 0x1;   // shift the pin's bit down to position 0, mask it
}
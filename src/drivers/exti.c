#include "exti.h"

volatile uint8_t button_flag = 0;

void exti_button_init(void) {
    // Enable GPIOC clock (button is on PC13)
    RCC->AHB1ENR |= (1 << 2);

    // Enable SYSCFG clock
    RCC->APB2ENR |= (1 << 14);

    // Route EXTI13 to Port C
    SYSCFG->EXTICR[3] &= ~(0xF << 4);
    SYSCFG->EXTICR[3] |= (0x2 << 4);

    // Trigger on falling edge (button press = HIGH to LOW)
    EXTI->FTSR |= (1 << 13);

    // Unmask EXTI13
    EXTI->IMR |= (1 << 13);

    // Enable EXTI15_10 in NVIC (IRQ number 40)
    NVIC->ISER[1] |= (1 << (40 - 32));
}

void EXTI15_10_IRQHandler(void) {
    if (EXTI->PR & (1 << 13)) {
        button_flag = !button_flag;   // toggle flag on each press
        EXTI->PR |= (1 << 13);        // clear pending flag - CRITICAL
    }
}
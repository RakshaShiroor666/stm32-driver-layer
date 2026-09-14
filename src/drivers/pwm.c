#include "pwm.h"

void pwm_init(void) {
    // Enable GPIOA clock
    RCC->AHB1ENR |= (1 << 0);

    // Enable TIM2 clock (APB1 bus)
    RCC->APB1ENR |= (1 << 0);

    // Configure PA5 as Alternate Function
    GPIOA->MODER &= ~(0x3 << (5 * 2));
    GPIOA->MODER |= (0x2 << (5 * 2));

    // Select AF1 (TIM2) on PA5
    GPIOA->AFR[0] &= ~(0xF << (5 * 4));
    GPIOA->AFR[0] |= (1 << (5 * 4));

    // Set prescaler and auto-reload for 1kHz PWM
    TIM2->PSC = 89;
    TIM2->ARR = 999;

    // PWM mode 1 on channel 1
    TIM2->CCMR1 &= ~(0x7 << 4);
    TIM2->CCMR1 |= (0x6 << 4);

    // Enable channel 1 output
    TIM2->CCER |= (1 << 0);

    // Start with 0% duty cycle
    TIM2->CCR1 = 0;

    // Start the timer
    TIM2->CR1 |= (1 << 0);
}

void pwm_set_duty(uint16_t duty) {
    TIM2->CCR1 = duty;
}
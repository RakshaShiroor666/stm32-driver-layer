#include "systick.h"

static volatile uint32_t ticks = 0;

void systick_init(void) {
    SysTick->LOAD = 180000 - 1;      // 1 ms at 180MHz
    SysTick->VAL = 0;
    SysTick->CTRL = (1 << 2) | (1 << 1) | (1 << 0);
}

void SysTick_Handler(void) {
    ticks++;
}

uint32_t millis(void) {
    return ticks;
}

void delay_ms(uint32_t ms) {
    uint32_t start = ticks;
    while ((ticks - start) < ms);
}

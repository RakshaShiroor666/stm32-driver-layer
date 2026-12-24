#ifndef SYSTICK_H
#define SYSTICK_H

#include "stm32f4xx.h"

void systick_init(void);
uint32_t millis(void);
void delay_ms(uint32_t ms);

#endif

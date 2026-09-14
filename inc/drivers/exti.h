#ifndef EXTI_H
#define EXTI_H

#include "stm32f4xx.h"

extern volatile uint8_t button_flag;

void exti_button_init(void);

#endif
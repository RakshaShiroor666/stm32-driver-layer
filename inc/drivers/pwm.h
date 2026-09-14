#ifndef PWM_H
#define PWM_H

#include "stm32f4xx.h"

void pwm_init(void);
void pwm_set_duty(uint16_t duty);
#endif
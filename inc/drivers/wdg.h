#ifndef WDG_H
#define WDG_H
#include "stm32f4xx.h"
void wdg_init(void);
void wdg_kick(void);
int  wdg_was_reset(void);
#endif

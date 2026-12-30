#include "wdg.h"

void wdg_init(void) {
    IWDG->KR  = 0xCCCC;          // start it (this also turns the LSI clock on)
    IWDG->KR  = 0x5555;          // unlock PR and RLR
    IWDG->PR  = 3;               // divide by 32, so about 1 kHz ticks
    IWDG->RLR = 1000;            // about 1 second
    while (IWDG->SR);            // wait until the new values are accepted
    IWDG->KR  = 0xAAAA;          // first pet
}

void wdg_kick(void) {
    IWDG->KR = 0xAAAA;
}

int wdg_was_reset(void) {
    int flag = (RCC->CSR >> 29) & 1;   // IWDGRSTF
    RCC->CSR |= (1 << 24);             // RMVF: clear the reset flags
    return flag;
}/*
 * wdg.c
 *
 *  Created on: Dec 30, 2026
 *      Author: ACCURATE HA AN TECH
 */





#include "clock.h"

void clock_init_180mhz(void) {
    // Step 1: Configure PLLCFGR (PLL must be OFF while configuring)
    RCC->PLLCFGR &= ~(0x3F << 0);
    RCC->PLLCFGR |= (8 << 0);          // PLLM = 8

    RCC->PLLCFGR &= ~(0x1FF << 6);
    RCC->PLLCFGR |= (180 << 6);        // PLLN = 180

    RCC->PLLCFGR &= ~(0x3 << 16);
    RCC->PLLCFGR |= (0 << 16);         // PLLP = /2

    RCC->PLLCFGR &= ~(1 << 22);
    RCC->PLLCFGR |= (0 << 22);         // PLLSRC = HSI

    // Turn PLL on, wait for stable
    RCC->CR |= (1 << 24);
    while (!(RCC->CR & (1 << 25)));

    // Flash wait states for 180MHz
    FLASH->ACR &= ~(0xF << 0);
    FLASH->ACR |= (5 << 0);

    // Prescalers: AHB /1, APB1 /4, APB2 /2
    RCC->CFGR &= ~(0xF << 4);
    RCC->CFGR |= (0x0 << 4);

    RCC->CFGR &= ~(0x7 << 10);
    RCC->CFGR |= (0x5 << 10);

    RCC->CFGR &= ~(0x7 << 13);
    RCC->CFGR |= (0x4 << 13);

    // Switch SYSCLK to PLL, wait for confirmation
    RCC->CFGR &= ~(0x3 << 0);
    RCC->CFGR |= (2 << 0);
    while (((RCC->CFGR >> 2) & 0x3) != 2);
}


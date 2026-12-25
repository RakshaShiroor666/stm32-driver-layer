#include "uart.h"

void uart_init(void) {
    RCC->AHB1ENR |= (1 << 0);          // GPIOA clock
    RCC->APB1ENR |= (1 << 17);         // USART2 clock

    // PA2 and PA3 to alternate function mode (10)
    GPIOA->MODER &= ~((0x3 << (2 * 2)) | (0x3 << (3 * 2)));
    GPIOA->MODER |=  ((0x2 << (2 * 2)) | (0x2 << (3 * 2)));

    // AF7 (USART2) on PA2 and PA3, 4 bits per pin
    GPIOA->AFR[0] &= ~((0xF << (2 * 4)) | (0xF << (3 * 4)));
    GPIOA->AFR[0] |=  ((0x7 << (2 * 4)) | (0x7 << (3 * 4)));

    USART2->BRR = 0x187;               // 115200 baud at 45 MHz
    USART2->CR1 = (1 << 3) | (1 << 2); // TE (transmit on), RE (receive on)
    USART2->CR1 |= (1 << 13);          // UE (USART on), always last
}

void uart_putc(char c) {
    while (!(USART2->SR & (1 << 7)));  // wait until TXE (mailbox empty)
    USART2->DR = c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}

char uart_getc(void) {
    while (!(USART2->SR & (1 << 5)));  // wait until RXNE (byte arrived)
    return (char)USART2->DR;
}

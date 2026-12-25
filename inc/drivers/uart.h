#ifndef UART_H
#define UART_H

#include "stm32f4xx.h"

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *s);
int uart_available(void);
char uart_read(void);

#endif

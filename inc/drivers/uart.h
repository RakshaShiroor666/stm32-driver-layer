#ifndef UART_H
#define UART_H
#include "stm32f4xx.h"
void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *s);
int  uart_available(void);
char uart_read(void);
void uart_dma_tx_init(void);
void uart_dma_rx_init(void);
int  uart_send_dma(const char *buf, uint16_t len);
int  uart_tx_busy(void);
#endif

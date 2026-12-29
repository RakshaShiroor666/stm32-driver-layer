#include "uart.h"

#define RX_SIZE 64
static volatile uint8_t rx_buf[RX_SIZE];   // DMA writes here
static uint16_t rd = 0;                    // where the CPU last read
static volatile uint8_t tx_busy = 0;

void uart_init(void) {
    RCC->AHB1ENR |= (1 << 0);
    RCC->APB1ENR |= (1 << 17);
    GPIOA->MODER &= ~((0x3 << (2 * 2)) | (0x3 << (3 * 2)));
    GPIOA->MODER |=  ((0x2 << (2 * 2)) | (0x2 << (3 * 2)));
    GPIOA->AFR[0] &= ~((0xF << (2 * 4)) | (0xF << (3 * 4)));
    GPIOA->AFR[0] |=  ((0x7 << (2 * 4)) | (0x7 << (3 * 4)));
    USART2->BRR = 0x187;
    USART2->CR1 = (1 << 3) | (1 << 2);     // TE, RE (no RXNEIE now)
    USART2->CR1 |= (1 << 13);              // UE
}

void USART2_IRQHandler(void) { }           // never fires now; keeps the vector table happy

void uart_putc(char c) { while (!(USART2->SR & (1 << 7))); USART2->DR = c; }
void uart_puts(const char *s) { while (*s) uart_putc(*s++); }

// ---------- DMA receive (Stream 5, Channel 4, circular) ----------
void uart_dma_rx_init(void) {
    RCC->AHB1ENR |= (1 << 21);
    DMA1_Stream5->CR &= ~(1 << 0);
    while (DMA1_Stream5->CR & 1);
    DMA1->HIFCR = (0x3D << 6);                     // clear stream 5 flags

    DMA1_Stream5->PAR  = (uint32_t)&USART2->DR;    // from the UART
    DMA1_Stream5->M0AR = (uint32_t)rx_buf;         // into our buffer
    DMA1_Stream5->NDTR = RX_SIZE;
    DMA1_Stream5->CR = (4 << 25)                   // channel 4
                     | (1 << 10)                   // MINC
                     | (1 << 8);                   // CIRC; DIR = 00
    DMA1_Stream5->CR |= (1 << 0);                  // EN
    USART2->CR3 |= (1 << 6);                       // DMAR
}

int uart_available(void) {
    uint16_t wr = (RX_SIZE - DMA1_Stream5->NDTR) % RX_SIZE;
    return wr != rd;
}

char uart_read(void) {
    while (!uart_available());
    char c = (char)rx_buf[rd];
    rd = (rd + 1) % RX_SIZE;
    return c;
}

// ---------- DMA transmit (unchanged from Part A) ----------
void uart_dma_tx_init(void) {
    RCC->AHB1ENR |= (1 << 21);
    DMA1_Stream6->CR &= ~(1 << 0);
    while (DMA1_Stream6->CR & 1);
    DMA1->HIFCR = (0x3D << 16);
    DMA1_Stream6->PAR = (uint32_t)&USART2->DR;
    DMA1_Stream6->CR = (4 << 25) | (1 << 6) | (1 << 10) | (1 << 4);
    NVIC->ISER[0] |= (1 << 17);
    USART2->CR3 |= (1 << 7);
}

int uart_send_dma(const char *buf, uint16_t len) {
    if (tx_busy || len == 0) return 0;
    tx_busy = 1;
    DMA1_Stream6->CR &= ~(1 << 0);
    while (DMA1_Stream6->CR & 1);
    DMA1->HIFCR = (0x3D << 16);
    DMA1_Stream6->M0AR = (uint32_t)buf;
    DMA1_Stream6->NDTR = len;
    DMA1_Stream6->CR |= (1 << 0);
    return 1;
}

int uart_tx_busy(void) { return tx_busy; }

void DMA1_Stream6_IRQHandler(void) {
    if (DMA1->HISR & (1 << 21)) {
        DMA1->HIFCR = (1 << 21);
        tx_busy = 0;
    }
}

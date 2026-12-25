#include "uart.h"

#define RX_SIZE 64

static volatile uint8_t rx_buf[RX_SIZE];
static volatile uint8_t head = 0;   // the interrupt writes here
static volatile uint8_t tail = 0;   // your main code reads here

void uart_init(void) {
    RCC->AHB1ENR |= (1 << 0);
    RCC->APB1ENR |= (1 << 17);

    GPIOA->MODER &= ~((0x3 << (2 * 2)) | (0x3 << (3 * 2)));
    GPIOA->MODER |=  ((0x2 << (2 * 2)) | (0x2 << (3 * 2)));

    GPIOA->AFR[0] &= ~((0xF << (2 * 4)) | (0xF << (3 * 4)));
    GPIOA->AFR[0] |=  ((0x7 << (2 * 4)) | (0x7 << (3 * 4)));

    USART2->BRR = 0x187;
    USART2->CR1 = (1 << 3) | (1 << 2) | (1 << 5);  // TE, RE, RXNEIE (interrupt on receive)
    USART2->CR1 |= (1 << 13);                      // UE last

    NVIC->ISER[1] |= (1 << (38 - 32));             // enable USART2 interrupt (IRQ 38)
}

void USART2_IRQHandler(void) {
    if (USART2->SR & (1 << 5)) {                   // a byte arrived
        uint8_t b = (uint8_t)USART2->DR;           // reading DR clears the flag
        uint8_t next = (head + 1) % RX_SIZE;
        if (next != tail) {                        // drop the byte if the basket is full
            rx_buf[head] = b;
            head = next;
        }
    }
}

int uart_available(void) {
    return head != tail;
}

char uart_read(void) {
    while (head == tail);                          // wait if empty
    char c = (char)rx_buf[tail];
    tail = (tail + 1) % RX_SIZE;
    return c;
}

void uart_putc(char c) {
    while (!(USART2->SR & (1 << 7)));
    USART2->DR = c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}

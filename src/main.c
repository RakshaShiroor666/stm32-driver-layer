#include "clock.h"
#include "systick.h"
#include "pwm.h"
#include "uart.h"

static char msg[32];                         // must stay valid while DMA reads it

static uint16_t fmt_tick(uint32_t n) {       // builds "tick N\r\n" into msg
    const char *p = "tick ";
    uint16_t i = 0;
    char tmp[10];
    int t = 0;
    while (*p) msg[i++] = *p++;
    if (n == 0) tmp[t++] = '0';
    while (n) { tmp[t++] = '0' + (n % 10); n /= 10; }
    while (t) msg[i++] = tmp[--t];
    msg[i++] = '\r';
    msg[i++] = '\n';
    return i;
}

int main(void) {
    clock_init_180mhz();
    systick_init();
    pwm_init();
    uart_init();
    uart_dma_tx_init();
    uart_dma_rx_init();                      // new: receive through DMA

    uart_puts("\r\nDay 6 ready. DMA prints a tick every second:\r\n");

    int16_t duty = 0;
    int8_t dir = 1;
    uint32_t last = 0, last_msg = 0, count = 0;

    while (1) {
        if (uart_available() && !uart_tx_busy()) {   // echo waits while DMA is sending
            char c = uart_read();
            if (c == '\r') uart_puts("\r\n"); else uart_putc(c);
        }

        if (millis() - last_msg >= 1000 && !uart_tx_busy()) {
            last_msg = millis();
            uart_send_dma(msg, fmt_tick(count++));
        }

        if (millis() - last >= 2) {
            last = millis();
            duty += dir;
            if (duty >= 999) { duty = 999; dir = -1; }
            if (duty <= 0)   { duty = 0;   dir = 1; }
            pwm_set_duty((uint16_t)duty);
        }
    }
}

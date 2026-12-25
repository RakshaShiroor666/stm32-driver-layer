#include "clock.h"
#include "systick.h"
#include "uart.h"

int main(void) {
    clock_init_180mhz();
    systick_init();
    uart_init();

    uart_puts("\r\nF446RE ready. Type something:\r\n");

    while (1) {
        char c = uart_getc();
        if (c == '\r') {
            uart_puts("\r\n");   // Enter key: go to a new line
        } else {
            uart_putc(c);        // send the same key back
        }
    }
}

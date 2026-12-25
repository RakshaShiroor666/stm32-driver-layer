#include "clock.h"
#include "systick.h"
#include "pwm.h"
#include "uart.h"

int main(void) {
    clock_init_180mhz();
    systick_init();
    pwm_init();
    uart_init();

    uart_puts("\r\nF446RE ready. Type while the LED breathes:\r\n");

    int16_t duty = 0;
    int8_t dir = 1;
    uint32_t last = 0;

    while (1) {
        if (uart_available()) {
            char c = uart_read();
            if (c == '\r') {
                uart_puts("\r\n");
            } else {
                uart_putc(c);
            }
        }

        if (millis() - last >= 2) {        // one brightness step every 2 ms
            last = millis();
            duty += dir;
            if (duty >= 999) { duty = 999; dir = -1; }
            if (duty <= 0)   { duty = 0;   dir = 1; }
            pwm_set_duty((uint16_t)duty);
        }
    }
}

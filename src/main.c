#include "clock.h"
#include "systick.h"
#include "pwm.h"
#include "uart.h"
#include "i2c.h"
#include "wdg.h"

#define MPU_ADDR   0x68
#define SAMPLE_MS  20          // sensor read: 50 times per second
#define PRINT_MS   100         // print: 10 times per second

static char msg[96];           // must stay valid while DMA reads it

static uint16_t put_str(uint16_t i, const char *s) {
    while (*s) msg[i++] = *s++;
    return i;
}

static uint16_t put_int(uint16_t i, int32_t v) {
    char tmp[12];
    int t = 0;
    if (v < 0) { msg[i++] = '-'; v = -v; }
    if (v == 0) tmp[t++] = '0';
    while (v) { tmp[t++] = '0' + (v % 10); v /= 10; }
    while (t) msg[i++] = tmp[--t];
    return i;
}

static void put_hex(uint8_t v) {
    const char *h = "0123456789ABCDEF";
    uart_putc(h[v >> 4]);
    uart_putc(h[v & 0xF]);
}

int main(void) {
    clock_init_180mhz();
    systick_init();
    pwm_init();
    uart_init();
    uart_dma_tx_init();
    uart_dma_rx_init();
    i2c1_init();

    uart_puts("\r\nDay 8 integration: sensor + DMA UART + SysTick scheduler + watchdog\r\n");
    if (wdg_was_reset()) uart_puts("*** last reset was caused by the WATCHDOG ***\r\n");

    uint8_t who = 0;
    if (i2c_read_regs(MPU_ADDR, 0x75, &who, 1) == 0) {
        uart_puts("WHO_AM_I = 0x");
        put_hex(who);
        uart_puts("\r\n");
    } else {
        uart_puts("I2C error: no answer from sensor.\r\n");
    }
    i2c_write_reg(MPU_ADDR, 0x6B, 0x00);          // wake the sensor
    uart_puts("Type h to freeze the program and test the watchdog.\r\n");

    wdg_init();                                   // from here on, the loop must keep petting it

    int16_t ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0;
    uint32_t errors = 0;
    int16_t duty = 0;
    int8_t dir = 1;
    uint32_t t_led = millis(), t_sample = millis(), t_print = millis();

    while (1) {
        // job 1: keyboard (echo, and 'h' freezes on purpose)
        if (uart_available() && !uart_tx_busy()) {
            char c = uart_read();
            if (c == 'h') {
                uart_puts("\r\nfreezing on purpose... watchdog should reset me in about 1 s\r\n");
                while (1);                        // no kick, so the dog bites
            }
            if (c == '\r') uart_puts("\r\n"); else uart_putc(c);
        }

        // job 2: read the sensor every 20 ms
        if (millis() - t_sample >= SAMPLE_MS) {
            t_sample += SAMPLE_MS;
            uint8_t d[14];
            if (i2c_read_regs(MPU_ADDR, 0x3B, d, 14) == 0) {
                ax = (int16_t)((d[0]  << 8) | d[1]);
                ay = (int16_t)((d[2]  << 8) | d[3]);
                az = (int16_t)((d[4]  << 8) | d[5]);
                gx = (int16_t)((d[8]  << 8) | d[9]);
                gy = (int16_t)((d[10] << 8) | d[11]);
                gz = (int16_t)((d[12] << 8) | d[13]);
            } else {
                errors++;
            }
        }

        // job 3: send the latest values every 100 ms using DMA
        if (millis() - t_print >= PRINT_MS && !uart_tx_busy()) {
            t_print += PRINT_MS;
            uint16_t n = 0;
            n = put_str(n, "a(mg) ");
            n = put_int(n, ax * 1000 / 16384);  n = put_str(n, " ");
            n = put_int(n, ay * 1000 / 16384);  n = put_str(n, " ");
            n = put_int(n, az * 1000 / 16384);
            n = put_str(n, " | g(dps) ");
            n = put_int(n, gx / 131);           n = put_str(n, " ");
            n = put_int(n, gy / 131);           n = put_str(n, " ");
            n = put_int(n, gz / 131);
            n = put_str(n, " | err ");
            n = put_int(n, errors);
            n = put_str(n, "\r\n");
            uart_send_dma(msg, n);
        }

        // job 4: LED breathing every 2 ms
        if (millis() - t_led >= 2) {
            t_led = millis();
            duty += dir;
            if (duty >= 999) { duty = 999; dir = -1; }
            if (duty <= 0)   { duty = 0;   dir = 1; }
            pwm_set_duty((uint16_t)duty);
        }

        wdg_kick();                               // pet the dog: "I'm still alive"
    }
}

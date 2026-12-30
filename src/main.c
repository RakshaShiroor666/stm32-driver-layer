#include "clock.h"
#include "systick.h"
#include "pwm.h"
#include "uart.h"
#include "i2c.h"

#define MPU_ADDR 0x68

static char msg[96];                              // longer line now, must stay valid while DMA reads it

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

    uart_puts("\r\nDay 7 ready. Reading MPU6050 over I2C\r\n");

    uint8_t who = 0;
    if (i2c_read_regs(MPU_ADDR, 0x75, &who, 1) == 0) {
        uart_puts("WHO_AM_I = 0x");
        put_hex(who);
        uart_puts("\r\n");
    } else {
        uart_puts("I2C error: no answer from sensor. Check wiring.\r\n");
    }
    i2c_write_reg(MPU_ADDR, 0x6B, 0x00);          // wake the sensor

    int16_t duty = 0;
    int8_t dir = 1;
    uint32_t last = 0, last_msg = 0;

    while (1) {
        if (uart_available() && !uart_tx_busy()) {
            char c = uart_read();
            if (c == '\r') uart_puts("\r\n"); else uart_putc(c);
        }

        if (millis() - last_msg >= 500 && !uart_tx_busy()) {
            last_msg = millis();
            uint8_t d[14];
            uint16_t n = 0;
            if (i2c_read_regs(MPU_ADDR, 0x3B, d, 14) == 0) {
                int16_t ax = (int16_t)((d[0]  << 8) | d[1]);
                int16_t ay = (int16_t)((d[2]  << 8) | d[3]);
                int16_t az = (int16_t)((d[4]  << 8) | d[5]);
                int16_t gx = (int16_t)((d[8]  << 8) | d[9]);
                int16_t gy = (int16_t)((d[10] << 8) | d[11]);
                int16_t gz = (int16_t)((d[12] << 8) | d[13]);
                n = put_str(n, "a(mg) ");
                n = put_int(n, ax * 1000 / 16384);
                n = put_str(n, " ");  n = put_int(n, ay * 1000 / 16384);
                n = put_str(n, " ");  n = put_int(n, az * 1000 / 16384);
                n = put_str(n, " | g(dps) ");
                n = put_int(n, gx / 131);
                n = put_str(n, " ");  n = put_int(n, gy / 131);
                n = put_str(n, " ");  n = put_int(n, gz / 131);
                n = put_str(n, "\r\n");
            } else {
                n = put_str(0, "I2C error\r\n");
            }
            uart_send_dma(msg, n);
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

#include "i2c.h"
#include "systick.h"

static int wait_sr1(uint32_t mask) {              // wait for a flag, but never forever
    uint32_t t0 = millis();
    while (!(I2C1->SR1 & mask)) {
        if (I2C1->SR1 & (1 << 10)) return -1;     // AF: the slave did not answer
        if (millis() - t0 > 10) return -1;        // timeout
    }
    return 0;
}

static int i2c_fail(void) {
    I2C1->CR1 |= (1 << 9);                        // STOP, release the bus
    I2C1->SR1 &= ~(1 << 10);                      // clear AF
    return -1;
}
#define WAIT(m) do { if (wait_sr1(m) < 0) return i2c_fail(); } while (0)

void i2c1_init(void) {
    RCC->AHB1ENR |= (1 << 1);                     // GPIOB clock
    RCC->APB1ENR |= (1 << 21);                    // I2C1 clock

    GPIOB->MODER   &= ~((3 << 16) | (3 << 18));
    GPIOB->MODER   |=  ((2 << 16) | (2 << 18));   // PB8, PB9 = alternate function
    GPIOB->OTYPER  |=  (1 << 8) | (1 << 9);       // open-drain
    GPIOB->OSPEEDR &= ~((3 << 16) | (3 << 18));
    GPIOB->OSPEEDR |=  ((2 << 16) | (2 << 18));   // fast
    GPIOB->PUPDR   &= ~((3 << 16) | (3 << 18));
    GPIOB->PUPDR   |=  ((1 << 16) | (1 << 18));   // weak internal pull-up (extra help)
    GPIOB->AFR[1]  &= ~((0xF << 0) | (0xF << 4));
    GPIOB->AFR[1]  |=  ((4 << 0)   | (4 << 4));   // AF4 = I2C1

    I2C1->CR1 |= (1 << 15);                       // SWRST: clean slate
    I2C1->CR1 &= ~(1 << 15);
    I2C1->CR2   = 45;                             // APB1 = 45 MHz
    I2C1->CCR   = 225;                            // 100 kHz standard mode
    I2C1->TRISE = 46;
    I2C1->CR1  |= (1 << 0);                       // PE: peripheral on
}

int i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val) {
    I2C1->CR1 |= (1 << 8);                        // START
    WAIT(1 << 0);                                 // SB
    I2C1->DR = (addr << 1);                       // address + write
    WAIT(1 << 1);                                 // ADDR
    (void)I2C1->SR1; (void)I2C1->SR2;             // reading both clears ADDR
    WAIT(1 << 7);  I2C1->DR = reg;                // TXE, then register number
    WAIT(1 << 7);  I2C1->DR = val;                // TXE, then the value
    WAIT(1 << 2);                                 // BTF: last byte fully sent
    I2C1->CR1 |= (1 << 9);                        // STOP
    return 0;
}

int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, uint8_t n) {
    I2C1->CR1 |= (1 << 10);                       // ACK on

    I2C1->CR1 |= (1 << 8);                        // START
    WAIT(1 << 0);
    I2C1->DR = (addr << 1);                       // address + write
    WAIT(1 << 1);
    (void)I2C1->SR1; (void)I2C1->SR2;
    WAIT(1 << 7);  I2C1->DR = reg;                // "I want this register"
    WAIT(1 << 2);                                 // BTF

    I2C1->CR1 |= (1 << 8);                        // repeated START
    WAIT(1 << 0);
    I2C1->DR = (addr << 1) | 1;                   // address + read
    WAIT(1 << 1);
    if (n == 1) I2C1->CR1 &= ~(1 << 10);          // single byte: NACK it
    (void)I2C1->SR1; (void)I2C1->SR2;
    if (n == 1) I2C1->CR1 |= (1 << 9);            // and STOP right away

    for (uint8_t i = 0; i < n; i++) {
        if (n > 1 && i == n - 1) {                // before the last byte
            I2C1->CR1 &= ~(1 << 10);              // NACK = "that's all"
            I2C1->CR1 |= (1 << 9);                // STOP
        }
        WAIT(1 << 6);                             // RXNE: a byte arrived
        buf[i] = (uint8_t)I2C1->DR;
    }
    return 0;
}

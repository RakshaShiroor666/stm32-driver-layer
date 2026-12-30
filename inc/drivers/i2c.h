#ifndef I2C_H
#define I2C_H
#include "stm32f4xx.h"
void i2c1_init(void);
int  i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val);
int  i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, uint8_t n);
#endif

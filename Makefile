TARGET = firmware
MCU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

CFLAGS = $(MCU) -DSTM32F446xx -Wall -O0 -g -Iinc -Iinc/drivers
LDFLAGS = $(MCU) -TSTM32F446RETX_FLASH.ld -nostdlib

SRCS = startup_stm32f446xxxx.s src/system_stm32f4xx.c src/main.c \
       src/drivers/gpio.c src/drivers/clock.c src/drivers/pwm.c \
       src/drivers/exti.c src/drivers/systick.c src/drivers/uart.c \
       src/drivers/i2c.c src/drivers/wdg.c

all: $(TARGET).elf

$(TARGET).elf: $(SRCS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $(TARGET).elf
	$(OBJCOPY) -O binary $(TARGET).elf $(TARGET).bin

clean:
	del $(TARGET).elf $(TARGET).bin

flash: $(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $(TARGET).elf verify reset exit"	
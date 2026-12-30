# stm32-driver-layer

Bare-metal, register-level drivers for the STM32 Nucleo-F446RE (Cortex-M4, 180 MHz).
No HAL and no LL: CMSIS headers only, with a hand-written startup file and linker script.

## Drivers
| Driver | What it does |
|---|---|
| gpio | LED and button |
| clock | HSI to PLL to 180 MHz, flash wait states, bus prescalers |
| pwm | TIM2 PWM on PA5 (LED breathing) |
| exti | Button interrupt on PC13 through EXTI and NVIC |
| systick | 1 ms tick, millis(), delay_ms() |
| uart | USART2 at 115200: polling TX, DMA TX, circular DMA RX |
| i2c | I2C1 master at 100 kHz, with timeouts |
| wdg | Independent watchdog, about 1 s |

## Demo (src/main.c)
MPU6050 over I2C (PB8 = SCL, PB9 = SDA) streamed over UART with DMA,
a cooperative SysTick scheduler, a breathing LED, and watchdog recovery.

## Build and flash
Needs arm-none-eabi-gcc, make and OpenOCD.

    make
    make flash

Serial output: 115200 8N1 on the ST-Link virtual COM port.

## Layout
inc/ (headers), src/ (sources), startup_stm32f446xxxx.s, STM32F446RETX_FLASH.ld, Makefile

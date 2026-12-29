.syntax unified
.cpu cortex-m4
.fpu softvfp
.thumb

.global vectors
.global Reset_Handler

/* Stack top = end of RAM (128KB RAM starts at 0x20000000) */
.word _estack

.section .isr_vector,"a",%progbits
vectors:
    .word _estack              /* Initial stack pointer */
    .word Reset_Handler        /* Reset handler */
    .word Default_Handler      /* NMI */
    .word Default_Handler      /* Hard Fault */
    .word Default_Handler      /* Mem Manage */
    .word Default_Handler      /* Bus Fault */
    .word Default_Handler      /* Usage Fault */
    .word 0                    /* Reserved x4 */
    .word 0
    .word 0
    .word 0
    .word Default_Handler      /* SVCall */
    .word Default_Handler      /* Debug Monitor */
    .word 0                    /* Reserved */
    .word Default_Handler      /* PendSV */
    .word SysTick_Handler      /* SysTick */
         .word Default_Handler   /* IRQ0  - WWDG */
    .word Default_Handler   /* IRQ1  - PVD */
    .word Default_Handler   /* IRQ2  - TAMP_STAMP */
    .word Default_Handler   /* IRQ3  - RTC_WKUP */
    .word Default_Handler   /* IRQ4  - FLASH */
    .word Default_Handler   /* IRQ5  - RCC */
    .word Default_Handler   /* IRQ6  - EXTI0 */
    .word Default_Handler   /* IRQ7  - EXTI1 */
    .word Default_Handler   /* IRQ8  - EXTI2 */
    .word Default_Handler   /* IRQ9  - EXTI3 */
    .word Default_Handler   /* IRQ10 - EXTI4 */
    .word Default_Handler   /* IRQ11 - DMA1_Stream0 */
    .word Default_Handler   /* IRQ12 - DMA1_Stream1 */
    .word Default_Handler   /* IRQ13 - DMA1_Stream2 */
    .word Default_Handler   /* IRQ14 - DMA1_Stream3 */
    .word Default_Handler   /* IRQ15 - DMA1_Stream4 */
    .word Default_Handler   /* IRQ16 - DMA1_Stream5 */
    .word DMA1_Stream6_IRQHandler   /* IRQ17 - DMA1_Stream6 */
    .word Default_Handler   /* IRQ18 - ADC */
    .word Default_Handler   /* IRQ19 - CAN1_TX */
    .word Default_Handler   /* IRQ20 - CAN1_RX0 */
    .word Default_Handler   /* IRQ21 - CAN1_RX1 */
    .word Default_Handler   /* IRQ22 - CAN1_SCE */
    .word Default_Handler   /* IRQ23 - EXTI9_5 */
    .word Default_Handler   /* IRQ24 - TIM1_BRK_TIM9 */
    .word Default_Handler   /* IRQ25 - TIM1_UP_TIM10 */
    .word Default_Handler   /* IRQ26 - TIM1_TRG_COM_TIM11 */
    .word Default_Handler   /* IRQ27 - TIM1_CC */
    .word Default_Handler   /* IRQ28 - TIM2 */
    .word Default_Handler   /* IRQ29 - TIM3 */
    .word Default_Handler   /* IRQ30 - TIM4 */
    .word Default_Handler   /* IRQ31 - I2C1_EV */
    .word Default_Handler   /* IRQ32 - I2C1_ER */
    .word Default_Handler   /* IRQ33 - I2C2_EV */
    .word Default_Handler   /* IRQ34 - I2C2_ER */
    .word Default_Handler   /* IRQ35 - SPI1 */
    .word Default_Handler   /* IRQ36 - SPI2 */
    .word Default_Handler   /* IRQ37 - USART1 */
    .word USART2_IRQHandler    /* IRQ38 - USART2 */   /* IRQ38 - USART2 */
    .word Default_Handler   /* IRQ39 - USART3 */
    .word EXTI15_10_IRQHandler   /* IRQ40 - EXTI15_10 - OUR HANDLER */
    /* Add peripheral IRQ handlers later as you need them (EXTI, TIM, UART, etc.) */

.section .text
.thumb_func
Reset_Handler:
    /* Copy .data from FLASH to RAM */
    ldr r0, =_sdata
    ldr r1, =_edata
    ldr r2, =_sidata
copy_data:
    cmp r0, r1
    bge copy_data_done
    ldr r3, [r2]
    str r3, [r0]
    adds r0, r0, #4
    adds r2, r2, #4
    b copy_data
copy_data_done:

    /* Zero .bss in RAM */
    ldr r0, =_sbss
    ldr r1, =_ebss
zero_bss:
    cmp r0, r1
    bge zero_bss_done
    movs r2, #0
    str r2, [r0]
    adds r0, r0, #4
    b zero_bss
zero_bss_done:

    bl SystemInit
    bl main

.thumb_func
Default_Handler:
    b Default_Handler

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
    .word Default_Handler      /* SysTick */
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
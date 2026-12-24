/*
    ChibiOS - Copyright (C) 2026

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/**
 * @file    vectors.S
 * @brief   PLIC interrupt vector table for HPM5300 devices.
 *
 * @addtogroup HPM5300_STARTUP
 * @{
 */

#define _FROM_ASM_

#if !defined(__DOXYGEN__)
    .section .vector_table, "a", %progbits
    .globl __vector_table
    .p2align 2
    .type __vector_table, %object
__vector_table:
    /*
     * Entry 0 is the trap entry used by the HPM SDK vector table layout.
     * The ChibiOS RISCV-PLIC port runs in direct mode (mtvec = _start_trap)
     * and only indexes entries 1..72 with PLIC claim IDs.
     */
    .word _start_trap

    .macro HPM_PLIC_IRQ n
    .pushsection .text.default_isr_\n, "ax", @progbits
    .weak default_isr_\n
    .type default_isr_\n, @function
default_isr_\n:
    j default_irq_handler
    .size default_isr_\n, . - default_isr_\n
    .popsection
    .word default_isr_\n
    .endm

    HPM_PLIC_IRQ 1   /* GPIO0_A */
    HPM_PLIC_IRQ 2   /* GPIO0_B */
    HPM_PLIC_IRQ 3   /* GPIO0_X */
    HPM_PLIC_IRQ 4   /* GPIO0_Y */
    HPM_PLIC_IRQ 5   /* GPTMR0 */
    HPM_PLIC_IRQ 6   /* GPTMR1 */
    HPM_PLIC_IRQ 7   /* GPTMR2 */
    HPM_PLIC_IRQ 8   /* GPTMR3 */
    HPM_PLIC_IRQ 9   /* Reserved */
    HPM_PLIC_IRQ 10  /* Reserved */
    HPM_PLIC_IRQ 11  /* Reserved */
    HPM_PLIC_IRQ 12  /* Reserved */
    HPM_PLIC_IRQ 13  /* UART0 */
    HPM_PLIC_IRQ 14  /* UART1 */
    HPM_PLIC_IRQ 15  /* UART2 */
    HPM_PLIC_IRQ 16  /* UART3 */
    HPM_PLIC_IRQ 17  /* UART4 */
    HPM_PLIC_IRQ 18  /* UART5 */
    HPM_PLIC_IRQ 19  /* UART6 */
    HPM_PLIC_IRQ 20  /* UART7 */
    HPM_PLIC_IRQ 21  /* I2C0 */
    HPM_PLIC_IRQ 22  /* I2C1 */
    HPM_PLIC_IRQ 23  /* I2C2 */
    HPM_PLIC_IRQ 24  /* I2C3 */
    HPM_PLIC_IRQ 25  /* SPI0 */
    HPM_PLIC_IRQ 26  /* SPI1 */
    HPM_PLIC_IRQ 27  /* SPI2 */
    HPM_PLIC_IRQ 28  /* SPI3 */
    HPM_PLIC_IRQ 29  /* TSNS */
    HPM_PLIC_IRQ 30  /* MBX0A */
    HPM_PLIC_IRQ 31  /* MBX0B */
    HPM_PLIC_IRQ 32  /* EWDG0 */
    HPM_PLIC_IRQ 33  /* EWDG1 */
    HPM_PLIC_IRQ 34  /* HDMA */
    HPM_PLIC_IRQ 35  /* MCAN0 */
    HPM_PLIC_IRQ 36  /* MCAN1 */
    HPM_PLIC_IRQ 37  /* MCAN2 */
    HPM_PLIC_IRQ 38  /* MCAN3 */
    HPM_PLIC_IRQ 39  /* PTPC */
    HPM_PLIC_IRQ 40  /* PWM0 */
    HPM_PLIC_IRQ 41  /* QEI0 */
    HPM_PLIC_IRQ 42  /* SEI0[0] */
    HPM_PLIC_IRQ 43  /* MMC0 */
    HPM_PLIC_IRQ 44  /* TRGMUX0 */
    HPM_PLIC_IRQ 45  /* PWM1 */
    HPM_PLIC_IRQ 46  /* QEI1 */
    HPM_PLIC_IRQ 47  /* SEI0[1] */
    HPM_PLIC_IRQ 48  /* MMC1 */
    HPM_PLIC_IRQ 49  /* TRGMUX1 */
    HPM_PLIC_IRQ 50  /* RDC */
    HPM_PLIC_IRQ 51  /* USB0 */
    HPM_PLIC_IRQ 52  /* XPI0 */
    HPM_PLIC_IRQ 53  /* SDP */
    HPM_PLIC_IRQ 54  /* PSEC */
    HPM_PLIC_IRQ 55  /* SECMON */
    HPM_PLIC_IRQ 56  /* RNG */
    HPM_PLIC_IRQ 57  /* FUSE */
    HPM_PLIC_IRQ 58  /* ADC0 */
    HPM_PLIC_IRQ 59  /* ADC1 */
    HPM_PLIC_IRQ 60  /* DAC0 */
    HPM_PLIC_IRQ 61  /* DAC1 */
    HPM_PLIC_IRQ 62  /* ACMP_0 */
    HPM_PLIC_IRQ 63  /* ACMP_1 */
    HPM_PLIC_IRQ 64  /* SYSCTL */
    HPM_PLIC_IRQ 65  /* PGPIO */
    HPM_PLIC_IRQ 66  /* PTMR */
    HPM_PLIC_IRQ 67  /* PUART */
    HPM_PLIC_IRQ 68  /* PEWDG */
    HPM_PLIC_IRQ 69  /* BROWNOUT */
    HPM_PLIC_IRQ 70  /* PAD_WAKEUP */
    HPM_PLIC_IRQ 71  /* DEBUG0 */
    HPM_PLIC_IRQ 72  /* DEBUG1 */

    .size __vector_table, . - __vector_table
#endif /* !defined(__DOXYGEN__) */

/** @} */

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
 * @file    HPM5300/hpm5361.h
 * @brief   HPM5361 SoC base addresses and interrupt numbers.
 * @note    Addresses and IRQ assignments from the HPM SDK
 *          (soc/HPM5300/HPM5361/hpm_soc_ip.h and hpm_interrupt.h).
 *
 * @addtogroup HPM5300_HAL
 * @{
 */

#ifndef HPM5361_H
#define HPM5361_H

#include "hpm_regs.h"

/* Peripheral base addresses. */
#define HPM_SYSCTL_BASE                     (0xF4000000UL)
#define HPM_PLLCTLV2_BASE                   (0xF40C0000UL)
#define HPM_IOC_BASE                        (0xF4040000UL)
#define HPM_PIOC_BASE                       (0xF4118000UL)
#define HPM_GPIO0_BASE                      (0xF00D0000UL)
#define HPM_FGPIO_BASE                      (0x000C0000UL)
#define HPM_PGPIO_BASE                      (0xF411C000UL)
#define HPM_MCHTMR_BASE                     (0xE6000000UL)
#define HPM_PCFG_BASE                       (0xF4104000UL)
#define HPM_PLIC_BASE                       (0xE4000000UL)
#define HPM_GPTMR0_BASE                     (0xF0000000UL)
#define HPM_GPTMR1_BASE                     (0xF0004000UL)
#define HPM_GPTMR2_BASE                     (0xF0008000UL)
#define HPM_GPTMR3_BASE                     (0xF000C000UL)
#define HPM_I2C0_BASE                       (0xF0060000UL)
#define HPM_I2C1_BASE                       (0xF0064000UL)
#define HPM_I2C2_BASE                       (0xF0068000UL)
#define HPM_I2C3_BASE                       (0xF006C000UL)
#define HPM_SPI0_BASE                       (0xF0070000UL)
#define HPM_SPI1_BASE                       (0xF0074000UL)
#define HPM_SPI2_BASE                       (0xF0078000UL)
#define HPM_SPI3_BASE                       (0xF007C000UL)
#define HPM_ADC0_BASE                       (0xF3080000UL)
#define HPM_ADC1_BASE                       (0xF3084000UL)
#define HPM_DMAMUX_BASE                     (0xF00C4000UL)
#define HPM_HDMA_BASE                       (0xF00C8000UL)

#define HPM_SYSCTL                          ((SYSCTL_Type *) HPM_SYSCTL_BASE)
#define HPM_PLLCTLV2                        ((PLLCTLV2_Type *) HPM_PLLCTLV2_BASE)
#define HPM_IOC                             ((IOC_Type *) HPM_IOC_BASE)
#define HPM_PIOC                            ((IOC_Type *) HPM_PIOC_BASE)
#define HPM_GPIO0                           ((GPIO_Type *) HPM_GPIO0_BASE)
#define HPM_FGPIO                           ((GPIO_Type *) HPM_FGPIO_BASE)
#define HPM_PGPIO                           ((GPIO_Type *) HPM_PGPIO_BASE)
#define HPM_MCHTMR                          ((MCHTMR_Type *) HPM_MCHTMR_BASE)
#define HPM_PCFG                            ((PCFG_Type *) HPM_PCFG_BASE)
#define HPM_PLIC                            ((PLIC_Type *) HPM_PLIC_BASE)
#define HPM_GPTMR0                          ((GPTMR_Type *) HPM_GPTMR0_BASE)
#define HPM_GPTMR1                          ((GPTMR_Type *) HPM_GPTMR1_BASE)
#define HPM_GPTMR2                          ((GPTMR_Type *) HPM_GPTMR2_BASE)
#define HPM_GPTMR3                          ((GPTMR_Type *) HPM_GPTMR3_BASE)
#define HPM_I2C0                            ((I2C_Type *) HPM_I2C0_BASE)
#define HPM_I2C1                            ((I2C_Type *) HPM_I2C1_BASE)
#define HPM_I2C2                            ((I2C_Type *) HPM_I2C2_BASE)
#define HPM_I2C3                            ((I2C_Type *) HPM_I2C3_BASE)
#define HPM_SPI0                            ((SPI_Type *) HPM_SPI0_BASE)
#define HPM_SPI1                            ((SPI_Type *) HPM_SPI1_BASE)
#define HPM_SPI2                            ((SPI_Type *) HPM_SPI2_BASE)
#define HPM_SPI3                            ((SPI_Type *) HPM_SPI3_BASE)
#define HPM_ADC0                            ((ADC16_Type *) HPM_ADC0_BASE)
#define HPM_ADC1                            ((ADC16_Type *) HPM_ADC1_BASE)

/* PLIC interrupt source count. */
#define HPM_PLIC_NUM_IRQS                   (72U)

/* GPIO group indices used in GPIO_Type arrays. */
#define HPM_GPIO_GROUP_A                    (0U)
#define HPM_GPIO_GROUP_B                    (1U)
#define HPM_GPIO_GROUP_X                    (13U)
#define HPM_GPIO_GROUP_Y                    (14U)

/* IOC pad indices used in IOC_Type arrays. */
#define HPM_IOC_PAD_PA(pad)                 ((uint32_t)(pad))
#define HPM_IOC_PAD_PB(pad)                 (32UL + (uint32_t)(pad))
#define HPM_IOC_PAD_PX(pad)                 (416UL + (uint32_t)(pad))
#define HPM_IOC_PAD_PY(pad)                 (448UL + (uint32_t)(pad))

/* PLIC interrupt numbers. */
#define HPM_IRQ_GPIO0_A                     (1U)
#define HPM_IRQ_GPIO0_B                     (2U)
#define HPM_IRQ_GPIO0_X                     (3U)
#define HPM_IRQ_GPIO0_Y                     (4U)
#define HPM_IRQ_GPTMR0                      (5U)
#define HPM_IRQ_GPTMR1                      (6U)
#define HPM_IRQ_GPTMR2                      (7U)
#define HPM_IRQ_GPTMR3                      (8U)
#define HPM_IRQ_UART0                       (13U)
#define HPM_IRQ_UART1                       (14U)
#define HPM_IRQ_UART2                       (15U)
#define HPM_IRQ_UART3                       (16U)
#define HPM_IRQ_UART4                       (17U)
#define HPM_IRQ_UART5                       (18U)
#define HPM_IRQ_UART6                       (19U)
#define HPM_IRQ_UART7                       (20U)
#define HPM_IRQ_I2C0                        (21U)
#define HPM_IRQ_I2C1                        (22U)
#define HPM_IRQ_I2C2                        (23U)
#define HPM_IRQ_I2C3                        (24U)
#define HPM_IRQ_SPI0                        (25U)
#define HPM_IRQ_SPI1                        (26U)
#define HPM_IRQ_SPI2                        (27U)
#define HPM_IRQ_SPI3                        (28U)
#define HPM_IRQ_HDMA                        (34U)
#define HPM_IRQ_USB0                        (51U)
#define HPM_IRQ_XPI0                        (52U)
#define HPM_IRQ_ADC0                        (58U)
#define HPM_IRQ_ADC1                        (59U)

/* SYSCTL clock resource numbers. */
#define HPM_CLOCK_RESOURCE_AHB0             (256U)
#define HPM_CLOCK_RESOURCE_LMM0             (257U)
#define HPM_CLOCK_RESOURCE_MCHTMR0          (258U)
#define HPM_CLOCK_RESOURCE_ROM0             (259U)
#define HPM_CLOCK_RESOURCE_PTPC             (264U)
#define HPM_CLOCK_RESOURCE_GPTMR0           (269U)
#define HPM_CLOCK_RESOURCE_GPTMR1           (270U)
#define HPM_CLOCK_RESOURCE_GPTMR2           (271U)
#define HPM_CLOCK_RESOURCE_GPTMR3           (272U)
#define HPM_CLOCK_RESOURCE_I2C0             (273U)
#define HPM_CLOCK_RESOURCE_I2C1             (274U)
#define HPM_CLOCK_RESOURCE_I2C2             (275U)
#define HPM_CLOCK_RESOURCE_I2C3             (276U)
#define HPM_CLOCK_RESOURCE_SPI0             (277U)
#define HPM_CLOCK_RESOURCE_SPI1             (278U)
#define HPM_CLOCK_RESOURCE_SPI2             (279U)
#define HPM_CLOCK_RESOURCE_SPI3             (280U)
#define HPM_CLOCK_RESOURCE_UART0            (281U)
#define HPM_CLOCK_RESOURCE_UART1            (282U)
#define HPM_CLOCK_RESOURCE_UART2            (283U)
#define HPM_CLOCK_RESOURCE_UART3            (284U)
#define HPM_CLOCK_RESOURCE_UART4            (285U)
#define HPM_CLOCK_RESOURCE_UART5            (286U)
#define HPM_CLOCK_RESOURCE_UART6            (287U)
#define HPM_CLOCK_RESOURCE_UART7            (288U)
#define HPM_CLOCK_RESOURCE_ADC0             (294U)
#define HPM_CLOCK_RESOURCE_ADC1             (295U)
#define HPM_CLOCK_RESOURCE_MOT0             (301U)
#define HPM_CLOCK_RESOURCE_GPIO             (305U)
#define HPM_CLOCK_RESOURCE_HDMA             (306U)
#define HPM_CLOCK_RESOURCE_XPI0             (307U)
#define HPM_CLOCK_RESOURCE_USB0             (308U)

/* SYSCTL clock node numbers (indexes into SYSCTL->CLOCK). */
#define HPM_CLOCK_NODE_MCHTMR0              (0U)
#define HPM_CLOCK_NODE_GPTMR0               (5U)
#define HPM_CLOCK_NODE_GPTMR1               (6U)
#define HPM_CLOCK_NODE_GPTMR2               (7U)
#define HPM_CLOCK_NODE_GPTMR3               (8U)
#define HPM_CLOCK_NODE_I2C0                 (13U)
#define HPM_CLOCK_NODE_I2C1                 (14U)
#define HPM_CLOCK_NODE_I2C2                 (15U)
#define HPM_CLOCK_NODE_I2C3                 (16U)
#define HPM_CLOCK_NODE_SPI0                 (17U)
#define HPM_CLOCK_NODE_SPI1                 (18U)
#define HPM_CLOCK_NODE_SPI2                 (19U)
#define HPM_CLOCK_NODE_SPI3                 (20U)
#define HPM_CLOCK_NODE_UART0                (21U)
#define HPM_CLOCK_NODE_UART1                (22U)
#define HPM_CLOCK_NODE_UART2                (23U)
#define HPM_CLOCK_NODE_UART3                (24U)
#define HPM_CLOCK_NODE_UART4                (25U)
#define HPM_CLOCK_NODE_UART5                (26U)
#define HPM_CLOCK_NODE_UART6                (27U)
#define HPM_CLOCK_NODE_UART7                (28U)
#define HPM_CLOCK_NODE_ANA0                 (30U)
#define HPM_CLOCK_NODE_ANA1                 (31U)

/* Clock source selectors. */
#define HPM_CLOCK_SOURCE_OSC0               (0U)
#define HPM_CLOCK_SOURCE_PLL0_CLK0          (1U)
#define HPM_CLOCK_SOURCE_PLL0_CLK1          (2U)
#define HPM_CLOCK_SOURCE_PLL0_CLK2          (3U)

/* ADC clock source selectors (SYSCTL->ADCCLK). */
#define HPM_CLOCK_ADC_SOURCE_AHB0           (0U)
#define HPM_CLOCK_ADC_SOURCE_ANA            (1U)

/* Oscillator frequency. */
#define HPM_OSC24M_FREQ                     (24000000UL)

#endif /* HPM5361_H */

/** @} */

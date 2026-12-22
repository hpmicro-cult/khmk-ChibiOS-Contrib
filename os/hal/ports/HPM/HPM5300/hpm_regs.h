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
 * @file    HPM5300/hpm_regs.h
 * @brief   HPM5300 peripheral register definitions used by the HAL LLDs.
 * @note    Register layouts and bitfields are taken from the HPM SDK
 *          (soc/HPM5300/ip/hpm_*_regs.h, BSD-3-Clause).
 *
 * @addtogroup HPM5300_HAL
 * @{
 */

#ifndef HPM_REGS_H
#define HPM_REGS_H

#if !defined(__RW)
#define __RW volatile
#endif
#if !defined(__R)
#define __R volatile const
#endif
#if !defined(__W)
#define __W volatile
#endif

/**
 * @brief   Platform-level interrupt controller.
 */
typedef struct {
  __RW uint32_t FEATURE;                        /* 0x000: Feature enable.      */
  __RW uint32_t PRIORITY[72];                   /* 0x004: Source priorities.   */
  __R  uint8_t  RESERVED0[3804];
  __RW uint32_t PENDING[4];                     /* 0x1000: Pending status.     */
  __R  uint8_t  RESERVED1[112];
  __R  uint32_t TRIGGER[4];                     /* 0x1080: Trigger type.       */
  __R  uint8_t  RESERVED2[112];
  __R  uint32_t NUMBER;                         /* 0x1100: Source/target count.*/
  __R  uint32_t INFO;                           /* 0x1104: Version priority.   */
  __R  uint8_t  RESERVED3[3832];
  struct {
    __RW uint32_t INTEN[6];                     /* 0x2000: Machine interrupts. */
    __R  uint8_t  RESERVED0[104];
  } TARGETINT[1];
  __R  uint8_t  RESERVED4[2088832];
  struct {
    __RW uint32_t THRESHOLD;                    /* 0x200000: Priority limit.   */
    __RW uint32_t CLAIM;                        /* 0x200004: Claim/complete.   */
    __R  uint8_t  RESERVED0[1016];
    __RW uint32_t PPS;                          /* 0x200400: Priority stack.   */
    __R  uint8_t  RESERVED1[3068];
  } TARGETCONFIG[1];
} PLIC_Type;

/**
 * @brief   Machine timer.
 */
typedef struct {
  __RW uint64_t MTIME;                          /* 0x00: Machine time.         */
  __RW uint64_t MTIMECMP;                       /* 0x08: Machine time compare. */
} MCHTMR_Type;

/**
 * @brief   General purpose I/O.
 * @note    One array entry per GPIO group (GPIOA, GPIOB, GPIOX, GPIOY).
 */
typedef struct {
  struct {
    __R  uint32_t VALUE;                        /* 0x000: Input value.         */
    __R  uint8_t  RESERVED0[12];
  } DI[15];
  __R  uint8_t  RESERVED0[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x100: Output value.        */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } DO[15];
  __R  uint8_t  RESERVED1[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x200: Direction.           */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } OE[15];
  __R  uint8_t  RESERVED2[16];
  struct {
    __W  uint32_t VALUE;                        /* 0x300: Interrupt flag.      */
    __R  uint8_t  RESERVED0[12];
  } IF[15];
  __R  uint8_t  RESERVED3[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x400: Interrupt enable.    */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } IE[15];
  __R  uint8_t  RESERVED4[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x500: Interrupt polarity.  */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } PL[15];
  __R  uint8_t  RESERVED5[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x600: Interrupt type.      */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } TP[15];
  __R  uint8_t  RESERVED6[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x700: Asynchronous int.    */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } AS[15];
  __R  uint8_t  RESERVED7[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x800: Dual edge interrupt. */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } PD[15];
} GPIO_Type;

/**
 * @brief   I/O pad configuration (IOC and PIOC).
 */
typedef struct {
  struct {
    __RW uint32_t FUNC_CTL;                     /* 0x00: Function select.      */
    __RW uint32_t PAD_CTL;                      /* 0x04: Pad settings.         */
  } PAD[456];
} IOC_Type;

/**
 * @brief   PLL controller (PLL0/PLL1).
 */
typedef struct {
  __RW uint32_t XTAL;                           /* 0x000: OSC configuration.   */
  __R  uint8_t  RESERVED0[124];
  struct {
    __RW uint32_t MFI;                          /* 0x080: Multiplier.          */
    __RW uint32_t MFN;                          /* 0x084: Fraction numerator.  */
    __RW uint32_t MFD;                          /* 0x088: Fraction divisor.    */
    __RW uint32_t SS_STEP;
    __RW uint32_t SS_STOP;
    __RW uint32_t CONFIG;
    __RW uint32_t LOCKTIME;
    __RW uint32_t STEPTIME;
    __RW uint32_t ADVANCED;
    __R  uint8_t  RESERVED0[28];
    __RW uint32_t DIV[3];                       /* 0x0C0: Post dividers.       */
    __R  uint8_t  RESERVED1[52];
  } PLL[2];
} PLLCTLV2_Type;

/**
 * @brief   Power control (DCDC and LDO).
 */
typedef struct {
  __RW uint32_t BANDGAP;                        /* 0x00: Bandgap control.      */
  __RW uint32_t LDO1P1;                         /* 0x04: 1.1V LDO.             */
  __RW uint32_t LDO2P5;                         /* 0x08: 2.5V LDO.             */
  __R  uint8_t  RESERVED0[4];
  __RW uint32_t DCDC_MODE;                      /* 0x10: DCDC mode/voltage.    */
  __RW uint32_t DCDC_LPMODE;                    /* 0x14: DCDC low power mode.  */
  __RW uint32_t DCDC_PROT;                      /* 0x18: DCDC protection.      */
  __RW uint32_t DCDC_CURRENT;                   /* 0x1C: DCDC current.         */
  __RW uint32_t DCDC_ADVMODE;                   /* 0x20: DCDC advance setting. */
  __RW uint32_t DCDC_ADVPARAM;                  /* 0x24: DCDC advance param.   */
  __RW uint32_t DCDC_MISC;                      /* 0x28: DCDC misc.            */
  __RW uint32_t DCDC_DEBUG;                     /* 0x2C: DCDC debug.           */
  __RW uint32_t DCDC_START_TIME;                /* 0x30: DCDC start time.      */
  __RW uint32_t DCDC_RESUME_TIME;               /* 0x34: DCDC resume time.     */
  __R  uint8_t  RESERVED1[8];
  __RW uint32_t POWER_TRAP;                     /* 0x40: Power trap.           */
  __RW uint32_t WAKE_CAUSE;                     /* 0x44: Wakeup cause.         */
  __RW uint32_t WAKE_MASK;                      /* 0x48: Wakeup mask.          */
  __RW uint32_t SCG_CTRL;                       /* 0x4C: PMIC clock gate.      */
  __R  uint8_t  RESERVED2[16];
  __RW uint32_t RC24M;                          /* 0x60: RC24M config.         */
  __RW uint32_t RC24M_TRACK;                    /* 0x64: RC24M track mode.     */
  __RW uint32_t TRACK_TARGET;                   /* 0x68: RC24M track target.   */
  __R  uint32_t STATUS;                         /* 0x6C: RC24M track status.   */
} PCFG_Type;

/**
 * @brief   System controller (clocks, groups, resets, power).
 */
typedef struct {
  __RW uint32_t RESOURCE[311];                  /* 0x0000: Resource control.   */
  __R  uint8_t  RESERVED0[804];
  struct {
    __RW uint32_t VALUE;                        /* 0x0800: Group setting.      */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } GROUP0[2];
  __R  uint8_t  RESERVED1[224];
  struct {
    __RW uint32_t VALUE;                        /* 0x0900: Group affiliation.  */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } AFFILIATE[1];
  __R  uint8_t  RESERVED2[16];
  struct {
    __RW uint32_t VALUE;                        /* 0x0920: Retention control.  */
    __RW uint32_t SET;
    __RW uint32_t CLEAR;
    __RW uint32_t TOGGLE;
  } RETENTION[1];
  __R  uint8_t  RESERVED3[1744];
  struct {
    __RW uint32_t STATUS;                       /* 0x1000: Power setting.      */
    __RW uint32_t LF_WAIT;
    __R  uint8_t  RESERVED0[4];
    __RW uint32_t OFF_WAIT;
    __RW uint32_t RET_WAIT;
  } POWER[1];
  __R  uint8_t  RESERVED4[1004];
  struct {
    __RW uint32_t CONTROL;                      /* 0x1400: Reset setting.      */
    __RW uint32_t CONFIG;
    __R  uint8_t  RESERVED0[4];
    __RW uint32_t COUNTER;
  } RESET[2];
  __R  uint8_t  RESERVED5[992];
  __RW uint32_t CLOCK_CPU[1];                   /* 0x1800: CPU0 clock.         */
  __RW uint32_t CLOCK[36];                      /* 0x1804: Clock nodes.        */
  __R  uint8_t  RESERVED6[876];
  __RW uint32_t ADCCLK[2];                      /* 0x1C00: ADC analog clocks.  */
  __RW uint32_t DACCLK[2];                      /* 0x1C08: DAC analog clocks.  */
  __R  uint8_t  RESERVED7[1008];
  __RW uint32_t GLOBAL00;                       /* 0x2000: Clock scenario.     */
  __R  uint8_t  RESERVED8[1020];
  struct {
    __RW uint32_t CONTROL;                      /* 0x2400: Monitor control.    */
    __R  uint32_t CURRENT;
    __RW uint32_t LOW_LIMIT;
    __RW uint32_t HIGH_LIMIT;
    __R  uint8_t  RESERVED0[16];
  } MONITOR[4];
  __R  uint8_t  RESERVED9[896];
  struct {
    __RW uint32_t LP;                           /* 0x2800: CPU0 LP control.    */
    __RW uint32_t LOCK;
    __RW uint32_t GPR[14];
    __R  uint32_t WAKEUP_STATUS[4];
    __R  uint8_t  RESERVED0[48];
    __RW uint32_t WAKEUP_ENABLE[4];
    __R  uint8_t  RESERVED1[880];
  } CPU[1];
} SYSCTL_Type;

/* PLIC. */
#define PLIC_FEATURE_VECTORED_MASK          (0x2U)
#define PLIC_FEATURE_PREEMPT_MASK           (0x1U)
#define PLIC_PRIORITY_PRIORITY_MASK         (0xFFFFFFFFUL)
#define PLIC_PRIORITY_PRIORITY_SET(x)       (((uint32_t)(x) << 0U) & PLIC_PRIORITY_PRIORITY_MASK)
#define PLIC_TARGETINT_INTEN_INTERRUPT_MASK (0xFFFFFFFFUL)
#define PLIC_TARGETINT_INTEN_INTERRUPT_SET(x) (((uint32_t)(x) << 0U) & PLIC_TARGETINT_INTEN_INTERRUPT_MASK)
#define PLIC_TARGETCONFIG_THRESHOLD_THRESHOLD_MASK (0xFFFFFFFFUL)
#define PLIC_TARGETCONFIG_THRESHOLD_THRESHOLD_SET(x) (((uint32_t)(x) << 0U) & PLIC_TARGETCONFIG_THRESHOLD_THRESHOLD_MASK)

/* MCHTMR. */
#define MCHTMR_MTIME_MTIME_MASK             (0xFFFFFFFFFFFFFFFFULL)
#define MCHTMR_MTIMECMP_MTIMECMP_MASK       (0xFFFFFFFFFFFFFFFFULL)

/* PLLCTLV2. */
#define PLLCTLV2_XTAL_BUSY_MASK             (0x80000000UL)
#define PLLCTLV2_XTAL_RESPONSE_MASK         (0x20000000UL)
#define PLLCTLV2_XTAL_ENABLE_MASK           (0x10000000UL)
#define PLLCTLV2_XTAL_RAMP_TIME_MASK        (0xFFFFFUL)
#define PLLCTLV2_XTAL_RAMP_TIME_SET(x)      (((uint32_t)(x) << 0U) & PLLCTLV2_XTAL_RAMP_TIME_MASK)
#define PLLCTLV2_PLL_MFI_BUSY_MASK          (0x80000000UL)
#define PLLCTLV2_PLL_MFI_RESPONSE_MASK      (0x20000000UL)
#define PLLCTLV2_PLL_MFI_ENABLE_MASK        (0x10000000UL)
#define PLLCTLV2_PLL_MFI_MFI_MASK           (0x7FU)
#define PLLCTLV2_PLL_MFI_MFI_SET(x)         (((uint32_t)(x) << 0U) & PLLCTLV2_PLL_MFI_MFI_MASK)
#define PLLCTLV2_PLL_MFN_MFN_MASK           (0x3FFFFFFFUL)
#define PLLCTLV2_PLL_MFD_MFD_MASK           (0x3FFFFFFFUL)
#define PLLCTLV2_PLL_DIV_BUSY_MASK          (0x80000000UL)
#define PLLCTLV2_PLL_DIV_RESPONSE_MASK      (0x20000000UL)
#define PLLCTLV2_PLL_DIV_ENABLE_MASK        (0x10000000UL)
#define PLLCTLV2_PLL_DIV_DIV_MASK           (0x3FU)
#define PLLCTLV2_PLL_DIV_DIV_SET(x)         (((uint32_t)(x) << 0U) & PLLCTLV2_PLL_DIV_DIV_MASK)

/* SYSCTL resources and clock nodes. */
#define SYSCTL_RESOURCE_GLB_BUSY_MASK       (0x80000000UL)
#define SYSCTL_RESOURCE_LOC_BUSY_MASK       (0x40000000UL)
#define SYSCTL_RESOURCE_MODE_MASK           (0x3UL)
#define SYSCTL_RESOURCE_MODE_SET(x)         (((uint32_t)(x) << 0U) & SYSCTL_RESOURCE_MODE_MASK)
#define SYSCTL_RESOURCE_MODE_GET(x)         (((uint32_t)(x) & SYSCTL_RESOURCE_MODE_MASK) >> 0U)
#define SYSCTL_RESOURCE_LINKABLE_START      (256U)
#define SYSCTL_RESOURCE_END                 (311U)

#define SYSCTL_GROUP0_SET_LINK_MASK         (0xFFFFFFFFUL)
#define SYSCTL_GROUP0_CLEAR_LINK_MASK       (0xFFFFFFFFUL)

#define SYSCTL_AFFILIATE_SET_LINK_MASK      (0xFU)
#define SYSCTL_AFFILIATE_SET_LINK_SET(x)    (((uint32_t)(x) << 0U) & SYSCTL_AFFILIATE_SET_LINK_MASK)

#define SYSCTL_ADCCLK_MUX_MASK              (0x100U)
#define SYSCTL_ADCCLK_MUX_SET(x)            (((uint32_t)(x) << 8U) & SYSCTL_ADCCLK_MUX_MASK)

#define SYSCTL_CLOCK_CPU_GLB_BUSY_MASK      (0x80000000UL)
#define SYSCTL_CLOCK_CPU_SUB0_DIV_MASK      (0xF0000UL)
#define SYSCTL_CLOCK_CPU_SUB0_DIV_SET(x)    (((uint32_t)(x) << 16U) & SYSCTL_CLOCK_CPU_SUB0_DIV_MASK)
#define SYSCTL_CLOCK_CPU_MUX_MASK           (0x700U)
#define SYSCTL_CLOCK_CPU_MUX_SET(x)         (((uint32_t)(x) << 8U) & SYSCTL_CLOCK_CPU_MUX_MASK)
#define SYSCTL_CLOCK_CPU_DIV_MASK           (0xFFU)
#define SYSCTL_CLOCK_CPU_DIV_SET(x)         (((uint32_t)(x) << 0U) & SYSCTL_CLOCK_CPU_DIV_MASK)

#define SYSCTL_CLOCK_GLB_BUSY_MASK          (0x80000000UL)
#define SYSCTL_CLOCK_LOC_BUSY_MASK          (0x40000000UL)
#define SYSCTL_CLOCK_MUX_MASK               (0x700U)
#define SYSCTL_CLOCK_MUX_SET(x)             (((uint32_t)(x) << 8U) & SYSCTL_CLOCK_MUX_MASK)
#define SYSCTL_CLOCK_DIV_MASK               (0xFFU)
#define SYSCTL_CLOCK_DIV_SET(x)             (((uint32_t)(x) << 0U) & SYSCTL_CLOCK_DIV_MASK)

#define SYSCTL_GLOBAL00_MUX_MASK            (0xFFU)
#define SYSCTL_GLOBAL00_MUX_SET(x)          (((uint32_t)(x) << 0U) & SYSCTL_GLOBAL00_MUX_MASK)

/* PCFG. */
#define PCFG_DCDC_MODE_READY_MASK           (0x10000000UL)
#define PCFG_DCDC_MODE_MODE_MASK            (0x70000UL)
#define PCFG_DCDC_MODE_MODE_SET(x)          (((uint32_t)(x) << 16U) & PCFG_DCDC_MODE_MODE_MASK)
#define PCFG_DCDC_MODE_MODE_GET(x)          (((uint32_t)(x) & PCFG_DCDC_MODE_MODE_MASK) >> 16U)
#define PCFG_DCDC_MODE_VOLT_MASK            (0xFFFU)
#define PCFG_DCDC_MODE_VOLT_SET(x)          (((uint32_t)(x) << 0U) & PCFG_DCDC_MODE_VOLT_MASK)
#define PCFG_DCDC_MODE_VOLT_GET(x)          (((uint32_t)(x) & PCFG_DCDC_MODE_VOLT_MASK) >> 0U)
#define PCFG_DCDC_ADVMODE_EN_DCM_MASK       (0x1UL)
#define PCFG_DCDC_ADVPARAM_MIN_DUT_MASK     (0x7F00UL)
#define PCFG_DCDC_ADVPARAM_MIN_DUT_SET(x)   (((uint32_t)(x) << 8U) & PCFG_DCDC_ADVPARAM_MIN_DUT_MASK)
#define PCFG_DCDC_PROT_DISABLE_SHORT_MASK   (0x80UL)
#define PCFG_DCDC_PROT_SHORT_CURRENT_MASK   (0x10UL)

/* IOC. */
#define IOC_PAD_FUNC_CTL_LOOP_BACK_MASK     (0x10000UL)
#define IOC_PAD_FUNC_CTL_ANALOG_MASK        (0x100UL)
#define IOC_PAD_FUNC_CTL_ALT_SELECT_MASK    (0x1FU)
#define IOC_PAD_FUNC_CTL_ALT_SELECT_SET(x)  (((uint32_t)(x) << 0U) & IOC_PAD_FUNC_CTL_ALT_SELECT_MASK)
#define IOC_PAD_PAD_CTL_HYS_MASK            (0x1000000UL)
#define IOC_PAD_PAD_CTL_HYS_SET(x)          (((uint32_t)(x) << 24U) & IOC_PAD_PAD_CTL_HYS_MASK)
#define IOC_PAD_PAD_CTL_PRS_MASK            (0x300000UL)
#define IOC_PAD_PAD_CTL_PRS_SET(x)          (((uint32_t)(x) << 20U) & IOC_PAD_PAD_CTL_PRS_MASK)
#define IOC_PAD_PAD_CTL_PS_MASK             (0x40000UL)
#define IOC_PAD_PAD_CTL_PS_SET(x)           (((uint32_t)(x) << 18U) & IOC_PAD_PAD_CTL_PS_MASK)
#define IOC_PAD_PAD_CTL_PE_MASK             (0x20000UL)
#define IOC_PAD_PAD_CTL_PE_SET(x)           (((uint32_t)(x) << 17U) & IOC_PAD_PAD_CTL_PE_MASK)
#define IOC_PAD_PAD_CTL_KE_MASK             (0x10000UL)
#define IOC_PAD_PAD_CTL_KE_SET(x)           (((uint32_t)(x) << 16U) & IOC_PAD_PAD_CTL_KE_MASK)
#define IOC_PAD_PAD_CTL_OD_MASK             (0x100UL)
#define IOC_PAD_PAD_CTL_OD_SET(x)           (((uint32_t)(x) << 8U) & IOC_PAD_PAD_CTL_OD_MASK)
#define IOC_PAD_PAD_CTL_SR_MASK             (0x40UL)
#define IOC_PAD_PAD_CTL_SR_SET(x)           (((uint32_t)(x) << 6U) & IOC_PAD_PAD_CTL_SR_MASK)
#define IOC_PAD_PAD_CTL_SPD_MASK            (0x30UL)
#define IOC_PAD_PAD_CTL_SPD_SET(x)          (((uint32_t)(x) << 4U) & IOC_PAD_PAD_CTL_SPD_MASK)
#define IOC_PAD_PAD_CTL_DS_MASK             (0x7UL)
#define IOC_PAD_PAD_CTL_DS_SET(x)           (((uint32_t)(x) << 0U) & IOC_PAD_PAD_CTL_DS_MASK)

/* GPIO. */
#define GPIO_IF_VALUE_IRQ_FLAG_MASK         (0xFFFFFFFFUL)
#define GPIO_IE_VALUE_IRQ_EN_MASK           (0xFFFFFFFFUL)
#define GPIO_PL_VALUE_MASK                  (0xFFFFFFFFUL)
#define GPIO_TP_VALUE_MASK                  (3UL)

#endif /* HPM_REGS_H */

/** @} */

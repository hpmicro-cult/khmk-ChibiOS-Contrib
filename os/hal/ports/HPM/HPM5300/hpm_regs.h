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
 * @brief   General purpose timer (GPTMR).
 */
typedef struct {
  struct {
    __RW uint32_t CR;                           /* 0x00: Control.              */
    __RW uint32_t CMP[2];                       /* 0x04: Compare values.       */
    __RW uint32_t RLD;                          /* 0x0C: Reload.               */
    __RW uint32_t CNTUPTVAL;                    /* 0x10: Counter update value. */
    __R  uint8_t  RESERVED0[12];
    __RW uint32_t CAPPOS;                       /* 0x20: Capture posedge.      */
    __RW uint32_t CAPNEG;                       /* 0x24: Capture negedge.      */
    __RW uint32_t CAPPRD;                       /* 0x28: Capture period.       */
    __RW uint32_t CAPDTY;                       /* 0x2C: Capture duty.         */
    __RW uint32_t CNT;                          /* 0x30: Counter.              */
    __R  uint8_t  RESERVED1[12];
  } CHANNEL[4];
  __R  uint8_t  RESERVED0[256];
  __RW uint32_t SR;                             /* 0x200: Status.              */
  __RW uint32_t IRQEN;                          /* 0x204: Interrupt enable.    */
  __RW uint32_t GCR;                            /* 0x208: Global control.      */
} GPTMR_Type;

/**
 * @brief   Serial peripheral interface (SPI).
 */
typedef struct {
  __R  uint8_t  RESERVED0[4];
  __R  uint32_t WR_TRANS_CNT;                   /* 0x04: Write transfer count. */
  __R  uint32_t RD_TRANS_CNT;                   /* 0x08: Read transfer count.  */
  __R  uint8_t  RESERVED1[4];
  __RW uint32_t TRANSFMT;                       /* 0x10: Transfer format.      */
  __RW uint32_t DIRECTIO;                       /* 0x14: Direct I/O.           */
  __R  uint8_t  RESERVED2[8];
  __RW uint32_t TRANSCTRL;                      /* 0x20: Transfer control.     */
  __RW uint32_t CMD;                            /* 0x24: Command.              */
  __RW uint32_t ADDR;                           /* 0x28: Address.              */
  __RW uint32_t DATA;                           /* 0x2C: Data.                 */
  __RW uint32_t CTRL;                           /* 0x30: Control.              */
  __RW uint32_t STATUS;                         /* 0x34: Status.               */
  __RW uint32_t INTREN;                         /* 0x38: Interrupt enable.     */
  __RW uint32_t INTRST;                         /* 0x3C: Interrupt status.     */
  __RW uint32_t TIMING;                         /* 0x40: Timing.               */
  __R  uint8_t  RESERVED3[28];
  __RW uint32_t SLVST;                          /* 0x60: Slave status.         */
  __RW uint32_t SLVDATACNT;                     /* 0x64: Slave data count.     */
  __RW uint32_t SLVDATAWCNT;                    /* 0x68: Slave write count.    */
  __RW uint32_t SLVDATARCNT;                    /* 0x6C: Slave read count.     */
  __R  uint8_t  RESERVED4[12];
  __RW uint32_t CONFIG;                         /* 0x7C: Configuration.        */
} SPI_Type;

/**
 * @brief   I2C controller.
 */
typedef struct {
  __R  uint8_t  RESERVED0[16];
  __RW uint32_t CFG;                            /* 0x10: Configuration.        */
  __RW uint32_t INTEN;                          /* 0x14: Interrupt enable.     */
  __RW uint32_t STATUS;                         /* 0x18: Status.               */
  __RW uint32_t ADDR;                           /* 0x1C: Address.              */
  __RW uint32_t DATA;                           /* 0x20: Data.                 */
  __RW uint32_t CTRL;                           /* 0x24: Control.              */
  __RW uint32_t CMD;                            /* 0x28: Command.              */
  __RW uint32_t SETUP;                          /* 0x2C: Setup/timing.         */
  __RW uint32_t TPM;                            /* 0x30: Timing parameter.     */
} I2C_Type;

/**
 * @brief   16-bit analog-to-digital converter (ADC16).
 */
typedef struct {
  __RW uint32_t CONFIG[12];                     /* 0x000: Channel configs.     */
  __RW uint32_t TRG_DMA_ADDR;                   /* 0x030: Trigger DMA address. */
  __RW uint32_t TRG_SW_STA;                     /* 0x034: SW trigger status.   */
  __R  uint8_t  RESERVED0[968];
  __R  uint32_t BUS_RESULT[16];                 /* 0x400: Channel results.     */
  __R  uint8_t  RESERVED1[192];
  __RW uint32_t BUF_CFG0;                       /* 0x500: Buffer config.       */
  __R  uint8_t  RESERVED2[764];
  __RW uint32_t SEQ_CFG0;                       /* 0x800: Sequence config.     */
  __RW uint32_t SEQ_DMA_ADDR;                   /* 0x804: Sequence DMA addr.   */
  __RW uint32_t SEQ_WR_ADDR;                    /* 0x808: Sequence write addr. */
  __RW uint32_t SEQ_DMA_CFG;                    /* 0x80C: Sequence DMA config. */
  __RW uint32_t SEQ_QUE[16];                    /* 0x810: Sequence queue.      */
  __RW uint32_t SEQ_HIGH_CFG;                   /* 0x850: High-half DMA cfg.   */
  __R  uint8_t  RESERVED3[940];
  struct {
    __RW uint32_t PRD_CFG;                      /* 0x00: Period config.        */
    __RW uint32_t PRD_THSHD_CFG;                /* 0x04: Threshold config.     */
    __R  uint32_t PRD_RESULT;                   /* 0x08: Period result.        */
    __R  uint8_t  RESERVED0[4];
  } PRD_CFG[16];                                /* 0xC00: Period channels.     */
  __R  uint8_t  RESERVED4[768];
  __RW uint32_t SAMPLE_CFG[16];                 /* 0x1000: Sample configs.     */
  __R  uint8_t  RESERVED5[196];
  __RW uint32_t CONV_CFG1;                      /* 0x1104: Conversion config.  */
  __RW uint32_t ADC_CFG0;                       /* 0x1108: ADC config.         */
  __R  uint8_t  RESERVED6[4];
  __RW uint32_t INT_STS;                        /* 0x1110: Interrupt status.   */
  __RW uint32_t INT_EN;                         /* 0x1114: Interrupt enable.   */
  __R  uint8_t  RESERVED7[232];
  __RW uint32_t ANA_CTRL0;                      /* 0x1200: Analog control 0.   */
  __R  uint8_t  RESERVED8[12];
  __RW uint32_t ANA_STATUS;                     /* 0x1210: Analog status.      */
  __R  uint8_t  RESERVED9[492];
  __RW uint16_t ADC16_PARAMS[34];               /* 0x1400: Calibration params. */
  __RW uint32_t ADC16_CONFIG0;                  /* 0x1444: ADC16 config 0.     */
  __R  uint8_t  RESERVED10[24];
  __RW uint32_t ADC16_CONFIG1;                  /* 0x1460: ADC16 config 1.     */
} ADC16_Type;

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

/* GPTMR. */
#define GPTMR_CR_CNTUPT_MASK                (0x80000000UL)
#define GPTMR_CR_OPMODE_MASK                (0x20000UL)
#define GPTMR_CR_MONITOR_SEL_MASK           (0x10000UL)
#define GPTMR_CR_MONITOR_EN_MASK            (0x8000UL)
#define GPTMR_CR_CNTRST_MASK                (0x4000UL)
#define GPTMR_CR_SYNCFLW_MASK               (0x2000UL)
#define GPTMR_CR_SYNCIFEN_MASK              (0x1000UL)
#define GPTMR_CR_SYNCIREN_MASK              (0x800UL)
#define GPTMR_CR_CEN_MASK                   (0x400UL)
#define GPTMR_CR_CMPINIT_MASK               (0x200UL)
#define GPTMR_CR_CMPEN_MASK                 (0x100UL)
#define GPTMR_CR_DMASEL_MASK                (0xC0UL)
#define GPTMR_CR_DMASEL_SHIFT               (6U)
#define GPTMR_CR_DMAEN_MASK                 (0x20UL)
#define GPTMR_CR_SWSYNCIEN_MASK             (0x10UL)
#define GPTMR_CR_DBGPAUSE_MASK              (0x8UL)
#define GPTMR_CR_CAPMODE_MASK               (0x7UL)
#define GPTMR_CR_CAPMODE_SHIFT              (0U)
#define GPTMR_GCR_SYNC_MASK                 (1UL)

/* SPI. */
#define SPI_TRANSFMT_ADDRLEN_MASK           (0x30000UL)
#define SPI_TRANSFMT_ADDRLEN_SHIFT          (16U)
#define SPI_TRANSFMT_DATALEN_MASK           (0x1F00UL)
#define SPI_TRANSFMT_DATALEN_SHIFT          (8U)
#define SPI_TRANSFMT_DATAMERGE_MASK         (0x80UL)
#define SPI_TRANSFMT_MOSIBIDIR_MASK         (0x10UL)
#define SPI_TRANSFMT_LSB_MASK               (0x8UL)
#define SPI_TRANSFMT_SLVMODE_MASK           (0x4UL)
#define SPI_TRANSFMT_CPOL_MASK              (0x2UL)
#define SPI_TRANSFMT_CPHA_MASK              (0x1UL)
#define SPI_TRANSCTRL_SLVDATAONLY_MASK      (0x80000000UL)
#define SPI_TRANSCTRL_CMDEN_MASK            (0x40000000UL)
#define SPI_TRANSCTRL_ADDREN_MASK           (0x20000000UL)
#define SPI_TRANSCTRL_ADDRFMT_MASK          (0x10000000UL)
#define SPI_TRANSCTRL_TRANSMODE_MASK        (0xF000000UL)
#define SPI_TRANSCTRL_TRANSMODE_SHIFT       (24U)
#define SPI_TRANSCTRL_DUALQUAD_MASK         (0xC00000UL)
#define SPI_TRANSCTRL_DUALQUAD_SHIFT        (22U)
#define SPI_TRANSCTRL_TOKENEN_MASK          (0x200000UL)
#define SPI_TRANSCTRL_WRTRANCNT_MASK        (0x1FF000UL)
#define SPI_TRANSCTRL_WRTRANCNT_SHIFT       (12U)
#define SPI_TRANSCTRL_TOKENVALUE_MASK       (0x800UL)
#define SPI_TRANSCTRL_DUMMYCNT_MASK         (0x600UL)
#define SPI_TRANSCTRL_DUMMYCNT_SHIFT        (9U)
#define SPI_TRANSCTRL_RDTRANCNT_MASK        (0x1FFUL)
#define SPI_TRANSCTRL_RDTRANCNT_SET(x)      (((uint32_t)(x) << 0U) & SPI_TRANSCTRL_RDTRANCNT_MASK)
#define SPI_TRANSCTRL_TRANSMODE_SET(x)      (((uint32_t)(x) << 24U) & SPI_TRANSCTRL_TRANSMODE_MASK)
#define SPI_TRANSCTRL_DUALQUAD_SET(x)       (((uint32_t)(x) << 22U) & SPI_TRANSCTRL_DUALQUAD_MASK)
#define SPI_CTRL_CS_EN_MASK                 (0xF000000UL)
#define SPI_CTRL_CS_EN_SHIFT                (24U)
#define SPI_CTRL_TXTHRES_MASK               (0xFF0000UL)
#define SPI_CTRL_TXTHRES_SHIFT              (16U)
#define SPI_CTRL_RXTHRES_MASK               (0xFF00UL)
#define SPI_CTRL_RXTHRES_SHIFT              (8U)
#define SPI_CTRL_TXDMAEN_MASK               (0x10UL)
#define SPI_CTRL_RXDMAEN_MASK               (0x8UL)
#define SPI_CTRL_TXFIFORST_MASK             (0x4UL)
#define SPI_CTRL_RXFIFORST_MASK             (0x2UL)
#define SPI_CTRL_SPIRST_MASK                (0x1UL)
#define SPI_STATUS_TXFULL_MASK              (0x800000UL)
#define SPI_STATUS_TXEMPTY_MASK             (0x400000UL)
#define SPI_STATUS_RXFULL_MASK              (0x8000UL)
#define SPI_STATUS_RXEMPTY_MASK             (0x4000UL)
#define SPI_STATUS_SPIACTIVE_MASK           (0x1UL)
#define SPI_INTR_END_MASK                   (0x10UL)
#define SPI_INTR_TXFIFO_MASK                (0x8UL)
#define SPI_INTR_RXFIFO_MASK                (0x4UL)
#define SPI_INTR_TXUNDERRUN_MASK            (0x2UL)
#define SPI_INTR_RXOVERFLOW_MASK            (0x1UL)
#define SPI_TIMING_SCLK_DIV_MASK            (0xFFUL)
#define SPI_TIMING_SCLK_DIV_SET(x)          (((uint32_t)(x) << 0U) & SPI_TIMING_SCLK_DIV_MASK)
#define SPI_TIMING_CSHT_MASK                (0xFF00UL)
#define SPI_TIMING_CSHT_SET(x)              (((uint32_t)(x) << 8U) & SPI_TIMING_CSHT_MASK)
#define SPI_TIMING_CS2SCLK_MASK             (0xF0000000UL)
#define SPI_TIMING_CS2SCLK_SET(x)           (((uint32_t)(x) << 28U) & SPI_TIMING_CS2SCLK_MASK)
#define SPI_TRANSFMT_DATALEN_SET(x)         (((uint32_t)(x) << 8U) & SPI_TRANSFMT_DATALEN_MASK)
#define SPI_TRANSFMT_ADDRLEN_SET(x)         (((uint32_t)(x) << 16U) & SPI_TRANSFMT_ADDRLEN_MASK)

/* I2C. */
#define I2C_CFG_FIFOSIZE_MASK               (0x3UL)
#define I2C_CMD_CMD_MASK                    (0x7UL)
#define I2C_CMD_CMD_SET(x)                  (((uint32_t)(x) << 0U) & I2C_CMD_CMD_MASK)
#define I2C_CTRL_DATACNT_HIGH_MASK          (0xFF000000UL)
#define I2C_CTRL_DATACNT_HIGH_SHIFT         (24U)
#define I2C_CTRL_RESET_LEN_MASK             (0xF00000UL)
#define I2C_CTRL_RESET_LEN_SHIFT            (20U)
#define I2C_CTRL_RESET_HOLD_SCKIN_MASK      (0x4000UL)
#define I2C_CTRL_RESET_ON_MASK              (0x2000UL)
#define I2C_CTRL_PHASE_START_MASK           (0x1000UL)
#define I2C_CTRL_PHASE_ADDR_MASK            (0x800UL)
#define I2C_CTRL_PHASE_DATA_MASK            (0x400UL)
#define I2C_CTRL_PHASE_STOP_MASK            (0x200UL)
#define I2C_CTRL_DIR_MASK                   (0x100UL)
#define I2C_CTRL_DATACNT_MASK               (0xFFUL)
#define I2C_CTRL_DATACNT_SET(x)             (((uint32_t)(x) << 0U) & I2C_CTRL_DATACNT_MASK)
#define I2C_SETUP_T_SUDAT_MASK              (0x1F000000UL)
#define I2C_SETUP_T_SUDAT_SET(x)            (((uint32_t)(x) << 24U) & I2C_SETUP_T_SUDAT_MASK)
#define I2C_SETUP_T_SP_MASK                 (0xE00000UL)
#define I2C_SETUP_T_SP_SHIFT                (21U)
#define I2C_SETUP_T_SP_SET(x)               (((uint32_t)(x) << 21U) & I2C_SETUP_T_SP_MASK)
#define I2C_SETUP_T_HDDAT_MASK              (0x1F0000UL)
#define I2C_SETUP_T_HDDAT_SET(x)            (((uint32_t)(x) << 16U) & I2C_SETUP_T_HDDAT_MASK)
#define I2C_SETUP_T_SCLRADIO_MASK           (0x2000UL)
#define I2C_SETUP_T_SCLRADIO_SET(x)         (((uint32_t)(x) << 13U) & I2C_SETUP_T_SCLRADIO_MASK)
#define I2C_SETUP_T_SCLHI_MASK              (0x1FF0UL)
#define I2C_SETUP_T_SCLHI_SET(x)            (((uint32_t)(x) << 4U) & I2C_SETUP_T_SCLHI_MASK)
#define I2C_SETUP_DMAEN_MASK                (0x8UL)
#define I2C_SETUP_MASTER_MASK               (0x4UL)
#define I2C_SETUP_ADDRESSING_MASK           (0x2UL)
#define I2C_SETUP_IICEN_MASK                (0x1UL)
#define I2C_STATUS_LINESDA_MASK             (0x4000UL)
#define I2C_STATUS_LINESCL_MASK             (0x2000UL)
#define I2C_STATUS_GENCALL_MASK             (0x1000UL)
#define I2C_STATUS_BUSBUSY_MASK             (0x800UL)
#define I2C_STATUS_ACK_MASK                 (0x400UL)
#define I2C_STATUS_CMPL_MASK                (0x200UL)
#define I2C_STATUS_BYTERECV_MASK            (0x100UL)
#define I2C_STATUS_BYTETRANS_MASK           (0x80UL)
#define I2C_STATUS_START_MASK               (0x40UL)
#define I2C_STATUS_STOP_MASK                (0x20UL)
#define I2C_STATUS_ARBLOSE_MASK             (0x10UL)
#define I2C_STATUS_ADDRHIT_MASK             (0x8UL)
#define I2C_STATUS_FIFOHALF_MASK            (0x4UL)
#define I2C_STATUS_FIFOFULL_MASK            (0x2UL)
#define I2C_STATUS_FIFOEMPTY_MASK           (0x1UL)
#define I2C_TPM_TPM_MASK                    (0x1FUL)
#define I2C_TPM_TPM_SET(x)                  (((uint32_t)(x) << 0U) & I2C_TPM_TPM_MASK)
#define I2C_ADDR_ADDR_MASK                  (0x3FFUL)
#define I2C_ADDR_ADDR_SET(x)                (((uint32_t)(x) << 0U) & I2C_ADDR_ADDR_MASK)

/* ADC16. */
#define ADC16_CONV_CFG1_CONVERT_CLOCK_NUMBER_MASK (0x1F0UL)
#define ADC16_CONV_CFG1_CONVERT_CLOCK_NUMBER_SHIFT (4U)
#define ADC16_CONV_CFG1_CONVERT_CLOCK_NUMBER_SET(x) (((uint32_t)(x) << 4U) & ADC16_CONV_CFG1_CONVERT_CLOCK_NUMBER_MASK)
#define ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK  (0xFUL)
#define ADC16_CONV_CFG1_CLOCK_DIVIDER_SET(x) (((uint32_t)(x) << 0U) & ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK)
#define ADC16_ADC_CFG0_SEL_SYNC_AHB_MASK    (0x80000000UL)
#define ADC16_ADC_CFG0_ADC_AHB_EN_MASK      (0x20000000UL)
#define ADC16_ADC_CFG0_PORT3_REALTIME_MASK  (0x1UL)
#define ADC16_BUF_CFG0_BUS_MODE_EN_MASK     (0x2UL)
#define ADC16_BUF_CFG0_WAIT_DIS_MASK        (0x1UL)
#define ADC16_SEQ_DMA_ADDR_TAR_ADDR_MASK    (0xFFFFFFFCUL)
#define ADC16_SEQ_DMA_CFG_STOP_POS_MASK     (0x0FFF0000UL)
#define ADC16_SEQ_DMA_CFG_STOP_POS_SHIFT    (16U)
#define ADC16_SEQ_DMA_CFG_STOP_POS_SET(x)   (((uint32_t)(x) << 16U) & ADC16_SEQ_DMA_CFG_STOP_POS_MASK)
#define ADC16_SEQ_DMA_CFG_DMA_RST_MASK      (0x2000UL)
#define ADC16_SEQ_DMA_CFG_STOP_EN_MASK      (0x1000UL)
#define ADC16_SEQ_DMA_CFG_BUF_LEN_MASK      (0xFFFUL)
#define ADC16_SEQ_DMA_CFG_BUF_LEN_SET(x)    (((uint32_t)(x) << 0U) & ADC16_SEQ_DMA_CFG_BUF_LEN_MASK)
#define ADC16_SEQ_HIGH_CFG_STOP_POS_HIGH_MASK (0xFFF000UL)
#define ADC16_SEQ_HIGH_CFG_STOP_POS_HIGH_SHIFT (12U)
#define ADC16_SEQ_HIGH_CFG_BUF_LEN_HIGH_MASK (0xFFFUL)
#define ADC16_SEQ_HIGH_CFG_BUF_LEN_HIGH_SET(x) (((uint32_t)(x) << 0U) & ADC16_SEQ_HIGH_CFG_BUF_LEN_HIGH_MASK)
#define ADC16_SEQ_CFG0_CYCLE_MASK           (0x80000000UL)
#define ADC16_SEQ_CFG0_SEQ_LEN_MASK         (0xF00UL)
#define ADC16_SEQ_CFG0_SEQ_LEN_SHIFT        (8U)
#define ADC16_SEQ_CFG0_RESTART_EN_MASK      (0x10UL)
#define ADC16_SEQ_CFG0_CONT_EN_MASK         (0x8UL)
#define ADC16_SEQ_CFG0_SW_TRIG_MASK         (0x4UL)
#define ADC16_SEQ_CFG0_SW_TRIG_EN_MASK      (0x2UL)
#define ADC16_SEQ_CFG0_HW_TRIG_EN_MASK      (0x1UL)
#define ADC16_SEQ_CFG0_SEQ_LEN_SET(x)       (((uint32_t)(x) << 8U) & ADC16_SEQ_CFG0_SEQ_LEN_MASK)
#define ADC16_SEQ_QUE_SEQ_INT_EN_MASK       (0x20UL)
#define ADC16_SEQ_QUE_CHAN_NUM_4_0_MASK     (0x1FUL)
#define ADC16_SEQ_QUE_CHAN_NUM_4_0_SET(x)   (((uint32_t)(x) << 0U) & ADC16_SEQ_QUE_CHAN_NUM_4_0_MASK)
#define ADC16_SEQ_QUE_SEQ_INT_EN_SET(x)     (((uint32_t)(x) << 5U) & ADC16_SEQ_QUE_SEQ_INT_EN_MASK)
#define ADC16_TRG_SW_STA_TRG_SW_STA_MASK    (0x10UL)
#define ADC16_TRG_SW_STA_TRG_SW_STA_SHIFT   (4U)
#define ADC16_TRG_SW_STA_TRG_SW_STA_SET(x)  (((uint32_t)(x) << 4U) & ADC16_TRG_SW_STA_TRG_SW_STA_MASK)
#define ADC16_TRG_SW_STA_INDEX_MASK         (0xFUL)
#define ADC16_TRG_SW_STA_INDEX_SET(x)       (((uint32_t)(x) << 0U) & ADC16_TRG_SW_STA_INDEX_MASK)
#define ADC16_BUS_RESULT_VALID_MASK         (0x10000UL)
#define ADC16_BUS_RESULT_RESULT_MASK        (0xFFFFUL)
#define ADC16_PRD_THSHD_CFG_THSHDH_MASK     (0xFFFF0000UL)
#define ADC16_PRD_THSHD_CFG_THSHDH_SET(x)   (((uint32_t)(x) << 16U) & ADC16_PRD_THSHD_CFG_THSHDH_MASK)
#define ADC16_PRD_THSHD_CFG_THSHDL_MASK     (0xFFFFUL)
#define ADC16_PRD_THSHD_CFG_THSHDL_SET(x)   (((uint32_t)(x) << 0U) & ADC16_PRD_THSHD_CFG_THSHDL_MASK)
#define ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SHIFT_MASK (0xE00UL)
#define ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SHIFT_SHIFT (9U)
#define ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SHIFT_SET(x) (((uint32_t)(x) << 9U) & ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SHIFT_MASK)
#define ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_MASK (0x1FFUL)
#define ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SET(x) (((uint32_t)(x) << 0U) & ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_MASK)
#define ADC16_ANA_CTRL0_ADC_CLK_ON_MASK     (0x1000UL)
#define ADC16_ANA_CTRL0_STARTCAL_MASK       (0x4UL)
#define ADC16_ANA_STATUS_CALON_MASK         (0x80UL)
#define ADC16_INT_STS_TRIG_CMPT_MASK        (0x80000000UL)
#define ADC16_INT_STS_TRIG_SW_CFLCT_MASK    (0x40000000UL)
#define ADC16_INT_STS_TRIG_HW_CFLCT_MASK    (0x20000000UL)
#define ADC16_INT_STS_READ_CFLCT_MASK       (0x10000000UL)
#define ADC16_INT_STS_SEQ_SW_CFLCT_MASK     (0x8000000UL)
#define ADC16_INT_STS_SEQ_HW_CFLCT_MASK     (0x4000000UL)
#define ADC16_INT_STS_SEQ_DMAABT_MASK       (0x2000000UL)
#define ADC16_INT_STS_SEQ_CMPT_MASK         (0x1000000UL)
#define ADC16_INT_STS_SEQ_CVC_MASK          (0x800000UL)
#define ADC16_INT_STS_DMA_FIFO_FULL_MASK    (0x400000UL)
#define ADC16_INT_STS_AHB_ERR_MASK          (0x200000UL)
#define ADC16_ADC16_CONFIG0_REG_EN_MASK     (0x1000000UL)
#define ADC16_ADC16_CONFIG0_BANDGAP_EN_MASK (0x800000UL)
#define ADC16_ADC16_CONFIG0_CAL_AVG_CFG_MASK (0x700000UL)
#define ADC16_ADC16_CONFIG0_CAL_AVG_CFG_SHIFT (20U)
#define ADC16_ADC16_CONFIG0_CAL_AVG_CFG_SET(x) (((uint32_t)(x) << 20U) & ADC16_ADC16_CONFIG0_CAL_AVG_CFG_MASK)
#define ADC16_ADC16_CONFIG0_CONV_PARAM_MASK (0x3FFFUL)
#define ADC16_ADC16_CONFIG0_CONV_PARAM_SET(x) (((uint32_t)(x) << 0U) & ADC16_ADC16_CONFIG0_CONV_PARAM_MASK)
#define ADC16_ADC16_CONFIG1_COV_END_CNT_MASK (0x1F00UL)
#define ADC16_ADC16_CONFIG1_COV_END_CNT_SHIFT (8U)
#define ADC16_ADC16_CONFIG1_COV_END_CNT_SET(x) (((uint32_t)(x) << 8U) & ADC16_ADC16_CONFIG1_COV_END_CNT_MASK)
#define ADC16_SOC_PARAMS_LEN                (34U)
#define ADC16_SOC_MAX_CONV_CLK_NUM          (21U)
#define ADC16_SOC_MAX_CH_NUM                (15U)
#define ADC16_SOC_MAX_SEQ_LEN               (16U)

#endif /* HPM_REGS_H */

/** @} */

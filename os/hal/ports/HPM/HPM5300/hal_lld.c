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
 * @file    HPM5300/hal_lld.c
 * @brief   HPM5300 HAL subsystem low level driver source.
 * @note    Clock, power and PLIC initialization sequences follow the HPM SDK
 *          HPM5300EVK board/clock initialization and the direct (non-vectored)
 *          PLIC mode used by the RISCV-PLIC port.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define HPM_PLL0_FREQ                       960000000UL
#define HPM_PLL0_CLK0_DIV                   0U
#define HPM_PLL0_CLK1_DIV                   3U
#define HPM_PLL0_CLK2_DIV                   7U
#define HPM_PLL_CLK0                        0U
#define HPM_PLL_CLK1                        1U
#define HPM_PLL_CLK2                        2U
#define HPM_PCFG_DCDC_MIN_MV                600U
#define HPM_PCFG_DCDC_MAX_MV                1375U
#define HPM_PCFG_DCDC_STEP_MV               25U
#define HPM_PCFG_DCDC_STABLE_TIMEOUT        500000UL
#define HPM_PCFG_DCDC_MIN_DUT_CCM           0x6AU
#define HPM_ST_MIE_MEIE_MASK                (0x800U)

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/* Minimum duty tables from hpm_pcfg_drv.c (indexed by (mv - 600) / 25). */
static const uint8_t hpm_pcfg_min_duty_pre[32] = {
  0x6A, 0x6A, 0x6A, 0x6C, 0x6C, 0x6C, 0x6C, 0x6C,
  0x6E, 0x6E, 0x6E, 0x6E, 0x70, 0x70, 0x70, 0x70,
  0x70, 0x72, 0x72, 0x72, 0x72, 0x74, 0x74, 0x74,
  0x74, 0x74, 0x76, 0x76, 0x76, 0x76, 0x78, 0x78
};

static const uint8_t hpm_pcfg_min_duty_after[32] = {
  0x6E, 0x6E, 0x70, 0x70, 0x70, 0x70, 0x72, 0x72,
  0x72, 0x72, 0x74, 0x74, 0x74, 0x74, 0x76, 0x76,
  0x76, 0x78, 0x78, 0x78, 0x78, 0x7A, 0x7A, 0x7A,
  0x7A, 0x7C, 0x7C, 0x7C, 0x7E, 0x7E, 0x7E, 0x7E
};

static const uint32_t hpm_clock_group0_resources[] = {
  HPM_CLOCK_RESOURCE_AHB0,
  HPM_CLOCK_RESOURCE_LMM0,
  HPM_CLOCK_RESOURCE_MCHTMR0,
  HPM_CLOCK_RESOURCE_ROM0,
  HPM_CLOCK_RESOURCE_PTPC,
  HPM_CLOCK_RESOURCE_MOT0,
  HPM_CLOCK_RESOURCE_GPIO,
  HPM_CLOCK_RESOURCE_HDMA,
  HPM_CLOCK_RESOURCE_XPI0
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static bool hpm_pcfg_dcdc_is_stable(void) {
  return (HPM_PCFG->DCDC_MODE & PCFG_DCDC_MODE_READY_MASK) != 0U;
}

static bool hpm_pcfg_dcdc_wait_stable(void) {
  uint32_t timeout = 0U;

  while (!hpm_pcfg_dcdc_is_stable()) {
    timeout++;
    if (timeout >= HPM_PCFG_DCDC_STABLE_TIMEOUT) {
      return false;
    }
  }
  return true;
}

static void hpm_pcfg_dcdc_switch_to_dcm(void) {
  uint32_t voltage, index;

  HPM_PCFG->DCDC_MODE |= 0x77000UL;
  HPM_PCFG->DCDC_ADVMODE = (HPM_PCFG->DCDC_ADVMODE & ~0x73F0067UL) |
                           0x4120067UL;
  HPM_PCFG->DCDC_PROT &= ~PCFG_DCDC_PROT_SHORT_CURRENT_MASK;
  HPM_PCFG->DCDC_PROT |= PCFG_DCDC_PROT_DISABLE_SHORT_MASK;
  HPM_PCFG->DCDC_MISC = 0x100000UL;

  voltage = PCFG_DCDC_MODE_VOLT_GET(HPM_PCFG->DCDC_MODE);
  if (voltage < HPM_PCFG_DCDC_MIN_MV) {
    voltage = HPM_PCFG_DCDC_MIN_MV;
  }
  index = (voltage - HPM_PCFG_DCDC_MIN_MV) / HPM_PCFG_DCDC_STEP_MV;
  if (index >= 32U) {
    index = 31U;
  }

  HPM_PCFG->DCDC_ADVPARAM =
    (HPM_PCFG->DCDC_ADVPARAM & ~PCFG_DCDC_ADVPARAM_MIN_DUT_MASK) |
    PCFG_DCDC_ADVPARAM_MIN_DUT_SET(hpm_pcfg_min_duty_pre[index]);
  (void)hpm_pcfg_dcdc_wait_stable();

  HPM_PCFG->DCDC_ADVPARAM =
    (HPM_PCFG->DCDC_ADVPARAM & ~PCFG_DCDC_ADVPARAM_MIN_DUT_MASK) |
    PCFG_DCDC_ADVPARAM_MIN_DUT_SET(hpm_pcfg_min_duty_after[index]);
  (void)hpm_pcfg_dcdc_wait_stable();
}

static void hpm_pcfg_dcdc_switch_to_ccm(void) {

  hpm_pcfg_dcdc_switch_to_dcm();
  HPM_PCFG->DCDC_MODE = (HPM_PCFG->DCDC_MODE & ~0x77000UL) | 0x11000UL;
  HPM_PCFG->DCDC_ADVPARAM =
    (HPM_PCFG->DCDC_ADVPARAM & ~PCFG_DCDC_ADVPARAM_MIN_DUT_MASK) |
    PCFG_DCDC_ADVPARAM_MIN_DUT_SET(HPM_PCFG_DCDC_MIN_DUT_CCM);
  (void)hpm_pcfg_dcdc_wait_stable();
}

static void hpm_pcfg_dcdc_write_voltage(uint16_t mv) {
  uint32_t mode = PCFG_DCDC_MODE_MODE_GET(HPM_PCFG->DCDC_MODE);

  HPM_PCFG->DCDC_MODE =
    (HPM_PCFG->DCDC_MODE &
     ~(PCFG_DCDC_MODE_VOLT_MASK | PCFG_DCDC_MODE_MODE_MASK)) |
    PCFG_DCDC_MODE_VOLT_SET(mv) |
    PCFG_DCDC_MODE_MODE_SET(mode);
}

static void hpm_pcfg_set_dcdc_voltage_ccm(uint16_t mv) {

  hpm_pcfg_dcdc_write_voltage(mv);
  if ((HPM_PCFG->DCDC_ADVMODE & PCFG_DCDC_ADVMODE_EN_DCM_MASK) != 0U) {
    hpm_pcfg_dcdc_switch_to_ccm();
  }
  else {
    HPM_PCFG->DCDC_ADVPARAM =
      (HPM_PCFG->DCDC_ADVPARAM & ~PCFG_DCDC_ADVPARAM_MIN_DUT_MASK) |
      PCFG_DCDC_ADVPARAM_MIN_DUT_SET(HPM_PCFG_DCDC_MIN_DUT_CCM);
    (void)hpm_pcfg_dcdc_wait_stable();
  }
}

static void hpm_pcfg_set_dcdc_voltage_dcm(uint16_t mv) {

  hpm_pcfg_dcdc_write_voltage(mv);
  hpm_pcfg_dcdc_switch_to_dcm();
}

static void hpm_pcfg_set_dcdc_voltage(uint16_t mv) {

  if ((mv < HPM_PCFG_DCDC_MIN_MV) || (mv > HPM_PCFG_DCDC_MAX_MV)) {
    return;
  }

  if ((HPM_PCFG->DCDC_ADVMODE & PCFG_DCDC_ADVMODE_EN_DCM_MASK) == 0U) {
    hpm_pcfg_set_dcdc_voltage_ccm(mv);
  }
  else {
    hpm_pcfg_set_dcdc_voltage_dcm(mv);
  }
}

static uint32_t hpm_clock_get_cpu0_freq(void) {
  uint32_t cfg = HPM_SYSCTL->CLOCK_CPU[0];
  uint32_t src = (cfg & SYSCTL_CLOCK_CPU_MUX_MASK) >> 8U;
  uint32_t div = (cfg & SYSCTL_CLOCK_CPU_DIV_MASK) + 1U;

  if (src == HPM_CLOCK_SOURCE_OSC0) {
    return HPM_OSC24M_FREQ / div;
  }
  return 0U;
}

static void hpm_clock_enable_group0_resource(uint32_t resource) {
  uint32_t index, bit;

  if ((resource < SYSCTL_RESOURCE_LINKABLE_START) ||
      (resource >= SYSCTL_RESOURCE_END)) {
    return;
  }

  index = (resource - SYSCTL_RESOURCE_LINKABLE_START) >> 5U;
  bit = (resource - SYSCTL_RESOURCE_LINKABLE_START) & 31U;
  HPM_SYSCTL->GROUP0[index].VALUE |= (1UL << bit);
  while ((HPM_SYSCTL->RESOURCE[resource] &
          SYSCTL_RESOURCE_LOC_BUSY_MASK) != 0U) {
  }
}

static bool hpm_pll_is_stable(uint32_t pll) {
  uint32_t status = HPM_PLLCTLV2->PLL[pll].MFI;

  return ((status & PLLCTLV2_PLL_MFI_ENABLE_MASK) == 0U) ||
         (((status & PLLCTLV2_PLL_MFI_BUSY_MASK) == 0U) &&
          ((status & PLLCTLV2_PLL_MFI_RESPONSE_MASK) != 0U));
}

static bool hpm_pll_clk_is_stable(uint32_t pll, uint32_t clk) {
  uint32_t status = HPM_PLLCTLV2->PLL[pll].DIV[clk];

  return ((status & PLLCTLV2_PLL_DIV_ENABLE_MASK) == 0U) ||
         (((status & PLLCTLV2_PLL_DIV_BUSY_MASK) == 0U) &&
          ((status & PLLCTLV2_PLL_DIV_RESPONSE_MASK) != 0U));
}

static void hpm_pll0_init(uint32_t freq) {
  uint32_t mfn = (freq % HPM_OSC24M_FREQ) * 10UL;
  uint32_t mfi = freq / HPM_OSC24M_FREQ;

  HPM_PLLCTLV2->PLL[0].MFN = mfn;
  HPM_PLLCTLV2->PLL[0].MFI = mfi;
  while (!hpm_pll_is_stable(0U)) {
  }
}

static void hpm_pll_set_postdiv(uint32_t pll, uint32_t clk, uint32_t div) {
  uint32_t value = HPM_PLLCTLV2->PLL[pll].DIV[clk];

  HPM_PLLCTLV2->PLL[pll].DIV[clk] =
    (value & ~PLLCTLV2_PLL_DIV_DIV_MASK) |
    PLLCTLV2_PLL_DIV_DIV_SET(div);
  while (!hpm_pll_clk_is_stable(pll, clk)) {
  }
}

static void hpm_clock_set_mchtmr(void) {
  uint32_t clk = HPM_SYSCTL->CLOCK[HPM_CLOCK_NODE_MCHTMR0];

  clk = (clk & ~(SYSCTL_CLOCK_MUX_MASK | SYSCTL_CLOCK_DIV_MASK)) |
        SYSCTL_CLOCK_MUX_SET(HPM_CLOCK_SOURCE_OSC0) |
        SYSCTL_CLOCK_DIV_SET(0U);
  HPM_SYSCTL->CLOCK[HPM_CLOCK_NODE_MCHTMR0] = clk;
  while ((HPM_SYSCTL->CLOCK[HPM_CLOCK_NODE_MCHTMR0] &
          SYSCTL_CLOCK_LOC_BUSY_MASK) != 0U) {
  }
}

static void hpm_clock_init(void) {
  unsigned i;

  if (hpm_clock_get_cpu0_freq() == HPM_OSC24M_FREQ) {
    HPM_PLLCTLV2->XTAL =
      (HPM_PLLCTLV2->XTAL & ~PLLCTLV2_XTAL_RAMP_TIME_MASK) |
      PLLCTLV2_XTAL_RAMP_TIME_SET(32UL * 1000UL * 9UL);
    HPM_SYSCTL->GLOBAL00 =
      (HPM_SYSCTL->GLOBAL00 & ~SYSCTL_GLOBAL00_MUX_MASK) |
      SYSCTL_GLOBAL00_MUX_SET(2U);
  }

  for (i = 0U; i < (sizeof(hpm_clock_group0_resources) /
                    sizeof(hpm_clock_group0_resources[0])); i++) {
    hpm_clock_enable_group0_resource(hpm_clock_group0_resources[i]);
  }

  HPM_SYSCTL->AFFILIATE[0].SET = SYSCTL_AFFILIATE_SET_LINK_SET(1U);

  hpm_pcfg_set_dcdc_voltage(1275U);

  HPM_SYSCTL->CLOCK_CPU[0] =
    SYSCTL_CLOCK_CPU_MUX_SET(HPM_CLOCK_SOURCE_PLL0_CLK0) |
    SYSCTL_CLOCK_CPU_DIV_SET(2U - 1U) |
    SYSCTL_CLOCK_CPU_SUB0_DIV_SET(3U - 1U);
  while ((HPM_SYSCTL->CLOCK_CPU[0] &
          SYSCTL_CLOCK_CPU_GLB_BUSY_MASK) != 0U) {
  }

  hpm_pll0_init(HPM_PLL0_FREQ);
  hpm_pll_set_postdiv(0U, HPM_PLL_CLK0, HPM_PLL0_CLK0_DIV);
  hpm_pll_set_postdiv(0U, HPM_PLL_CLK1, HPM_PLL0_CLK1_DIV);
  hpm_pll_set_postdiv(0U, HPM_PLL_CLK2, HPM_PLL0_CLK2_DIV);
  hpm_clock_set_mchtmr();
}

static void hpm_plic_init(void) {
  uint32_t i;

  HPM_PLIC->FEATURE = 0U;
  for (i = 0U; i < HPM_PLIC_NUM_IRQS; i++) {
    HPM_PLIC->PRIORITY[i] = 1U;
  }
  for (i = 0U; i < 6U; i++) {
    HPM_PLIC->TARGETINT[0].INTEN[i] = 0U;
  }
  HPM_PLIC->TARGETCONFIG[0].THRESHOLD = 0U;

  __asm__ volatile ("csrs mie, %0" : : "r" (HPM_ST_MIE_MEIE_MASK) : "memory");
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level HAL driver initialization.
 *
 * @notapi
 */
void hal_lld_init(void) {

  hpm_clock_init();
  hpm_plic_init();
}

/**
 * @brief   Enables a peripheral clock resource in group 0.
 *
 * @param[in] resource  SYSCTL resource number
 *
 * @notapi
 */
void hal_lld_clock_enable_resource(uint32_t resource) {

  hpm_clock_enable_group0_resource(resource);
}

/**
 * @brief   Configures a common clock node source and divider.
 *
 * @param[in] node      clock node number (index into SYSCTL->CLOCK)
 * @param[in] source    clock source selector
 * @param[in] div       integer divider (1..256)
 *
 * @notapi
 */
void hal_lld_clock_set_node(uint32_t node, uint32_t source, uint32_t div) {
  uint32_t clk;

  if ((div < 1U) || (div > 256U) || (node >= 36U)) {
    return;
  }
  clk = HPM_SYSCTL->CLOCK[node];
  clk = (clk & ~(SYSCTL_CLOCK_MUX_MASK | SYSCTL_CLOCK_DIV_MASK)) |
        SYSCTL_CLOCK_MUX_SET(source) |
        SYSCTL_CLOCK_DIV_SET(div - 1U);
  HPM_SYSCTL->CLOCK[node] = clk;
  while ((HPM_SYSCTL->CLOCK[node] & SYSCTL_CLOCK_LOC_BUSY_MASK) != 0U) {
  }
}

/**
 * @brief   Selects the clock source of an ADC instance.
 *
 * @param[in] instance  ADC instance (0 or 1)
 * @param[in] source    ADC clock source selector
 *
 * @notapi
 */
void hal_lld_clock_set_adc_source(uint32_t instance, uint32_t source) {

  if (instance < 2U) {
    HPM_SYSCTL->ADCCLK[instance] =
      (HPM_SYSCTL->ADCCLK[instance] & ~SYSCTL_ADCCLK_MUX_MASK) |
      SYSCTL_ADCCLK_MUX_SET(source);
  }
}

/** @} */

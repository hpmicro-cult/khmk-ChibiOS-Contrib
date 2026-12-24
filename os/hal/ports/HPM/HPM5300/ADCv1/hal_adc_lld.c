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
 * @file    ADCv1/hal_adc_lld.c
 * @brief   HPM5300 ADC Driver subsystem low level driver code.
 * @note    Sequence mode is used with software trigger; the 34-word
 *          calibration sequence mirrors adc16_do_calibration() and adc16_init()
 *          from the HPM SDK (drivers/src/hpm_adc16_drv.c).
 *
 * @addtogroup ADC
 * @{
 */

#include "hal.h"

#if (HAL_USE_ADC == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define HPM_ADC_RESOLUTION                  (16U)
#define HPM_ADC_CLOCK_DIVIDER               (5U)
#define HPM_ADC_MAX_CONV_CLK_NUM            (21U)
#define HPM_ADC_COV_END_CNT                 \
  (HPM_ADC_MAX_CONV_CLK_NUM - HPM_ADC_RESOLUTION + 1U)
#define HPM_ADC_ANA_CLOCK_DIV               (2U)
#define HPM_ADC_CAL_AVG_CFG                 (5U)
#define HPM_ADC_CAL_PARAM_NUM               (34U)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if HPM_ADC_USE_ADC0
ADCDriver ADCD1;
#endif
#if HPM_ADC_USE_ADC1
ADCDriver ADCD2;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void hpm_adc16_do_calibration(ADC16_Type *adc) {
  uint32_t saved_div = adc->CONV_CFG1 & ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK;
  uint32_t params[HPM_ADC_CAL_PARAM_NUM];
  uint32_t i, loop;
  uint32_t param01, param02, param64;

  /* Configure clock divider to 1 and enable analog clock. */
  adc->CONV_CFG1 = (adc->CONV_CFG1 & ~ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK) |
                   ADC16_CONV_CFG1_CLOCK_DIVIDER_SET(1U);
  adc->ANA_CTRL0 |= ADC16_ANA_CTRL0_ADC_CLK_ON_MASK;

  for (i = 0U; i < HPM_ADC_CAL_PARAM_NUM; i++) {
    adc->ADC16_PARAMS[i] = 0U;
    params[i] = 0U;
  }
  adc->ADC16_CONFIG0 |= ADC16_ADC16_CONFIG0_REG_EN_MASK |
                        ADC16_ADC16_CONFIG0_BANDGAP_EN_MASK |
                        ADC16_ADC16_CONFIG0_CAL_AVG_CFG_SET(HPM_ADC_CAL_AVG_CFG);
  adc->ADC_CFG0 |= ADC16_ADC_CFG0_ADC_AHB_EN_MASK | (1UL << 2U);
  adc->ANA_CTRL0 &= ~ADC16_ANA_CTRL0_ADC_CLK_ON_MASK;
  adc->CONV_CFG1 = (adc->CONV_CFG1 & ~ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK) |
                   saved_div;

  for (loop = 0U; loop < 4U; loop++) {
    for (i = 0U; i < HPM_ADC_CAL_PARAM_NUM; i++) {
      adc->ANA_CTRL0 |= ADC16_ANA_CTRL0_STARTCAL_MASK;
      adc->ANA_CTRL0 &= ~ADC16_ANA_CTRL0_STARTCAL_MASK;
      while ((adc->ANA_STATUS & ADC16_ANA_STATUS_CALON_MASK) != 0U) {
      }
      params[i] += adc->ADC16_PARAMS[i];
    }
  }

  params[33] -= 0x800U;
  param01 = params[32] - params[33];
  params[32] = params[0] - params[33];
  params[0] = 0U;
  for (i = 1U; i < 32U; i++) {
    params[i] = params[32] + params[i] - params[33] + params[i - 1U];
  }
  param02 = (param01 + params[31] + params[32]) >> 6U;
  param64 = (uint32_t)(((uint64_t)0x10000U * param02) /
                       (0x20000U - (param02 / 2U)));

  adc->CONV_CFG1 = (adc->CONV_CFG1 & ~ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK) |
                   ADC16_CONV_CFG1_CLOCK_DIVIDER_SET(1U);
  adc->ANA_CTRL0 |= ADC16_ANA_CTRL0_ADC_CLK_ON_MASK;
  for (i = 0U; i < HPM_ADC_CAL_PARAM_NUM; i++) {
    params[i] >>= 6U;
    adc->ADC16_PARAMS[i] = (uint16_t)(params[i] & 0xFFFFU);
  }
  adc->ADC16_CONFIG0 = ADC16_ADC16_CONFIG0_REG_EN_MASK |
                       ADC16_ADC16_CONFIG0_BANDGAP_EN_MASK |
                       ADC16_ADC16_CONFIG0_CAL_AVG_CFG_SET(HPM_ADC_CAL_AVG_CFG) |
                       ADC16_ADC16_CONFIG0_CONV_PARAM_SET(param64);
  adc->CONV_CFG1 = (adc->CONV_CFG1 & ~ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK) |
                   saved_div;
  adc->ANA_CTRL0 &= ~ADC16_ANA_CTRL0_ADC_CLK_ON_MASK;
}

static void hpm_adc16_init(ADC16_Type *adc) {
  uint32_t saved_div;

  adc->CONV_CFG1 =
    ADC16_CONV_CFG1_CONVERT_CLOCK_NUMBER_SET(HPM_ADC_RESOLUTION) |
    ADC16_CONV_CFG1_CLOCK_DIVIDER_SET(HPM_ADC_CLOCK_DIVIDER - 1U);
  adc->ADC_CFG0 = ADC16_ADC_CFG0_SEL_SYNC_AHB_MASK |
                  ADC16_ADC_CFG0_ADC_AHB_EN_MASK |
                  ADC16_ADC_CFG0_PORT3_REALTIME_MASK;
  adc->BUF_CFG0 = ADC16_BUF_CFG0_WAIT_DIS_MASK;

  saved_div = adc->CONV_CFG1 & ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK;
  adc->CONV_CFG1 = (adc->CONV_CFG1 & ~ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK) |
                   ADC16_CONV_CFG1_CLOCK_DIVIDER_SET(1U);
  adc->ANA_CTRL0 |= ADC16_ANA_CTRL0_ADC_CLK_ON_MASK;
  adc->ADC16_CONFIG1 =
    (adc->ADC16_CONFIG1 & ~ADC16_ADC16_CONFIG1_COV_END_CNT_MASK) |
    ADC16_ADC16_CONFIG1_COV_END_CNT_SET(HPM_ADC_COV_END_CNT);
  adc->CONV_CFG1 = (adc->CONV_CFG1 & ~ADC16_CONV_CFG1_CLOCK_DIVIDER_MASK) |
                   saved_div;

  hpm_adc16_do_calibration(adc);
}

static void hpm_adc16_init_channel(ADC16_Type *adc, uint32_t ch) {

  if (ch > ADC16_SOC_MAX_CH_NUM) {
    return;
  }
  adc->PRD_CFG[ch].PRD_THSHD_CFG =
    ADC16_PRD_THSHD_CFG_THSHDH_SET(0xFFFFU) |
    ADC16_PRD_THSHD_CFG_THSHDL_SET(0xFFFFU);
  adc->SAMPLE_CFG[ch] =
    ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SHIFT_SET(0U) |
    ADC16_SAMPLE_CFG_SAMPLE_CLOCK_NUMBER_SET(20U);
}

static void hpm_adc_driver_init(ADCDriver *adcp, ADC16_Type *adc,
                                uint32_t resource, uint32_t node,
                                uint32_t ana_node, uint32_t adc_instance,
                                uint32_t irq) {
  adcObjectInit(adcp);
  adcp->adc = adc;
  adcp->irq = irq;
  adcp->resource = resource;
  adcp->node = node;
  adcp->ana_node = ana_node;
  adcp->adc_instance = adc_instance;
  adcp->sample_index = 0U;
  adcp->seq_len = 0U;
}

static void hpm_adc_trigger(ADCDriver *adcp) {
  ADC16_Type *adc = adcp->adc;

  adc->INT_STS = ADC16_INT_STS_SEQ_CMPT_MASK |
                 ADC16_INT_STS_TRIG_CMPT_MASK;
  adc->SEQ_CFG0 = ADC16_SEQ_CFG0_SEQ_LEN_SET(adcp->seq_len - 1U) |
                  ADC16_SEQ_CFG0_SW_TRIG_EN_MASK;
  adc->TRG_SW_STA = ADC16_TRG_SW_STA_TRG_SW_STA_SET(1U) |
                    ADC16_TRG_SW_STA_INDEX_SET(0U);
}

static void hpm_adc_isr_serve(ADCDriver *adcp) {
  ADC16_Type *adc = adcp->adc;
  uint32_t i, ch;
  uint32_t total;

  if ((adc->INT_STS & ADC16_INT_STS_SEQ_CMPT_MASK) == 0U) {
    return;
  }
  adc->INT_STS = ADC16_INT_STS_SEQ_CMPT_MASK;

  total = (uint32_t)adcp->grpp->num_channels * (uint32_t)adcp->depth;
  for (i = 0U; i < adcp->seq_len; i++) {
    ch = adcp->seq_channels[i];
    if (adcp->sample_index < adcp->depth * adcp->grpp->num_channels) {
      adcp->samples[adcp->sample_index] =
        (adcsample_t)(adc->BUS_RESULT[ch] & ADC16_BUS_RESULT_RESULT_MASK);
      adcp->sample_index++;
    }
  }

  if (adcp->sample_index >= total) {
    adcp->sample_index = 0U;
    _adc_isr_full_code(adcp);
    if ((adcp->grpp->circular) && (adcp->state == ADC_ACTIVE)) {
      hpm_adc_trigger(adcp);
    }
  }
  else {
    hpm_adc_trigger(adcp);
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if HPM_ADC_USE_ADC0
PORT_IRQ_HANDLER(default_isr_58) {
  if (ADCD1.state == ADC_ACTIVE) {
    osalSysLockFromISR();
    hpm_adc_isr_serve(&ADCD1);
    osalSysUnlockFromISR();
  }
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_ADC_USE_ADC1
PORT_IRQ_HANDLER(default_isr_59) {
  if (ADCD2.state == ADC_ACTIVE) {
    osalSysLockFromISR();
    hpm_adc_isr_serve(&ADCD2);
    osalSysUnlockFromISR();
  }
  PORT_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ADC driver initialization.
 *
 * @notapi
 */
void adc_lld_init(void) {

#if HPM_ADC_USE_ADC0
  hpm_adc_driver_init(&ADCD1, HPM_ADC0, HPM_CLOCK_RESOURCE_ADC0,
                      HPM_CLOCK_NODE_ANA0, HPM_CLOCK_NODE_ANA0, 0U,
                      HPM_IRQ_ADC0);
#endif
#if HPM_ADC_USE_ADC1
  hpm_adc_driver_init(&ADCD2, HPM_ADC1, HPM_CLOCK_RESOURCE_ADC1,
                      HPM_CLOCK_NODE_ANA0, HPM_CLOCK_NODE_ANA1, 1U,
                      HPM_IRQ_ADC1);
#endif
}

/**
 * @brief   Configures and activates the ADC peripheral.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_start(ADCDriver *adcp) {

  if (adcp->state == ADC_STOP) {
    hal_lld_clock_enable_resource(adcp->resource);
    /* ADC analog clock from PLL0 clk2 (400 MHz) / 2 = 200 MHz. */
    hal_lld_clock_set_node(adcp->ana_node, HPM_CLOCK_SOURCE_PLL0_CLK2,
                           HPM_ADC_ANA_CLOCK_DIV);
    hal_lld_clock_set_adc_source(adcp->adc_instance,
                                 HPM_CLOCK_ADC_SOURCE_ANA);
    hal_lld_plic_enable_irq_with_priority(adcp->irq, 1U);
    hpm_adc16_init(adcp->adc);
  }
}

/**
 * @brief   Deactivates the ADC peripheral.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_stop(ADCDriver *adcp) {

  if (adcp->state == ADC_READY) {
    adcp->adc->INT_EN = 0U;
    adcp->adc->SEQ_CFG0 = 0U;
    adcp->adc->ANA_CTRL0 &= ~ADC16_ANA_CTRL0_ADC_CLK_ON_MASK;
    hal_lld_plic_disable_irq(adcp->irq);
  }
}

/**
 * @brief   Starts an ADC conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_start_conversion(ADCDriver *adcp) {
  uint32_t i, n;

  n = adcp->grpp->num_channels;
  if (n > ADC16_SOC_MAX_SEQ_LEN) {
    n = ADC16_SOC_MAX_SEQ_LEN;
  }
  adcp->seq_len = n;
  adcp->sample_index = 0U;

  adcp->adc->SEQ_CFG0 = 0U;
  adcp->adc->INT_EN = 0U;
  for (i = 0U; i < n; i++) {
    uint32_t ch = adcp->grpp->channels[i];

    adcp->seq_channels[i] = ch;
    hpm_adc16_init_channel(adcp->adc, ch);
    adcp->seq_entries[i] =
      ADC16_SEQ_QUE_CHAN_NUM_4_0_SET(ch) |
      ((i == (n - 1U)) ? ADC16_SEQ_QUE_SEQ_INT_EN_MASK : 0U);
    adcp->adc->SEQ_QUE[i] = adcp->seq_entries[i];
  }
  adcp->adc->INT_STS = ADC16_INT_STS_SEQ_CMPT_MASK |
                       ADC16_INT_STS_TRIG_CMPT_MASK;
  adcp->adc->INT_EN = ADC16_INT_STS_SEQ_CMPT_MASK;
  hpm_adc_trigger(adcp);
}

/**
 * @brief   Stops an ongoing conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_stop_conversion(ADCDriver *adcp) {

  adcp->adc->INT_EN = 0U;
  adcp->adc->SEQ_CFG0 = 0U;
  adcp->adc->INT_STS = ADC16_INT_STS_SEQ_CMPT_MASK |
                       ADC16_INT_STS_TRIG_CMPT_MASK;
}

#endif /* HAL_USE_ADC */

/** @} */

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
 * @file    ADCv1/hal_adc_lld.h
 * @brief   HPM5300 ADC Driver subsystem low level driver header.
 * @note    ADC16 register layout and calibration/init sequences follow the HPM
 *          SDK (soc/HPM5300/ip/hpm_adc16_regs.h, drivers/src/hpm_adc16_drv.c).
 *
 * @addtogroup ADC
 * @{
 */

#ifndef HAL_ADC_LLD_H
#define HAL_ADC_LLD_H

#if (HAL_USE_ADC == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile-time configuration.                                    */
/*===========================================================================*/

#if !defined(HPM_ADC_USE_ADC0)
#define HPM_ADC_USE_ADC0                    FALSE
#endif
#if !defined(HPM_ADC_USE_ADC1)
#define HPM_ADC_USE_ADC1                    FALSE
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of an ADC sample.
 */
typedef uint16_t adcsample_t;

/**
 * @brief   Type of an ADC channels number.
 */
typedef uint8_t adc_channels_num_t;

/**
 * @brief   Type of an ADC error code.
 */
typedef uint32_t adcerror_t;

/**
 * @brief   ADC config fields.
 */
typedef struct {
  uint32_t                  sample_clock;
} adc_lld_config_fields_t;

typedef struct {
  uint32_t                  sample_time;
} adc_lld_configuration_group_fields_t;

typedef struct {
  ADC16_Type                *adc;
  uint32_t                  irq;
  uint32_t                  resource;
  uint32_t                  node;
  uint32_t                  ana_node;
  uint32_t                  adc_instance;
  uint32_t                  sample_index;
  uint32_t                  seq_len;
  uint32_t                  seq_channels[ADC16_SOC_MAX_SEQ_LEN];
  uint32_t                  seq_entries[ADC16_SOC_MAX_SEQ_LEN];
} adc_lld_driver_fields_t;

#define adc_lld_config_fields                                               \
  uint32_t                  sample_clock;
#define adc_lld_configuration_group_fields                                  \
  uint32_t                  sample_time;                                         \
  uint8_t                   channels[ADC16_SOC_MAX_SEQ_LEN];
#define adc_lld_driver_fields                                               \
  ADC16_Type                *adc;                                               \
  uint32_t                  irq;                                                \
  uint32_t                  resource;                                           \
  uint32_t                  node;                                               \
  uint32_t                  ana_node;                                           \
  uint32_t                  adc_instance;                                       \
  uint32_t                  sample_index;                                       \
  uint32_t                  seq_len;                                            \
  uint32_t                  seq_channels[ADC16_SOC_MAX_SEQ_LEN];                \
  uint32_t                  seq_entries[ADC16_SOC_MAX_SEQ_LEN];

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if HPM_ADC_USE_ADC0 && !defined(__DOXYGEN__)
extern ADCDriver ADCD1;
#endif
#if HPM_ADC_USE_ADC1 && !defined(__DOXYGEN__)
extern ADCDriver ADCD2;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void adc_lld_init(void);
  void adc_lld_start(ADCDriver *adcp);
  void adc_lld_stop(ADCDriver *adcp);
  void adc_lld_start_conversion(ADCDriver *adcp);
  void adc_lld_stop_conversion(ADCDriver *adcp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_ADC */

#endif /* HAL_ADC_LLD_H */

/** @} */

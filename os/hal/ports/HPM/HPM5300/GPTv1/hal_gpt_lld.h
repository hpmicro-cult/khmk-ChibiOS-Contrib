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
 * @file    GPTv1/hal_gpt_lld.h
 * @brief   HPM5300 GPT Driver subsystem low level driver header.
 * @note    GPTMR register layout and control fields follow the HPM SDK
 *          (soc/HPM5300/ip/hpm_gptmr_regs.h).
 *
 * @addtogroup GPT
 * @{
 */

#ifndef HAL_GPT_LLD_H
#define HAL_GPT_LLD_H

#if (HAL_USE_GPT == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile-time configuration.                                    */
/*===========================================================================*/

#if !defined(HPM_GPT_USE_GPT0)
#define HPM_GPT_USE_GPT0                    FALSE
#endif
#if !defined(HPM_GPT_USE_GPT1)
#define HPM_GPT_USE_GPT1                    FALSE
#endif
#if !defined(HPM_GPT_USE_GPT2)
#define HPM_GPT_USE_GPT2                    FALSE
#endif
#if !defined(HPM_GPT_USE_GPT3)
#define HPM_GPT_USE_GPT3                    FALSE
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a GPT frequency.
 */
typedef uint32_t gptfreq_t;

/**
 * @brief   Type of a GPT counter value.
 */
typedef uint32_t gptcnt_t;

/**
 * @brief   GPT configuration structure.
 */
typedef struct GPTConfig {
  uint32_t              frequency;
  gptcallback_t         callback;
} GPTConfig;

/**
 * @brief   GPT driver structure.
 */
typedef struct GPTDriver {
  gptstate_t            state;
  const GPTConfig       *config;
  GPTMR_Type            *gpt;
  uint32_t              channel;
  uint32_t              irq;
  uint32_t              resource;
  uint32_t              node;
  uint32_t              scale;
  gptcnt_t              interval;
} GPTDriver;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if HPM_GPT_USE_GPT0 && !defined(__DOXYGEN__)
extern GPTDriver GPTD1;
#endif
#if HPM_GPT_USE_GPT1 && !defined(__DOXYGEN__)
extern GPTDriver GPTD2;
#endif
#if HPM_GPT_USE_GPT2 && !defined(__DOXYGEN__)
extern GPTDriver GPTD3;
#endif
#if HPM_GPT_USE_GPT3 && !defined(__DOXYGEN__)
extern GPTDriver GPTD4;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void gpt_lld_init(void);
  void gpt_lld_start(GPTDriver *gptp);
  void gpt_lld_stop(GPTDriver *gptp);
  void gpt_lld_start_timer(GPTDriver *gptp, gptcnt_t interval);
  void gpt_lld_stop_timer(GPTDriver *gptp);
  void gpt_lld_polled_delay(GPTDriver *gptp, gptcnt_t interval);
  void gpt_lld_change_interval(GPTDriver *gptp, gptcnt_t interval);
  gptcnt_t gpt_lld_get_interval(GPTDriver *gptp);
  gptcnt_t gpt_lld_get_counter(GPTDriver *gptp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_GPT */

#endif /* HAL_GPT_LLD_H */

/** @} */

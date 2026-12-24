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
 * @file    GPTv1/hal_gpt_lld.c
 * @brief   HPM5300 GPT Driver subsystem low level driver code.
 * @note    Each GPTMR instance provides four 32-bit compare channels; this
 *          driver maps GPTD1..GPTD4 to channel 0 of GPTMR0..GPTMR3.
 *
 * @addtogroup GPT
 * @{
 */

#include "hal.h"

#if (HAL_USE_GPT == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define HPM_GPT_CHANNEL_CMP0_IRQ_MASK       (0x4UL)
#define HPM_GPT_CR_INIT_MASK                                                \
  (GPTMR_CR_DBGPAUSE_MASK | GPTMR_CR_CMPEN_MASK | GPTMR_CR_CMPINIT_MASK)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if HPM_GPT_USE_GPT0
GPTDriver GPTD1;
#endif
#if HPM_GPT_USE_GPT1
GPTDriver GPTD2;
#endif
#if HPM_GPT_USE_GPT2
GPTDriver GPTD3;
#endif
#if HPM_GPT_USE_GPT3
GPTDriver GPTD4;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void hpm_gpt_irq_handler(GPTDriver *gptp) {
  uint32_t mask = HPM_GPT_CHANNEL_CMP0_IRQ_MASK;

  if ((gptp->gpt->SR & mask) != 0U) {
    gptp->gpt->SR = mask;
    osalSysLockFromISR();
    _gpt_isr_invoke_cb(gptp);
    osalSysUnlockFromISR();
  }
}

static void hpm_gpt_driver_init(GPTDriver *gptp, GPTMR_Type *gpt,
                                uint32_t resource, uint32_t node,
                                uint32_t irq) {
  gptObjectInit(gptp);
  gptp->gpt = gpt;
  gptp->channel = 0U;
  gptp->irq = irq;
  gptp->resource = resource;
  gptp->node = node;
  gptp->scale = 1U;
  gptp->interval = 0U;
}

static uint32_t hpm_gpt_hw_interval(GPTDriver *gptp, gptcnt_t interval) {
  uint32_t ticks = interval * gptp->scale;

  if (ticks < 2U) {
    ticks = 2U;
  }
  return ticks;
}

static void hpm_gpt_program(GPTDriver *gptp, uint32_t ticks) {
  GPTMR_Type *gpt = gptp->gpt;
  uint32_t ch = gptp->channel;

  gpt->CHANNEL[ch].RLD = ticks - 1U;
  gpt->CHANNEL[ch].CMP[0] = ticks - 1U;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if HPM_GPT_USE_GPT0
PORT_IRQ_HANDLER(default_isr_5) {
  hpm_gpt_irq_handler(&GPTD1);
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_GPT_USE_GPT1
PORT_IRQ_HANDLER(default_isr_6) {
  hpm_gpt_irq_handler(&GPTD2);
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_GPT_USE_GPT2
PORT_IRQ_HANDLER(default_isr_7) {
  hpm_gpt_irq_handler(&GPTD3);
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_GPT_USE_GPT3
PORT_IRQ_HANDLER(default_isr_8) {
  hpm_gpt_irq_handler(&GPTD4);
  PORT_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level GPT driver initialization.
 *
 * @notapi
 */
void gpt_lld_init(void) {

#if HPM_GPT_USE_GPT0
  hpm_gpt_driver_init(&GPTD1, HPM_GPTMR0, HPM_CLOCK_RESOURCE_GPTMR0,
                      HPM_CLOCK_NODE_GPTMR0, HPM_IRQ_GPTMR0);
#endif
#if HPM_GPT_USE_GPT1
  hpm_gpt_driver_init(&GPTD2, HPM_GPTMR1, HPM_CLOCK_RESOURCE_GPTMR1,
                      HPM_CLOCK_NODE_GPTMR1, HPM_IRQ_GPTMR1);
#endif
#if HPM_GPT_USE_GPT2
  hpm_gpt_driver_init(&GPTD3, HPM_GPTMR2, HPM_CLOCK_RESOURCE_GPTMR2,
                      HPM_CLOCK_NODE_GPTMR2, HPM_IRQ_GPTMR2);
#endif
#if HPM_GPT_USE_GPT3
  hpm_gpt_driver_init(&GPTD4, HPM_GPTMR3, HPM_CLOCK_RESOURCE_GPTMR3,
                      HPM_CLOCK_NODE_GPTMR3, HPM_IRQ_GPTMR3);
#endif
}

/**
 * @brief   Configures and activates the GPT peripheral.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 *
 * @notapi
 */
void gpt_lld_start(GPTDriver *gptp) {
  uint32_t ch = gptp->channel;
  uint32_t hw_ck;

  if (gptp->state == GPT_STOP) {
    hal_lld_clock_enable_resource(gptp->resource);
    hal_lld_clock_set_node(gptp->node, HPM_CLOCK_SOURCE_OSC0, 1U);
  }

  hw_ck = HPM_OSC24M_FREQ;
  if ((gptp->config->frequency != 0U) &&
      (hw_ck >= gptp->config->frequency)) {
    gptp->scale = hw_ck / gptp->config->frequency;
    if (gptp->scale == 0U) {
      gptp->scale = 1U;
    }
  }
  else {
    gptp->scale = 1U;
  }

  gptp->gpt->IRQEN &= ~(HPM_GPT_CHANNEL_CMP0_IRQ_MASK << (ch * 4U));
  gptp->gpt->SR = (HPM_GPT_CHANNEL_CMP0_IRQ_MASK << (ch * 4U));
  gptp->gpt->CHANNEL[ch].CR = HPM_GPT_CR_INIT_MASK;
  gptp->gpt->CHANNEL[ch].CNT = 0U;
  hpm_gpt_program(gptp, hpm_gpt_hw_interval(gptp, gptp->interval));

  hal_lld_plic_enable_irq_with_priority(gptp->irq, 1U);
}

/**
 * @brief   Deactivates the GPT peripheral.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 *
 * @notapi
 */
void gpt_lld_stop(GPTDriver *gptp) {
  uint32_t ch = gptp->channel;

  if (gptp->state == GPT_READY) {
    gptp->gpt->CHANNEL[ch].CR &= ~GPTMR_CR_CEN_MASK;
    gptp->gpt->IRQEN &= ~(HPM_GPT_CHANNEL_CMP0_IRQ_MASK << (ch * 4U));
    gptp->gpt->SR = (HPM_GPT_CHANNEL_CMP0_IRQ_MASK << (ch * 4U));
    hal_lld_plic_disable_irq(gptp->irq);
  }
}

/**
 * @brief   Starts the timer in continuous mode.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 * @param[in] interval  period in ticks
 *
 * @notapi
 */
void gpt_lld_start_timer(GPTDriver *gptp, gptcnt_t interval) {
  GPTMR_Type *gpt = gptp->gpt;
  uint32_t ch = gptp->channel;
  uint32_t mask = HPM_GPT_CHANNEL_CMP0_IRQ_MASK << (ch * 4U);
  uint32_t ticks = hpm_gpt_hw_interval(gptp, interval);

  gptp->interval = interval;
  hpm_gpt_program(gptp, ticks);

  gpt->CHANNEL[ch].CR |= GPTMR_CR_CNTRST_MASK;
  gpt->CHANNEL[ch].CR &= ~GPTMR_CR_CNTRST_MASK;
  gpt->CHANNEL[ch].CNT = 0U;
  gpt->SR = mask;
  gpt->IRQEN |= mask;
  gpt->CHANNEL[ch].CR |= GPTMR_CR_CEN_MASK;
}

/**
 * @brief   Stops the timer.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 *
 * @notapi
 */
void gpt_lld_stop_timer(GPTDriver *gptp) {
  GPTMR_Type *gpt = gptp->gpt;
  uint32_t ch = gptp->channel;
  uint32_t mask = HPM_GPT_CHANNEL_CMP0_IRQ_MASK << (ch * 4U);

  gpt->CHANNEL[ch].CR &= ~GPTMR_CR_CEN_MASK;
  gpt->IRQEN &= ~mask;
  gpt->SR = mask;
}

/**
 * @brief   Waits for a delay period using the timer counter.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 * @param[in] interval  delay in ticks
 *
 * @notapi
 */
void gpt_lld_polled_delay(GPTDriver *gptp, gptcnt_t interval) {
  uint32_t ticks;
  uint32_t start;

  if (interval == 0U) {
    return;
  }
  ticks = interval * gptp->scale;
  if (ticks == 0U) {
    ticks = 1U;
  }
  gptp->gpt->CHANNEL[gptp->channel].CNT = 0U;
  start = gptp->gpt->CHANNEL[gptp->channel].CNT;
  while ((gptp->gpt->CHANNEL[gptp->channel].CNT - start) < ticks) {
  }
}

/**
 * @brief   Changes the interval of a GPT.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 * @param[in] interval  new interval in ticks
 *
 * @notapi
 */
void gpt_lld_change_interval(GPTDriver *gptp, gptcnt_t interval) {

  gptp->interval = interval;
  if (interval != 0U) {
    hpm_gpt_program(gptp, hpm_gpt_hw_interval(gptp, interval));
  }
}

/**
 * @brief   Returns the interval of a GPT.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 * @return              The interval in ticks.
 *
 * @notapi
 */
gptcnt_t gpt_lld_get_interval(GPTDriver *gptp) {

  return gptp->interval;
}

/**
 * @brief   Returns the counter value of a GPT.
 *
 * @param[in] gptp      pointer to the @p GPTDriver object
 * @return              The counter value.
 *
 * @notapi
 */
gptcnt_t gpt_lld_get_counter(GPTDriver *gptp) {
  uint32_t scale = (gptp->scale == 0U) ? 1U : gptp->scale;

  return (gptcnt_t)(gptp->gpt->CHANNEL[gptp->channel].CNT / scale);
}

#endif /* HAL_USE_GPT */

/** @} */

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
 * @file    GPIOv1/hal_pal_lld.c
 * @brief   HPM5300 PAL low level driver code.
 * @note    Pin interrupt registers follow gpio_config_pin_interrupt() in the
 *          HPM SDK (hpm_gpio_drv.c).
 *
 * @addtogroup PAL
 * @{
 */

#include "hal.h"

#if HAL_USE_PAL || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)
/**
 * @brief   Event records for the 15 GPIO groups.
 */
palevent_t _pal_events[PAL_HPM_GPIO_NUM_LINES];
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)

static void hpm_pal_gpio_isr(uint32_t group) {
  uint32_t flags = HPM_GPIO0->IF[group].VALUE;

  HPM_GPIO0->IF[group].VALUE = flags;
  while (flags != 0U) {
    uint32_t pin = __builtin_ctz(flags);
    flags &= flags - 1U;
    _pal_isr_code((group << 5U) | pin);
  }
}

#endif

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)

/**
 * @brief   GPIO0 group A interrupt handler.
 *
 * @isr
 */
PORT_IRQ_HANDLER(default_isr_1) {

  hpm_pal_gpio_isr(HPM_GPIO_GROUP_A);
  PORT_IRQ_EPILOGUE();
}

/**
 * @brief   GPIO0 group B interrupt handler.
 *
 * @isr
 */
PORT_IRQ_HANDLER(default_isr_2) {

  hpm_pal_gpio_isr(HPM_GPIO_GROUP_B);
  PORT_IRQ_EPILOGUE();
}

/**
 * @brief   GPIO0 group X interrupt handler.
 *
 * @isr
 */
PORT_IRQ_HANDLER(default_isr_3) {

  hpm_pal_gpio_isr(HPM_GPIO_GROUP_X);
  PORT_IRQ_EPILOGUE();
}

/**
 * @brief   GPIO0 group Y interrupt handler.
 *
 * @isr
 */
PORT_IRQ_HANDLER(default_isr_4) {

  hpm_pal_gpio_isr(HPM_GPIO_GROUP_Y);
  PORT_IRQ_EPILOGUE();
}

#endif /* PAL_USE_WAIT || PAL_USE_CALLBACKS */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   PAL driver initialization.
 *
 * @notapi
 */
void __pal_lld_init(void) {

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE)
  uint32_t i;

  for (i = 0U; i < PAL_HPM_GPIO_NUM_LINES; i++) {
    _pal_init_event(i);
  }

  hal_lld_plic_enable_irq_with_priority(HPM_IRQ_GPIO0_A, 1U);
  hal_lld_plic_enable_irq_with_priority(HPM_IRQ_GPIO0_B, 1U);
  hal_lld_plic_enable_irq_with_priority(HPM_IRQ_GPIO0_X, 1U);
  hal_lld_plic_enable_irq_with_priority(HPM_IRQ_GPIO0_Y, 1U);
#endif
}

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)

/**
 * @brief   Pad event enable.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number
 * @param[in] mode      pad event mode
 *
 * @notapi
 */
void _pal_lld_enablepadevent(ioportid_t port, iopadid_t pad,
                             ioeventmode_t mode) {
  uint32_t mask = 1UL << pad;

  if (port > HPM_GPIO_GROUP_Y) {
    return;
  }

  if ((mode & PAL_EVENT_MODE_RISING_EDGE) != 0U &&
      (mode & PAL_EVENT_MODE_FALLING_EDGE) != 0U) {
    HPM_GPIO0->TP[port].SET = mask;
    HPM_GPIO0->PD[port].SET = mask;
  }
  else if ((mode & PAL_EVENT_MODE_RISING_EDGE) != 0U) {
    HPM_GPIO0->TP[port].SET = mask;
    HPM_GPIO0->PL[port].CLEAR = mask;
    HPM_GPIO0->PD[port].CLEAR = mask;
  }
  else if ((mode & PAL_EVENT_MODE_FALLING_EDGE) != 0U) {
    HPM_GPIO0->TP[port].SET = mask;
    HPM_GPIO0->PL[port].SET = mask;
    HPM_GPIO0->PD[port].CLEAR = mask;
  }
  else {
    return;
  }

  HPM_GPIO0->IF[port].VALUE = mask;
  HPM_GPIO0->IE[port].SET = mask;
}

/**
 * @brief   Pad event disable.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number
 *
 * @notapi
 */
void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad) {
  uint32_t mask = 1UL << pad;

  if (port > HPM_GPIO_GROUP_Y) {
    return;
  }

  HPM_GPIO0->IE[port].CLEAR = mask;
  HPM_GPIO0->IF[port].VALUE = mask;
  _pal_clear_event(PAL_LINE(port, pad));
}

/**
 * @brief   Pad event enabled check.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number
 * @return              The pad event enable state.
 *
 * @notapi
 */
bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad) {

  if (port > HPM_GPIO_GROUP_Y) {
    return false;
  }

  return (HPM_GPIO0->IE[port].VALUE & (1UL << pad)) != 0U;
}

#endif /* PAL_USE_WAIT || PAL_USE_CALLBACKS */

#endif /* HAL_USE_PAL */

/** @} */

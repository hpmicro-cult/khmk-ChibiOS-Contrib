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
 * @file    TIMv1/hal_st_lld.c
 * @brief   HPM5300 ST Driver subsystem low level driver code.
 *
 * @addtogroup ST
 * @{
 */

#include "hal.h"

#if (OSAL_ST_MODE != OSAL_ST_MODE_NONE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

volatile systime_t _st_lld_alarm_time;
volatile bool _st_lld_alarm_active;

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/**
 * @brief   Machine timer interrupt handler.
 *
 * @isr
 */
PORT_IRQ_HANDLER(_port_mtimer_isr) {

  _st_lld_alarm_active = false;
  __asm__ volatile ("csrc mie, %0" : : "r" (HPM_ST_MTIE_MASK) : "memory");

  osalSysLockFromISR();
  osalOsTimerHandlerI();
  osalSysUnlockFromISR();

  PORT_IRQ_EPILOGUE();
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ST driver initialization.
 *
 * @notapi
 */
void st_lld_init(void) {

  _st_lld_alarm_time = 0U;
  _st_lld_alarm_active = false;
  __asm__ volatile ("csrc mie, %0" : : "r" (HPM_ST_MTIE_MASK) : "memory");
  _hpm_st_write_compare(0xFFFFFFFFFFFFFFFFULL);
}

#endif /* OSAL_ST_MODE != OSAL_ST_MODE_NONE */

/** @} */

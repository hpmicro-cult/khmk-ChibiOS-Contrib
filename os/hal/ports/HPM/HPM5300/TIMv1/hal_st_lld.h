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
 * @file    TIMv1/hal_st_lld.h
 * @brief   HPM5300 ST Driver subsystem low level driver header.
 * @details Free running machine timer (MCHTMR) based implementation.
 *
 * @addtogroup ST
 * @{
 */

#ifndef HAL_ST_LLD_H
#define HAL_ST_LLD_H

#include "hpm_registry.h"

#if (OSAL_ST_MODE != OSAL_ST_MODE_NONE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

#define HPM_ST_MTIE_MASK                    (0x80U)

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if (OSAL_ST_MODE != OSAL_ST_MODE_NONE)
#if (OSAL_ST_MODE != OSAL_ST_MODE_FREERUNNING)
#error "HPM5300 ST driver only supports free-running mode"
#endif
#if (OSAL_ST_RESOLUTION != 32)
#error "HPM5300 ST driver requires a 32-bit resolution"
#endif
#if ((HPM_OSC24M_FREQ % OSAL_ST_FREQUENCY) != 0)
#error "OSAL_ST_FREQUENCY must divide the 24 MHz MCHTMR clock"
#endif
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  extern volatile systime_t _st_lld_alarm_time;
  extern volatile bool _st_lld_alarm_active;
  void st_lld_init(void);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

#if (OSAL_ST_MODE == OSAL_ST_MODE_FREERUNNING) || defined(__DOXYGEN__)

static inline uint64_t _hpm_st_read_mtime(void) {
  volatile uint32_t *lo = (volatile uint32_t *)(HPM_MCHTMR_BASE + 0x00UL);
  volatile uint32_t *hi = (volatile uint32_t *)(HPM_MCHTMR_BASE + 0x04UL);
  uint32_t h1, l, h2;

  do {
    h1 = *hi;
    l = *lo;
    h2 = *hi;
  } while (h1 != h2);

  return ((uint64_t)h2 << 32) | (uint64_t)l;
}

static inline void _hpm_st_write_compare(uint64_t cmp) {
  volatile uint32_t *lo = (volatile uint32_t *)(HPM_MCHTMR_BASE + 0x08UL);
  volatile uint32_t *hi = (volatile uint32_t *)(HPM_MCHTMR_BASE + 0x0CUL);

  /* High word set to all ones first so the 64-bit compare cannot match while
     the low word is being updated.*/
  *hi = 0xFFFFFFFFUL;
  *lo = (uint32_t)cmp;
  *hi = (uint32_t)(cmp >> 32);
}

static inline void _hpm_st_program_alarm(systime_t abstime) {
  const uint32_t div = (uint32_t)(HPM_OSC24M_FREQ / OSAL_ST_FREQUENCY);
  uint64_t mtime = _hpm_st_read_mtime();
  uint64_t cur_ticks = mtime / (uint64_t)div;
  systime_t delta = (systime_t)(abstime - (systime_t)cur_ticks);
  uint64_t cmp;

  if (delta <= 0) {
    cmp = mtime + 1ULL;
  }
  else {
    cmp = (cur_ticks + (uint64_t)(uint32_t)delta) * (uint64_t)div;
  }
  _hpm_st_write_compare(cmp);
}

/**
 * @brief   Returns the time counter value.
 *
 * @return              The counter value.
 *
 * @notapi
 */
static inline systime_t st_lld_get_counter(void) {
  const uint32_t div = (uint32_t)(HPM_OSC24M_FREQ / OSAL_ST_FREQUENCY);

  return (systime_t)(_hpm_st_read_mtime() / (uint64_t)div);
}

/**
 * @brief   Starts the alarm.
 *
 * @param[in] abstime   the time to be set for the first alarm
 *
 * @notapi
 */
static inline void st_lld_start_alarm(systime_t abstime) {

  _st_lld_alarm_time = abstime;
  _hpm_st_program_alarm(abstime);
  _st_lld_alarm_active = true;
  __asm__ volatile ("csrs mie, %0" : : "r" (HPM_ST_MTIE_MASK) : "memory");
}

/**
 * @brief   Stops the alarm interrupt.
 *
 * @notapi
 */
static inline void st_lld_stop_alarm(void) {

  _st_lld_alarm_active = false;
  __asm__ volatile ("csrc mie, %0" : : "r" (HPM_ST_MTIE_MASK) : "memory");
}

/**
 * @brief   Sets the alarm time.
 *
 * @param[in] abstime   the time to be set for the next alarm
 *
 * @notapi
 */
static inline void st_lld_set_alarm(systime_t abstime) {

  _st_lld_alarm_time = abstime;
  _hpm_st_program_alarm(abstime);
}

/**
 * @brief   Returns the current alarm time.
 *
 * @return              The currently set alarm time.
 *
 * @notapi
 */
static inline systime_t st_lld_get_alarm(void) {

  return _st_lld_alarm_time;
}

/**
 * @brief   Determines if the alarm is active.
 *
 * @return              The alarm status.
 * @retval false        if the alarm is not active.
 * @retval true         if the alarm is active.
 *
 * @notapi
 */
static inline bool st_lld_is_alarm_active(void) {

  return _st_lld_alarm_active;
}

#endif /* OSAL_ST_MODE == OSAL_ST_MODE_FREERUNNING */

#endif /* OSAL_ST_MODE != OSAL_ST_MODE_NONE */

#endif /* HAL_ST_LLD_H */

/** @} */

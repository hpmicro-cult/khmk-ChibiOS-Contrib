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
 * @file    HPM5300/hal_lld.h
 * @brief   HPM5300 HAL subsystem low level driver header.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#if defined(__DOXYGEN__) || defined(HPM5361)
  #define PLATFORM_NAME           "HPMicro HPM5361 RISC-V"
#else
  #error "unsupported or unrecognized HPM5300 member"
#endif
/** @} */

/**
 * @name    Clock points
 * @{
 */
#define hal_lld_get_clock_point(clkpt)  0U
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(HPM5300_MCUCONF)
#error "Using a wrong mcuconf.h file, HPM5300_MCUCONF not defined"
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#include "hpm_registry.h"

/**
 * @brief   Enables a PLIC interrupt source.
 * @note    The priority should have been set before enabling the source.
 *
 * @param[in] irq       interrupt source number
 *
 * @notapi
 */
static inline void hal_lld_plic_enable_irq(uint32_t irq) {
  HPM_PLIC->TARGETINT[0].INTEN[irq >> 5U] |= (1UL << (irq & 31U));
}

/**
 * @brief   Disables a PLIC interrupt source.
 *
 * @param[in] irq       interrupt source number
 *
 * @notapi
 */
static inline void hal_lld_plic_disable_irq(uint32_t irq) {
  HPM_PLIC->TARGETINT[0].INTEN[irq >> 5U] &= ~(1UL << (irq & 31U));
}

/**
 * @brief   Sets the priority of a PLIC interrupt source.
 *
 * @param[in] irq       interrupt source number (1..HPM_PLIC_NUM_IRQS)
 * @param[in] prio      priority value
 *
 * @notapi
 */
static inline void hal_lld_plic_set_priority(uint32_t irq, uint32_t prio) {
  HPM_PLIC->PRIORITY[irq - 1U] = prio;
}

/**
 * @brief   Enables a PLIC interrupt source with priority.
 *
 * @param[in] irq       interrupt source number (1..HPM_PLIC_NUM_IRQS)
 * @param[in] prio      priority value
 *
 * @notapi
 */
static inline void hal_lld_plic_enable_irq_with_priority(uint32_t irq,
                                                         uint32_t prio) {
  hal_lld_plic_set_priority(irq, prio);
  hal_lld_plic_enable_irq(irq);
}

#ifdef __cplusplus
extern "C" {
#endif
  void hal_lld_init(void);
  void hal_lld_clock_enable_resource(uint32_t resource);
  void hal_lld_clock_set_node(uint32_t node, uint32_t source, uint32_t div);
  void hal_lld_clock_set_adc_source(uint32_t instance, uint32_t source);
#ifdef __cplusplus
}
#endif

#endif /* HAL_LLD_H */

/** @} */

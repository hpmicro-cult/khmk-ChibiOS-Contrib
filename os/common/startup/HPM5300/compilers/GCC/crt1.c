/*
    ChibiOS - Copyright (C) 2020 Patrick Seidel
    ChibiOS - Copyright (C) 2021 Stefan Kerkmann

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
 * @file    crt1.c
 * @brief   HPM5300 startup stub functions.
 *
 * @addtogroup HPM5300_STARTUP
 * @{
 */

#include <stdbool.h>
#include <stdint.h>

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

#if !defined(CRT1_AREAS_NUMBER) || defined(__DOXYGEN__)
#define CRT1_AREAS_NUMBER                   0
#endif

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Architecture-dependent core initialization.
 * @note    This function is a weak symbol.
 */
#if !defined(__DOXYGEN__)
__attribute__((weak))
#endif
void __core_init(void) {}

/**
 * @brief   Early initialization.
 * @note    This function is a weak symbol.
 */
#if !defined(__DOXYGEN__)
__attribute__((weak))
#endif
void __early_init(void) {}

/**
 * @brief   Late initialization.
 * @note    This function is a weak symbol.
 */
#if !defined(__DOXYGEN__)
__attribute__((weak))
#endif
void __late_init(void) {}

/**
 * @brief   Default @p main() function exit handler.
 * @note    This function is a weak symbol.
 */
#if !defined(__DOXYGEN__)
__attribute__((noreturn, weak))
#endif
void __default_exit(void) {

  while (true) {
  }
}

/**
 * @brief   Performs the initialization of the various RAM areas.
 * @note    HPM5300 section copies are performed in crt0.S; this hook is
 *          kept for compatibility with the common startup code.
 */
void __init_ram_areas(void) {
#if CRT1_AREAS_NUMBER > 0
  /* Unused by default on HPM5300. */
#endif
}

/**
 * @brief   Default PLIC interrupt handler.
 * @details Every unused entry of @p __vector_table points here. The
 *          handler reports that no preemption is required.
 */
#if !defined(__DOXYGEN__)
__attribute__((weak))
#endif
bool default_irq_handler(void) {

  return false;
}

/** @} */

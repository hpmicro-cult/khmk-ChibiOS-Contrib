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
 * @file    GPIOv1/hal_pal_lld.h
 * @brief   HPM5300 PAL low level driver header.
 *
 * @addtogroup PAL
 * @{
 */

#ifndef HAL_PAL_LLD_H
#define HAL_PAL_LLD_H

#include "hpm_registry.h"

#if HAL_USE_PAL || defined(__DOXYGEN__)

/*===========================================================================*/
/* Unsupported modes and specific modes                                      */
/*===========================================================================*/

/* Specifies palInit() without parameter, required until all platforms will
   be updated to the new style.*/
#define PAL_NEW_INIT

#undef PAL_MODE_RESET
#undef PAL_MODE_UNCONNECTED
#undef PAL_MODE_INPUT
#undef PAL_MODE_INPUT_PULLUP
#undef PAL_MODE_INPUT_PULLDOWN
#undef PAL_MODE_INPUT_ANALOG
#undef PAL_MODE_OUTPUT_PUSHPULL
#undef PAL_MODE_OUTPUT_OPENDRAIN

/**
 * @name    HPM-specific I/O mode flags
 * @{
 */
#define PAL_HPM_ALT_SELECT(n)               ((uint32_t)(n) & 0x1FU)
#define PAL_HPM_ANALOG                      (1UL << 5)
#define PAL_HPM_LOOP_BACK                   (1UL << 6)
#define PAL_HPM_DS(n)                       (((uint32_t)(n) & 0x07UL) << 7)
#define PAL_HPM_SPD(n)                      (((uint32_t)(n) & 0x03UL) << 10)
#define PAL_HPM_SR                          (1UL << 12)
#define PAL_HPM_OD                          (1UL << 13)
#define PAL_HPM_KE                          (1UL << 14)
#define PAL_HPM_PE                          (1UL << 15)
#define PAL_HPM_PS                          (1UL << 16)
#define PAL_HPM_PRS(n)                      (((uint32_t)(n) & 0x03UL) << 17)
#define PAL_HPM_HYS                         (1UL << 19)
#define PAL_HPM_OE                          (1UL << 20)

#define PAL_HPM_ALT_SELECT_MASK             (0x1FU)
#define PAL_HPM_DS_MASK                     (0x380U)
#define PAL_HPM_SPD_MASK                    (0xC00U)
#define PAL_HPM_PRS_MASK                    (0x60000U)
/** @} */

/**
 * @name    Alternate functions
 * @{
 */
#define PAL_MODE_ALTERNATE(n)               PAL_HPM_ALT_SELECT(n)
/** @} */

/**
 * @name    Standard I/O mode flags
 * @{
 */
#define PAL_MODE_RESET                      PAL_HPM_ALT_SELECT(0U)
#define PAL_MODE_UNCONNECTED                (PAL_HPM_ALT_SELECT(0U) |        \
                                             PAL_HPM_PE | PAL_HPM_PS)
#define PAL_MODE_INPUT                      PAL_HPM_ALT_SELECT(0U)
#define PAL_MODE_INPUT_PULLUP               (PAL_HPM_ALT_SELECT(0U) |        \
                                             PAL_HPM_PE | PAL_HPM_PS)
#define PAL_MODE_INPUT_PULLDOWN             (PAL_HPM_ALT_SELECT(0U) |        \
                                             PAL_HPM_PE)
#define PAL_MODE_INPUT_ANALOG               (PAL_HPM_ALT_SELECT(0U) |        \
                                             PAL_HPM_ANALOG)
#define PAL_MODE_OUTPUT_PUSHPULL            (PAL_HPM_ALT_SELECT(0U) |        \
                                             PAL_HPM_OE)
#define PAL_MODE_OUTPUT_OPENDRAIN           (PAL_HPM_ALT_SELECT(0U) |        \
                                             PAL_HPM_OE | PAL_HPM_OD)
/** @} */

/*===========================================================================*/
/* I/O Ports Types and constants.                                            */
/*===========================================================================*/

/**
 * @name    Port related definitions
 * @{
 */
#define PAL_IOPORTS_WIDTH 32

#define PAL_WHOLE_PORT ((ioportmask_t)0xFFFFFFFFU)
/** @} */

/**
 * @name    Line handling macros
 * @{
 */
/**
 * @brief   Forms a line identifier.
 * @details The port (GPIO group index: A=0, B=1, X=13, Y=14) is encoded in
 *          the upper bits and the pad number in the lower 5 bits.
 */
#define PAL_LINE(port, pad)                 ((((uint32_t)(port)) << 5U) |   \
                                             (((uint32_t)(pad)) & 0x1FU))
#define PAL_PORT(line)                      (((uint32_t)(line)) >> 5U)
#define PAL_PAD(line)                       (((uint32_t)(line)) & 0x1FU)
#define PAL_NOLINE                          ((ioline_t)-1)
/** @} */

/**
 * @brief   Type of digital I/O port sized unsigned integer.
 */
typedef uint32_t ioportmask_t;

/**
 * @brief   Type of digital I/O modes.
 */
typedef uint32_t iomode_t;

/**
 * @brief   Type of an I/O line.
 */
typedef uint32_t ioline_t;

/**
 * @brief   Type of an event mode.
 */
typedef uint32_t ioeventmode_t;

/**
 * @brief   Type of a port identifier.
 */
typedef uint32_t ioportid_t;

/**
 * @brief   Type of a pad identifier.
 */
typedef uint32_t iopadid_t;

/*===========================================================================*/
/* I/O Ports Identifiers.                                                    */
/*===========================================================================*/

#define IOPORT1                             0U

/*===========================================================================*/
/* Implementation.                                                           */
/*===========================================================================*/

#define pal_lld_init()                      __pal_lld_init()

#define pal_lld_readport(port)              (HPM_GPIO0->DI[port].VALUE)
#define pal_lld_readlatch(port)             (HPM_GPIO0->DO[port].VALUE)

#define pal_lld_writeport(port, bits)                                       \
  do {                                                                      \
    HPM_GPIO0->DO[port].VALUE = (bits);                                     \
  } while (false)

#define pal_lld_setport(port, bits)                                         \
  do {                                                                      \
    HPM_GPIO0->DO[port].SET = (bits);                                       \
  } while (false)

#define pal_lld_clearport(port, bits)                                       \
  do {                                                                      \
    HPM_GPIO0->DO[port].CLEAR = (bits);                                     \
  } while (false)

#define pal_lld_toggleport(port, bits)                                      \
  do {                                                                      \
    HPM_GPIO0->DO[port].TOGGLE = (bits);                                    \
  } while (false)

#define pal_lld_setpadmode(port, pad, mode)                                 \
  __pal_lld_setpadmode(port, pad, mode)

static inline void __pal_lld_setpadmode(ioportid_t port, iopadid_t pad,
                                        iomode_t mode) {
  IOC_Type *ioc;
  uint32_t index;
  uint32_t func_ctl = 0U;
  uint32_t pad_ctl = 0U;
  uint32_t mask = 1UL << pad;

  if (port == HPM_GPIO_GROUP_Y) {
    ioc = HPM_PIOC;
    index = HPM_IOC_PAD_PY(pad);
  }
  else {
    ioc = HPM_IOC;
    if (port == HPM_GPIO_GROUP_X) {
      index = HPM_IOC_PAD_PX(pad);
    }
    else if (port == HPM_GPIO_GROUP_B) {
      index = HPM_IOC_PAD_PB(pad);
    }
    else {
      index = HPM_IOC_PAD_PA(pad);
    }
  }

  func_ctl |= IOC_PAD_FUNC_CTL_ALT_SELECT_SET(mode & PAL_HPM_ALT_SELECT_MASK);
  if ((mode & PAL_HPM_ANALOG) != 0U) {
    func_ctl |= IOC_PAD_FUNC_CTL_ANALOG_MASK;
  }
  if ((mode & PAL_HPM_LOOP_BACK) != 0U) {
    func_ctl |= IOC_PAD_FUNC_CTL_LOOP_BACK_MASK;
  }

  pad_ctl |= IOC_PAD_PAD_CTL_DS_SET((mode & PAL_HPM_DS_MASK) >> 7U);
  pad_ctl |= IOC_PAD_PAD_CTL_SPD_SET((mode & PAL_HPM_SPD_MASK) >> 10U);
  if ((mode & PAL_HPM_SR) != 0U) {
    pad_ctl |= IOC_PAD_PAD_CTL_SR_SET(1U);
  }
  if ((mode & PAL_HPM_OD) != 0U) {
    pad_ctl |= IOC_PAD_PAD_CTL_OD_SET(1U);
  }
  if ((mode & PAL_HPM_KE) != 0U) {
    pad_ctl |= IOC_PAD_PAD_CTL_KE_SET(1U);
  }
  if ((mode & PAL_HPM_PE) != 0U) {
    pad_ctl |= IOC_PAD_PAD_CTL_PE_SET(1U);
  }
  if ((mode & PAL_HPM_PS) != 0U) {
    pad_ctl |= IOC_PAD_PAD_CTL_PS_SET(1U);
  }
  pad_ctl |= IOC_PAD_PAD_CTL_PRS_SET((mode & PAL_HPM_PRS_MASK) >> 17U);
  if ((mode & PAL_HPM_HYS) != 0U) {
    pad_ctl |= IOC_PAD_PAD_CTL_HYS_SET(1U);
  }

  ioc->PAD[index].FUNC_CTL = func_ctl;
  ioc->PAD[index].PAD_CTL = pad_ctl;

  if ((mode & PAL_HPM_OE) != 0U) {
    HPM_GPIO0->OE[port].SET = mask;
  }
  else {
    HPM_GPIO0->OE[port].CLEAR = mask;
  }
}

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)

#define PAL_HPM_GPIO_NUM_LINES              480U

#if !defined(__DOXYGEN__)
extern palevent_t _pal_events[PAL_HPM_GPIO_NUM_LINES];
#endif

#define pal_lld_get_line_event(line)                                        \
  (&_pal_events[(line)])

#define pal_lld_get_pad_event(port, pad)                                    \
  (&_pal_events[PAL_LINE(port, pad)])

#define pal_lld_enablepadevent(port, pad, mode)                             \
  _pal_lld_enablepadevent(port, pad, mode)

#define pal_lld_disablepadevent(port, pad)                                  \
  _pal_lld_disablepadevent(port, pad)

#define pal_lld_ispadeventenabled(port, pad)                                \
  _pal_lld_ispadeventenabled(port, pad)

#endif /* PAL_USE_WAIT || PAL_USE_CALLBACKS */

#ifdef __cplusplus
extern "C" {
#endif
  void __pal_lld_init(void);
#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)
  void _pal_lld_enablepadevent(ioportid_t port, iopadid_t pad,
                               ioeventmode_t mode);
  void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad);
  bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad);
#endif
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_PAL */

#endif /* HAL_PAL_LLD_H */

/** @} */

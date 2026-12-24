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
 * @file    I2Cv1/hal_i2c_lld.h
 * @brief   HPM5300 I2C Driver subsystem low level driver header.
 * @note    I2C register layout and commands follow the HPM SDK
 *          (soc/HPM5300/ip/hpm_i2c_regs.h and drivers/src/hpm_i2c_drv.c).
 *
 * @addtogroup I2C
 * @{
 */

#ifndef HAL_I2C_LLD_H
#define HAL_I2C_LLD_H

#if (HAL_USE_I2C == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile-time configuration.                                    */
/*===========================================================================*/

#if !defined(HPM_I2C_USE_I2C0)
#define HPM_I2C_USE_I2C0                    FALSE
#endif
#if !defined(HPM_I2C_USE_I2C1)
#define HPM_I2C_USE_I2C1                    FALSE
#endif
#if !defined(HPM_I2C_USE_I2C2)
#define HPM_I2C_USE_I2C2                    FALSE
#endif
#if !defined(HPM_I2C_USE_I2C3)
#define HPM_I2C_USE_I2C3                    FALSE
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of an I2C address.
 */
typedef uint16_t i2caddr_t;

/**
 * @brief   Type of I2C error flags.
 */
typedef uint32_t i2cflags_t;

/**
 * @brief   I2C configuration structure.
 */
typedef struct {
  uint32_t                  speed;
  bool                      addressing_10bit;
} I2CConfig;

/**
 * @brief   I2C driver structure.
 */
typedef struct I2CDriver {
  i2cstate_t                state;
  const I2CConfig           *config;
  i2cflags_t                errors;
  mutex_t                   mutex;
  thread_t                  *thread;
  i2caddr_t                 addr;
  I2C_Type                  *i2c;
  uint32_t                  irq;
  uint32_t                  resource;
  uint32_t                  node;
  uint32_t                  flags;
} I2CDriver;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if HPM_I2C_USE_I2C0 && !defined(__DOXYGEN__)
extern I2CDriver I2CD1;
#endif
#if HPM_I2C_USE_I2C1 && !defined(__DOXYGEN__)
extern I2CDriver I2CD2;
#endif
#if HPM_I2C_USE_I2C2 && !defined(__DOXYGEN__)
extern I2CDriver I2CD3;
#endif
#if HPM_I2C_USE_I2C3 && !defined(__DOXYGEN__)
extern I2CDriver I2CD4;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void i2c_lld_init(void);
  void i2c_lld_start(I2CDriver *i2cp);
  void i2c_lld_stop(I2CDriver *i2cp);
  i2cflags_t i2c_lld_get_errors(I2CDriver *i2cp);
  msg_t i2c_lld_master_transmit_timeout(I2CDriver *i2cp, i2caddr_t addr,
                                        const uint8_t *txbuf, size_t txbytes,
                                        uint8_t *rxbuf, size_t rxbytes,
                                        sysinterval_t timeout);
  msg_t i2c_lld_master_receive_timeout(I2CDriver *i2cp, i2caddr_t addr,
                                       uint8_t *rxbuf, size_t rxbytes,
                                       sysinterval_t timeout);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_I2C */

#endif /* HAL_I2C_LLD_H */

/** @} */

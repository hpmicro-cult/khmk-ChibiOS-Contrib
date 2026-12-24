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
 * @file    I2Cv1/hal_i2c_lld.c
 * @brief   HPM5300 I2C Driver subsystem low level driver code.
 * @note    Master transfers poll the ADDRHIT/FIFO/CMPL status bits as in the
 *          HPM SDK (hpm_i2c_drv.c); timeout limits follow the SDK retry
 *          counts (50000 for transfer, 5000 for address phase).
 *
 * @addtogroup I2C
 * @{
 */

#include "hal.h"

#if (HAL_USE_I2C == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define HPM_I2C_CMD_NO_ACTION               (0U)
#define HPM_I2C_CMD_ISSUE_TRANSMISSION      (1U)
#define HPM_I2C_CMD_ACK                     (2U)
#define HPM_I2C_CMD_NACK                    (3U)
#define HPM_I2C_CMD_CLEAR_FIFO              (4U)
#define HPM_I2C_CMD_RESET                   (5U)
#define HPM_I2C_DIR_WRITE                   (0U)
#define HPM_I2C_DIR_READ                    (1U)

#define HPM_I2C_RETRY_TRANSFER              (50000U)
#define HPM_I2C_RETRY_ADDRHIT               (5000U)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if HPM_I2C_USE_I2C0
I2CDriver I2CD1;
#endif
#if HPM_I2C_USE_I2C1
I2CDriver I2CD2;
#endif
#if HPM_I2C_USE_I2C2
I2CDriver I2CD3;
#endif
#if HPM_I2C_USE_I2C3
I2CDriver I2CD4;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void hpm_i2c_driver_init(I2CDriver *i2cp, I2C_Type *i2c,
                                uint32_t resource, uint32_t node,
                                uint32_t irq) {
  i2cObjectInit(i2cp);
  i2cp->i2c = i2c;
  i2cp->irq = irq;
  i2cp->resource = resource;
  i2cp->node = node;
  i2cp->flags = 0U;
}

static void hpm_i2c_reset(I2C_Type *i2c) {

  i2c->CTRL = 0U;
  i2c->CMD = I2C_CMD_CMD_SET(HPM_I2C_CMD_RESET);
  i2c->SETUP &= ~I2C_SETUP_IICEN_MASK;
}

static void hpm_i2c_configure(I2CDriver *i2cp) {
  I2C_Type *i2c = i2cp->i2c;
  uint32_t speed = (i2cp->config != NULL) ? i2cp->config->speed : 0U;
  uint32_t t_high, t_low, setup_time, hold_time;
  uint32_t sclratio;
  uint32_t tpclk = 10000000000UL / HPM_OSC24M_FREQ;
  uint32_t t_sclhi, t_sudat, t_hddat;
  uint32_t setup = 0U;

  if ((speed == 0U) || (speed <= 100000U)) {
    /* Standard mode, 100 kHz (hpm_i2c_drv.c normal mode timings). */
    t_high = 40000U;
    t_low = 47000U;
    sclratio = 1U;
    setup_time = 2500U;
    hold_time = 3000U;
  }
  else if (speed <= 400000U) {
    /* Fast mode, 400 kHz. */
    t_high = 6000U;
    t_low = 13000U;
    sclratio = 2U;
    setup_time = 1000U;
    hold_time = 3000U;
  }
  else {
    /* Fast mode plus, 1 MHz. */
    t_high = 2600U;
    t_low = 5000U;
    sclratio = 2U;
    setup_time = 500U;
    hold_time = 0U;
  }
  (void)t_low;

  t_sclhi = t_high / tpclk;
  if (t_sclhi == 0U) {
    t_sclhi = 1U;
  }
  t_sudat = setup_time / tpclk;
  t_hddat = hold_time / tpclk;
  if (t_sudat > 31U) {
    t_sudat = 31U;
  }
  if (t_hddat > 31U) {
    t_hddat = 31U;
  }
  if (t_sclhi > 511U) {
    t_sclhi = 511U;
  }

  setup = I2C_SETUP_T_SP_SET(1U) |
          I2C_SETUP_T_SUDAT_SET(t_sudat) |
          I2C_SETUP_T_HDDAT_SET(t_hddat) |
          I2C_SETUP_T_SCLRADIO_SET(sclratio - 1U) |
          I2C_SETUP_T_SCLHI_SET(t_sclhi) |
          I2C_SETUP_MASTER_MASK;
  if ((i2cp->config != NULL) && i2cp->config->addressing_10bit) {
    setup |= I2C_SETUP_ADDRESSING_MASK;
  }

  i2c->TPM = I2C_TPM_TPM_SET(0U);
  i2c->CFG = (i2c->CFG & ~I2C_CFG_FIFOSIZE_MASK);
  i2c->SETUP = setup | I2C_SETUP_IICEN_MASK;
}

static uint32_t hpm_i2c_wait_cmpl(I2C_Type *i2c) {
  uint32_t retry = HPM_I2C_RETRY_TRANSFER;

  while ((i2c->STATUS & I2C_STATUS_CMPL_MASK) == 0U) {
    if (retry-- == 0U) {
      return 0U;
    }
  }
  return 1U;
}

static void hpm_i2c_start_cmd(I2C_Type *i2c, i2caddr_t addr,
                              uint32_t dir, size_t len) {
  uint32_t ctrl;

  i2c->STATUS = I2C_STATUS_CMPL_MASK;
  i2c->CMD = I2C_CMD_CMD_SET(HPM_I2C_CMD_CLEAR_FIFO);
  i2c->ADDR = I2C_ADDR_ADDR_SET(addr);

  ctrl = I2C_CTRL_PHASE_START_MASK | I2C_CTRL_PHASE_ADDR_MASK |
         I2C_CTRL_PHASE_DATA_MASK | I2C_CTRL_PHASE_STOP_MASK |
         ((dir == HPM_I2C_DIR_READ) ? I2C_CTRL_DIR_MASK : 0U) |
         I2C_CTRL_DATACNT_SET(len & 0xFFU);
  if (len > 255U) {
    ctrl |= ((uint32_t)((len >> 8U) & 0xFFU) << I2C_CTRL_DATACNT_HIGH_SHIFT);
  }
  i2c->CTRL = ctrl;
  i2c->CMD = I2C_CMD_CMD_SET(HPM_I2C_CMD_ISSUE_TRANSMISSION);
}

static void hpm_i2c_write_transfer(I2CDriver *i2cp, i2caddr_t addr,
                                   const uint8_t *txbuf, size_t txbytes) {
  I2C_Type *i2c = i2cp->i2c;
  size_t sent = 0U;
  uint32_t retry = HPM_I2C_RETRY_TRANSFER;

  hpm_i2c_start_cmd(i2c, addr, HPM_I2C_DIR_WRITE, txbytes);

  while (sent < txbytes) {
    if ((i2c->STATUS & I2C_STATUS_FIFOFULL_MASK) == 0U) {
      i2c->DATA = txbuf[sent];
      sent++;
    }
    if ((i2c->STATUS & I2C_STATUS_ARBLOSE_MASK) != 0U) {
      i2cp->errors |= I2C_ARBITRATION_LOST;
      return;
    }
    if (retry-- == 0U) {
      i2cp->errors |= I2C_TIMEOUT;
      return;
    }
  }

  if (hpm_i2c_wait_cmpl(i2c) == 0U) {
    i2cp->errors |= I2C_TIMEOUT;
    return;
  }
  if ((i2c->STATUS & I2C_STATUS_ARBLOSE_MASK) != 0U) {
    i2cp->errors |= I2C_ARBITRATION_LOST;
  }
  else if ((i2c->STATUS & I2C_STATUS_ACK_MASK) == 0U) {
    i2cp->errors |= I2C_ACK_FAILURE;
  }
}

static void hpm_i2c_read_transfer(I2CDriver *i2cp, i2caddr_t addr,
                                  uint8_t *rxbuf, size_t rxbytes) {
  I2C_Type *i2c = i2cp->i2c;
  size_t recv = 0U;
  uint32_t retry = HPM_I2C_RETRY_TRANSFER;

  hpm_i2c_start_cmd(i2c, addr, HPM_I2C_DIR_READ, rxbytes);

  while (recv < rxbytes) {
    if ((i2c->STATUS & I2C_STATUS_FIFOEMPTY_MASK) == 0U) {
      rxbuf[recv++] = (uint8_t)i2c->DATA;
      if (recv < rxbytes) {
        i2c->CMD = I2C_CMD_CMD_SET(HPM_I2C_CMD_ACK);
      }
      else {
        i2c->CMD = I2C_CMD_CMD_SET(HPM_I2C_CMD_NACK);
      }
    }
    if ((i2c->STATUS & I2C_STATUS_ARBLOSE_MASK) != 0U) {
      i2cp->errors |= I2C_ARBITRATION_LOST;
      return;
    }
    if (retry-- == 0U) {
      i2cp->errors |= I2C_TIMEOUT;
      return;
    }
  }

  if (hpm_i2c_wait_cmpl(i2c) == 0U) {
    i2cp->errors |= I2C_TIMEOUT;
    return;
  }
  if ((i2c->STATUS & I2C_STATUS_ARBLOSE_MASK) != 0U) {
    i2cp->errors |= I2C_ARBITRATION_LOST;
  }
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level I2C driver initialization.
 *
 * @notapi
 */
void i2c_lld_init(void) {

#if HPM_I2C_USE_I2C0
  hpm_i2c_driver_init(&I2CD1, HPM_I2C0, HPM_CLOCK_RESOURCE_I2C0,
                      HPM_CLOCK_NODE_I2C0, HPM_IRQ_I2C0);
#endif
#if HPM_I2C_USE_I2C1
  hpm_i2c_driver_init(&I2CD2, HPM_I2C1, HPM_CLOCK_RESOURCE_I2C1,
                      HPM_CLOCK_NODE_I2C1, HPM_IRQ_I2C1);
#endif
#if HPM_I2C_USE_I2C2
  hpm_i2c_driver_init(&I2CD3, HPM_I2C2, HPM_CLOCK_RESOURCE_I2C2,
                      HPM_CLOCK_NODE_I2C2, HPM_IRQ_I2C2);
#endif
#if HPM_I2C_USE_I2C3
  hpm_i2c_driver_init(&I2CD4, HPM_I2C3, HPM_CLOCK_RESOURCE_I2C3,
                      HPM_CLOCK_NODE_I2C3, HPM_IRQ_I2C3);
#endif
}

/**
 * @brief   Configures and activates the I2C peripheral.
 *
 * @param[in] i2cp      pointer to the @p I2CDriver object
 *
 * @notapi
 */
void i2c_lld_start(I2CDriver *i2cp) {

  if (i2cp->state == I2C_STOP) {
    hal_lld_clock_enable_resource(i2cp->resource);
    hal_lld_clock_set_node(i2cp->node, HPM_CLOCK_SOURCE_OSC0, 1U);
  }

  hpm_i2c_reset(i2cp->i2c);
  hpm_i2c_configure(i2cp);
}

/**
 * @brief   Deactivates the I2C peripheral.
 *
 * @param[in] i2cp      pointer to the @p I2CDriver object
 *
 * @notapi
 */
void i2c_lld_stop(I2CDriver *i2cp) {

  if (i2cp->state == I2C_READY) {
    hpm_i2c_reset(i2cp->i2c);
  }
}

/**
 * @brief   Returns the I2C error flags.
 *
 * @param[in] i2cp      pointer to the @p I2CDriver object
 * @return              The error flags.
 *
 * @notapi
 */
i2cflags_t i2c_lld_get_errors(I2CDriver *i2cp) {

  return i2cp->errors;
}

/**
 * @brief   Performs an I2C master transmit transaction.
 *
 * @param[in] i2cp      pointer to the @p I2CDriver object
 * @param[in] addr      slave device address
 * @param[in] txbuf     transmit buffer
 * @param[in] txbytes   number of bytes to transmit
 * @param[out] rxbuf    receive buffer
 * @param[in] rxbytes   number of bytes to receive
 * @param[in] timeout   timeout interval
 *
 * @notapi
 */
msg_t i2c_lld_master_transmit_timeout(I2CDriver *i2cp, i2caddr_t addr,
                                      const uint8_t *txbuf, size_t txbytes,
                                      uint8_t *rxbuf, size_t rxbytes,
                                      sysinterval_t timeout) {
  (void)timeout;

  if (txbytes > 0U) {
    hpm_i2c_write_transfer(i2cp, addr, txbuf, txbytes);
  }
  if ((i2cp->errors == I2C_NO_ERROR) && (rxbytes > 0U)) {
    hpm_i2c_read_transfer(i2cp, addr, rxbuf, rxbytes);
  }
  if ((i2cp->errors & I2C_TIMEOUT) != 0U) {
    return MSG_TIMEOUT;
  }
  return (i2cp->errors == I2C_NO_ERROR) ? MSG_OK : MSG_RESET;
}

/**
 * @brief   Performs an I2C master receive transaction.
 *
 * @param[in] i2cp      pointer to the @p I2CDriver object
 * @param[in] addr      slave device address
 * @param[out] rxbuf    receive buffer
 * @param[in] rxbytes   number of bytes to receive
 * @param[in] timeout   timeout interval
 *
 * @notapi
 */
msg_t i2c_lld_master_receive_timeout(I2CDriver *i2cp, i2caddr_t addr,
                                     uint8_t *rxbuf, size_t rxbytes,
                                     sysinterval_t timeout) {
  (void)timeout;

  hpm_i2c_read_transfer(i2cp, addr, rxbuf, rxbytes);
  if ((i2cp->errors & I2C_TIMEOUT) != 0U) {
    return MSG_TIMEOUT;
  }
  return (i2cp->errors == I2C_NO_ERROR) ? MSG_OK : MSG_RESET;
}

#endif /* HAL_USE_I2C */

/** @} */

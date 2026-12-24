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
 * @file    SPIv1/hal_spi_lld.c
 * @brief   HPM5300 SPI Driver subsystem low level driver code.
 * @note    Data is moved through the 8-entry FIFO using the status flags as in
 *          spi_write_data()/spi_read_data() from the HPM SDK (hpm_spi_drv.c).
 *
 * @addtogroup SPI
 * @{
 */

#include "hal.h"

#if (HAL_USE_SPI == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define HPM_SPI_FIFO_DEPTH                  (8U)
#define HPM_SPI_DEFAULT_CS2SCLK             (4U)
#define HPM_SPI_DEFAULT_CSHT                (12U)
#define HPM_SPI_DEFAULT_DATALEN             (8U)
#define HPM_SPI_DEFAULT_SCLK_DIV            (2U)

#define HPM_SPI_FLAG_TX                     (1U)
#define HPM_SPI_FLAG_RX                     (2U)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if HPM_SPI_USE_SPI0
SPIDriver SPID1;
#endif
#if HPM_SPI_USE_SPI1
SPIDriver SPID2;
#endif
#if HPM_SPI_USE_SPI2
SPIDriver SPID3;
#endif
#if HPM_SPI_USE_SPI3
SPIDriver SPID4;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void hpm_spi_driver_init(SPIDriver *spip, SPI_Type *spi,
                                uint32_t resource, uint32_t node,
                                uint32_t irq) {
  spiObjectInit(spip);
  spip->spi = spi;
  spip->irq = irq;
  spip->resource = resource;
  spip->node = node;
  spip->txbuf = NULL;
  spip->rxbuf = NULL;
  spip->n = 0U;
  spip->idx = 0U;
  spip->flags = 0U;
}

static uint32_t hpm_spi_datalen(const SPIConfig *config) {

  if ((config->data_len == 0U) || (config->data_len > 32U)) {
    return HPM_SPI_DEFAULT_DATALEN;
  }
  return config->data_len;
}

static uint32_t hpm_spi_frame_mask(const SPIConfig *config) {
  uint32_t len = hpm_spi_datalen(config);

  if (len >= 32U) {
    return 0xFFFFFFFFUL;
  }
  return (1UL << len) - 1UL;
}

static void hpm_spi_reset_fifos(SPI_Type *spi) {

  spi->CTRL |= SPI_CTRL_TXFIFORST_MASK | SPI_CTRL_RXFIFORST_MASK;
  spi->CTRL &= ~(SPI_CTRL_TXFIFORST_MASK | SPI_CTRL_RXFIFORST_MASK);
}

static void hpm_spi_configure(SPIDriver *spip) {
  SPI_Type *spi = spip->spi;
  const SPIConfig *config = spip->config;
  uint32_t datalen = hpm_spi_datalen(config);
  uint32_t div = config->sclk_div;
  uint32_t cs2sclk = config->cs2sclk;
  uint32_t csht = config->csht;
  uint32_t fmt = 0U;

  if (div == 0U) {
    div = HPM_SPI_DEFAULT_SCLK_DIV;
  }
  if (div < 2U) {
    div = 2U;
  }
  if (div > 510U) {
    div = 510U;
  }
  div = (div + 1U) & ~1U;
  if (cs2sclk == 0U) {
    cs2sclk = HPM_SPI_DEFAULT_CS2SCLK;
  }
  if (csht == 0U) {
    csht = HPM_SPI_DEFAULT_CSHT;
  }

  spi->CTRL = SPI_CTRL_SPIRST_MASK;
  spi->CTRL = 0U;

  fmt = SPI_TRANSFMT_DATALEN_SET(datalen - 1U) |
        SPI_TRANSFMT_ADDRLEN_SET(0U);
  if ((config->mode & 3U) == 3U) {
    fmt |= SPI_TRANSFMT_CPOL_MASK;
  }
  if ((config->mode & 3U) == 1U) {
    fmt |= SPI_TRANSFMT_CPHA_MASK;
  }
  if ((config->mode & 3U) == 2U) {
    fmt |= SPI_TRANSFMT_CPHA_MASK;
  }
  if (config->lsb_first) {
    fmt |= SPI_TRANSFMT_LSB_MASK;
  }
  spi->TRANSFMT = fmt;
  spi->TRANSCTRL = 0U;
  spi->INTREN = 0U;
  spi->INTRST = SPI_INTR_END_MASK | SPI_INTR_TXFIFO_MASK |
                SPI_INTR_RXFIFO_MASK | SPI_INTR_TXUNDERRUN_MASK |
                SPI_INTR_RXOVERFLOW_MASK;
  spi->TIMING = SPI_TIMING_CS2SCLK_SET(cs2sclk) |
                SPI_TIMING_CSHT_SET(csht) |
                SPI_TIMING_SCLK_DIV_SET((div / 2U) - 1U);
  hpm_spi_reset_fifos(spi);
}

static uint32_t hpm_spi_tx_value(SPIDriver *spip) {
  uint32_t value;

  if (((spip->flags & HPM_SPI_FLAG_TX) != 0U) &&
      (spip->txbuf != NULL) && (spip->idx < spip->n)) {
    if (hpm_spi_datalen(spip->config) <= 8U) {
      value = spip->txbuf[spip->idx * 1U];
    }
    else if (hpm_spi_datalen(spip->config) <= 16U) {
      value = (uint32_t)spip->txbuf[spip->idx * 2U] |
              ((uint32_t)spip->txbuf[spip->idx * 2U + 1U] << 8U);
    }
    else {
      value = 0xFFFFFFFFUL;
    }
  }
  else {
    value = hpm_spi_frame_mask(spip->config);
  }
  return value & hpm_spi_frame_mask(spip->config);
}

static void hpm_spi_rx_store(SPIDriver *spip, uint32_t value) {
  uint32_t len = hpm_spi_datalen(spip->config);

  if (((spip->flags & HPM_SPI_FLAG_RX) != 0U) &&
      (spip->rxbuf != NULL) && (spip->idx < spip->n)) {
    if (len <= 8U) {
      spip->rxbuf[spip->idx * 1U] = (uint8_t)value;
    }
    else if (len <= 16U) {
      spip->rxbuf[spip->idx * 2U] = (uint8_t)value;
      spip->rxbuf[spip->idx * 2U + 1U] = (uint8_t)(value >> 8U);
    }
  }
}

static void hpm_spi_fill_tx(SPIDriver *spip) {
  SPI_Type *spi = spip->spi;

  while ((spip->idx < spip->n) &&
         ((spi->STATUS & SPI_STATUS_TXFULL_MASK) == 0U)) {
    uint32_t value = hpm_spi_tx_value(spip);

    spi->DATA = value;
    spi->RD_TRANS_CNT;
    /* Do not advance idx before the matching receive is consumed. */
    break;
  }
}

static void hpm_spi_isr_serve(SPIDriver *spip) {
  SPI_Type *spi = spip->spi;
  uint32_t intr = spi->INTRST;
  uint32_t len = hpm_spi_datalen(spip->config);
  size_t step = (len <= 8U) ? 1U : ((len <= 16U) ? 2U : 4U);

  if ((intr & SPI_INTR_RXOVERFLOW_MASK) != 0U) {
    spi->INTRST = SPI_INTR_RXOVERFLOW_MASK;
  }
  if ((intr & SPI_INTR_TXUNDERRUN_MASK) != 0U) {
    spi->INTRST = SPI_INTR_TXUNDERRUN_MASK;
  }

  while ((spi->STATUS & SPI_STATUS_RXEMPTY_MASK) == 0U) {
    uint32_t value = spi->DATA;

    if (spip->idx < spip->n) {
      hpm_spi_rx_store(spip, value);
      spip->idx++;
    }

    if (spip->idx < spip->n) {
      while ((spi->STATUS & SPI_STATUS_TXFULL_MASK) != 0U) {
      }
      spi->DATA = hpm_spi_tx_value(spip);
    }
  }

  while ((spip->idx < spip->n) &&
         ((spi->STATUS & SPI_STATUS_TXFULL_MASK) == 0U)) {
    spi->DATA = hpm_spi_tx_value(spip);
    break;
  }

  if (spip->idx >= spip->n) {
    if ((spip->config != NULL) && spip->config->circular) {
      spi->INTRST = SPI_INTR_END_MASK | SPI_INTR_RXFIFO_MASK;
      _spi_isr_half_code(spip);
      _spi_isr_full_code(spip);
      spip->idx = 0U;
      hpm_spi_fill_tx(spip);
    }
    else {
      spi->INTREN = 0U;
      spi->INTRST = SPI_INTR_END_MASK | SPI_INTR_RXFIFO_MASK;
      _spi_isr_code(spip);
    }
  }
  else if ((len > 0U) && (((spip->idx * step) * 2U) >=
                          (spip->n * step))) {
    if ((spip->config != NULL) && spip->config->circular) {
      _spi_isr_half_code(spip);
    }
  }
  (void)step;
  (void)HPM_SPI_FIFO_DEPTH;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if HPM_SPI_USE_SPI0
PORT_IRQ_HANDLER(default_isr_25) {
  osalSysLockFromISR();
  hpm_spi_isr_serve(&SPID1);
  osalSysUnlockFromISR();
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_SPI_USE_SPI1
PORT_IRQ_HANDLER(default_isr_26) {
  osalSysLockFromISR();
  hpm_spi_isr_serve(&SPID2);
  osalSysUnlockFromISR();
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_SPI_USE_SPI2
PORT_IRQ_HANDLER(default_isr_27) {
  osalSysLockFromISR();
  hpm_spi_isr_serve(&SPID3);
  osalSysUnlockFromISR();
  PORT_IRQ_EPILOGUE();
}
#endif

#if HPM_SPI_USE_SPI3
PORT_IRQ_HANDLER(default_isr_28) {
  osalSysLockFromISR();
  hpm_spi_isr_serve(&SPID4);
  osalSysUnlockFromISR();
  PORT_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level SPI driver initialization.
 *
 * @notapi
 */
void spi_lld_init(void) {

#if HPM_SPI_USE_SPI0
  hpm_spi_driver_init(&SPID1, HPM_SPI0, HPM_CLOCK_RESOURCE_SPI0,
                      HPM_CLOCK_NODE_SPI0, HPM_IRQ_SPI0);
#endif
#if HPM_SPI_USE_SPI1
  hpm_spi_driver_init(&SPID2, HPM_SPI1, HPM_CLOCK_RESOURCE_SPI1,
                      HPM_CLOCK_NODE_SPI1, HPM_IRQ_SPI1);
#endif
#if HPM_SPI_USE_SPI2
  hpm_spi_driver_init(&SPID3, HPM_SPI2, HPM_CLOCK_RESOURCE_SPI2,
                      HPM_CLOCK_NODE_SPI2, HPM_IRQ_SPI2);
#endif
#if HPM_SPI_USE_SPI3
  hpm_spi_driver_init(&SPID4, HPM_SPI3, HPM_CLOCK_RESOURCE_SPI3,
                      HPM_CLOCK_NODE_SPI3, HPM_IRQ_SPI3);
#endif
}

/**
 * @brief   Configures and activates the SPI peripheral.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
void spi_lld_start(SPIDriver *spip) {

  if (spip->state == SPI_STOP) {
    hal_lld_clock_enable_resource(spip->resource);
    hal_lld_clock_set_node(spip->node, HPM_CLOCK_SOURCE_OSC0, 1U);
    hal_lld_plic_enable_irq_with_priority(spip->irq, 1U);
  }

  hpm_spi_configure(spip);
}

/**
 * @brief   Deactivates the SPI peripheral.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
void spi_lld_stop(SPIDriver *spip) {

  if (spip->state == SPI_READY) {
    spip->spi->INTREN = 0U;
    spip->spi->CTRL = 0U;
    hal_lld_plic_disable_irq(spip->irq);
  }
}

/**
 * @brief   Asserts the slave select signal for the specified SPI driver.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
void spi_lld_select(SPIDriver *spip) {

#if SPI_SELECT_MODE == SPI_SELECT_MODE_PAD
  palClearPad(spip->config->ssport, spip->config->sspad);
#else
  (void)spip;
#endif
}

/**
 * @brief   Deasserts the slave select signal for the specified SPI driver.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
void spi_lld_unselect(SPIDriver *spip) {

#if SPI_SELECT_MODE == SPI_SELECT_MODE_PAD
  palSetPad(spip->config->ssport, spip->config->sspad);
#else
  (void)spip;
#endif
}

static void hpm_spi_start_transfer(SPIDriver *spip, size_t n,
                                   const void *txbuf, void *rxbuf,
                                   uint32_t flags) {
  SPI_Type *spi = spip->spi;

  spip->txbuf = (const uint8_t *)txbuf;
  spip->rxbuf = (uint8_t *)rxbuf;
  spip->n = n;
  spip->idx = 0U;
  spip->flags = flags;

  spi->INTREN = 0U;
  spi->INTRST = SPI_INTR_END_MASK | SPI_INTR_TXFIFO_MASK |
                SPI_INTR_RXFIFO_MASK | SPI_INTR_TXUNDERRUN_MASK |
                SPI_INTR_RXOVERFLOW_MASK;
  hpm_spi_reset_fifos(spi);

  if (n == 0U) {
    _spi_isr_code(spip);
    return;
  }

  /* Put the first frame into the TX FIFO. */
  while ((spi->STATUS & SPI_STATUS_TXFULL_MASK) != 0U) {
  }
  spi->DATA = hpm_spi_tx_value(spip);

  spi->INTREN = SPI_INTR_RXFIFO_MASK | SPI_INTR_RXOVERFLOW_MASK |
                SPI_INTR_TXUNDERRUN_MASK;
}

/**
 * @brief   Starts a SPI transmission.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of frames to send
 *
 * @notapi
 */
void spi_lld_ignore(SPIDriver *spip, size_t n) {

  hpm_spi_start_transfer(spip, n, NULL, NULL, 0U);
}

/**
 * @brief   Exchanges data over SPI.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of frames to exchange
 * @param[in] txbuf     transmit buffer
 * @param[out] rxbuf    receive buffer
 *
 * @notapi
 */
void spi_lld_exchange(SPIDriver *spip, size_t n, const void *txbuf,
                      void *rxbuf) {

  hpm_spi_start_transfer(spip, n, txbuf, rxbuf,
                         HPM_SPI_FLAG_TX | HPM_SPI_FLAG_RX);
}

/**
 * @brief   Sends data over SPI.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of frames to send
 * @param[in] txbuf     transmit buffer
 *
 * @notapi
 */
void spi_lld_send(SPIDriver *spip, size_t n, const void *txbuf) {

  hpm_spi_start_transfer(spip, n, txbuf, NULL, HPM_SPI_FLAG_TX);
}

/**
 * @brief   Receives data from SPI.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of frames to receive
 * @param[out] rxbuf    receive buffer
 *
 * @notapi
 */
void spi_lld_receive(SPIDriver *spip, size_t n, void *rxbuf) {

  hpm_spi_start_transfer(spip, n, NULL, rxbuf, HPM_SPI_FLAG_RX);
}

/**
 * @brief   Aborts an SPI transmission.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
void spi_lld_abort(SPIDriver *spip) {

  spip->spi->INTREN = 0U;
  spip->spi->INTRST = SPI_INTR_END_MASK | SPI_INTR_TXFIFO_MASK |
                      SPI_INTR_RXFIFO_MASK | SPI_INTR_TXUNDERRUN_MASK |
                      SPI_INTR_RXOVERFLOW_MASK;
  spip->spi->CTRL |= SPI_CTRL_SPIRST_MASK;
  spip->spi->CTRL &= ~SPI_CTRL_SPIRST_MASK;
  hpm_spi_reset_fifos(spip->spi);
  spip->n = 0U;
  spip->idx = 0U;
}

/**
 * @brief   Exchanges one frame using a polled wait.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] frame     frame to send
 * @return              The received frame.
 *
 * @notapi
 */
uint16_t spi_lld_polled_exchange(SPIDriver *spip, uint16_t frame) {
  SPI_Type *spi = spip->spi;
  uint32_t timeout;
  uint32_t rx;

  while ((spi->STATUS & SPI_STATUS_TXFULL_MASK) != 0U) {
  }
  spi->DATA = frame & hpm_spi_frame_mask(spip->config);
  timeout = 5000U;
  while ((spi->STATUS & SPI_STATUS_RXEMPTY_MASK) != 0U) {
    if (timeout-- == 0U) {
      return 0U;
    }
  }
  rx = spi->DATA;
  return (uint16_t)(rx & 0xFFFFU);
}

#endif /* HAL_USE_SPI */

/** @} */

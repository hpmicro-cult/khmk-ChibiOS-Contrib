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
 * @file    SPIv1/hal_spi_lld.h
 * @brief   HPM5300 SPI Driver subsystem low level driver header.
 * @note    SPI register layout and fields follow the HPM SDK
 *          (soc/HPM5300/ip/hpm_spi_regs.h and drivers/src/hpm_spi_drv.c).
 *
 * @addtogroup SPI
 * @{
 */

#ifndef HAL_SPI_LLD_H
#define HAL_SPI_LLD_H

#if (HAL_USE_SPI == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

#define SPI_SUPPORTS_CIRCULAR               TRUE

/*===========================================================================*/
/* Driver pre-compile-time configuration.                                    */
/*===========================================================================*/

#if !defined(HPM_SPI_USE_SPI0)
#define HPM_SPI_USE_SPI0                    FALSE
#endif
#if !defined(HPM_SPI_USE_SPI1)
#define HPM_SPI_USE_SPI1                    FALSE
#endif
#if !defined(HPM_SPI_USE_SPI2)
#define HPM_SPI_USE_SPI2                    FALSE
#endif
#if !defined(HPM_SPI_USE_SPI3)
#define HPM_SPI_USE_SPI3                    FALSE
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

#define spi_lld_config_fields                                               \
  uint32_t                  mode;                                               \
  uint32_t                  sclk_div;                                           \
  uint32_t                  cs2sclk;                                            \
  uint32_t                  csht;                                               \
  uint32_t                  data_len;                                           \
  bool                      lsb_first;

#define spi_lld_driver_fields                                               \
  SPI_Type                  *spi;                                               \
  uint32_t                  irq;                                                \
  uint32_t                  resource;                                           \
  uint32_t                  node;                                               \
  const uint8_t             *txbuf;                                             \
  uint8_t                   *rxbuf;                                             \
  size_t                    n;                                                  \
  size_t                    idx;                                                \
  uint32_t                  flags;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if HPM_SPI_USE_SPI0 && !defined(__DOXYGEN__)
extern SPIDriver SPID1;
#endif
#if HPM_SPI_USE_SPI1 && !defined(__DOXYGEN__)
extern SPIDriver SPID2;
#endif
#if HPM_SPI_USE_SPI2 && !defined(__DOXYGEN__)
extern SPIDriver SPID3;
#endif
#if HPM_SPI_USE_SPI3 && !defined(__DOXYGEN__)
extern SPIDriver SPID4;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void spi_lld_init(void);
  void spi_lld_start(SPIDriver *spip);
  void spi_lld_stop(SPIDriver *spip);
  void spi_lld_select(SPIDriver *spip);
  void spi_lld_unselect(SPIDriver *spip);
  void spi_lld_ignore(SPIDriver *spip, size_t n);
  void spi_lld_exchange(SPIDriver *spip, size_t n, const void *txbuf,
                        void *rxbuf);
  void spi_lld_send(SPIDriver *spip, size_t n, const void *txbuf);
  void spi_lld_receive(SPIDriver *spip, size_t n, void *rxbuf);
  void spi_lld_abort(SPIDriver *spip);
  uint16_t spi_lld_polled_exchange(SPIDriver *spip, uint16_t frame);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_SPI */

#endif /* HAL_SPI_LLD_H */

/** @} */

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
 * @file    HPM5300/EFLv1/hal_efl_lld.c
 * @brief   HPM5300 Embedded Flash subsystem low level driver source.
 * @note    The HPM5361 boot ROM exports the XPI NOR driver interface pointer
 *          at 0x2001FF14 (stock firmware 0x17F98). The stock configuration
 *          option is header 0xFCF90002, option0 6, option1 0x1000.
 *          ROM API call sites are placed in .fast (ILM) because XPI flash is
 *          reconfigured/used for commands during these calls.
 *
 * @addtogroup HAL_EFL
 * @{
 */

#include <stddef.h>
#include <string.h>

#include "hal.h"

#if (HAL_USE_EFL == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define HPM_EFL_XPI0_BASE                 0xF3000000UL
#define HPM_EFL_ROM_XPI_NOR_IF_ADDR       0x2001FF14UL
#define HPM_EFL_FLASH_BASE                0x80000000UL
#define HPM_EFL_FLASH_SIZE                (1024UL * 1024UL)
#define HPM_EFL_SECTOR_SIZE               4096UL
#define HPM_EFL_SECTOR_COUNT              (HPM_EFL_FLASH_SIZE / HPM_EFL_SECTOR_SIZE)

#define HPM_EFL_STATUS_SUCCESS            0UL
#define HPM_EFL_PROPERTY_TOTAL_SIZE       0UL
#define HPM_EFL_PROPERTY_PAGE_SIZE        1UL
#define HPM_EFL_PROPERTY_SECTOR_SIZE      2UL
#define HPM_EFL_XFER_CHANNEL_AUTO         4UL

#define HPM_EFL_RAMFUNC \
  __attribute__((section(".fast")))

/*===========================================================================*/
/* Driver local types.                                                       */
/*===========================================================================*/

typedef uint32_t hpm_efl_stat_t;

typedef struct {
  uint8_t cfg_cmd_type;
  uint8_t param_size;
} hpm_efl_mode_cfg_t;

typedef struct {
  uint32_t entry[4];
} hpm_efl_instr_seq_t;

typedef struct {
  uint32_t size_in_kbytes;
  uint16_t page_size;
  uint16_t sector_size_kbytes;
  uint16_t block_size_kbytes;
  uint8_t busy_offset;
  uint8_t busy_polarity;
  uint8_t data_pads;
  uint8_t en_ddr_mode;
  uint8_t clk_freq_for_device_cfg;
  uint8_t working_mode_por;
  uint8_t working_mode;
  uint8_t en_diff_clk;
  uint8_t data_valid_time;
  uint8_t en_half_clk_for_non_read_cmd;
  uint8_t clk_freq_for_non_read_cmd;
  uint8_t dll_dly_target;
  uint8_t io_voltage;
  uint8_t reserved0;
  uint8_t cs_hold_time;
  uint8_t cs_setup_time;
  uint8_t cs_interval;
  uint8_t en_dev_mode_cfg;
  uint32_t flash_state_ctx;
  hpm_efl_mode_cfg_t mode_cfg_list[2];
  uint32_t mode_cfg_param[2];
  uint32_t reserved1;
  hpm_efl_instr_seq_t cfg_instr_seq[2];
} hpm_efl_xpi_device_info_t;

typedef struct {
  uint32_t tag;
  uint32_t reserved0;
  uint8_t rxclk_src;
  uint8_t clk_freq;
  uint8_t drive_strength;
  uint8_t column_addr_size;
  uint8_t rxclk_src_for_init;
  uint8_t config_in_progress;
  uint8_t reserved[2];
  struct {
    uint8_t enable;
    uint8_t group;
    uint8_t reserved[2];
  } chn_info[4];
  hpm_efl_xpi_device_info_t device_info;
  hpm_efl_instr_seq_t instr_set[9];
} hpm_efl_xpi_nor_config_t;

typedef struct {
  union {
    uint32_t U;
  } header;
  union {
    uint32_t U;
  } option0;
  union {
    uint32_t U;
  } option1;
  union {
    uint32_t U;
  } option2;
} hpm_efl_xpi_nor_config_option_t;

typedef struct {
  uint32_t version;
  hpm_efl_stat_t (*get_config)(void *base,
                               hpm_efl_xpi_nor_config_t *nor_cfg,
                               hpm_efl_xpi_nor_config_option_t *cfg_option);
  hpm_efl_stat_t (*init)(void *base, hpm_efl_xpi_nor_config_t *nor_cfg);
  hpm_efl_stat_t (*enable_write)(void *base, uint32_t channel,
                                 const hpm_efl_xpi_nor_config_t *nor_cfg,
                                 uint32_t addr);
  hpm_efl_stat_t (*get_status)(void *base, uint32_t channel,
                               const hpm_efl_xpi_nor_config_t *nor_cfg,
                               uint32_t addr, uint16_t *out_status);
  hpm_efl_stat_t (*wait_busy)(void *base, uint32_t channel,
                              const hpm_efl_xpi_nor_config_t *nor_cfg,
                              uint32_t addr);
  hpm_efl_stat_t (*erase)(void *base, uint32_t channel,
                          const hpm_efl_xpi_nor_config_t *nor_cfg,
                          uint32_t start, uint32_t length);
  hpm_efl_stat_t (*erase_chip)(void *base, uint32_t channel,
                               const hpm_efl_xpi_nor_config_t *nor_cfg);
  hpm_efl_stat_t (*erase_sector)(void *base, uint32_t channel,
                                 const hpm_efl_xpi_nor_config_t *nor_cfg,
                                 uint32_t addr);
  hpm_efl_stat_t (*erase_block)(void *base, uint32_t channel,
                                const hpm_efl_xpi_nor_config_t *nor_cfg,
                                uint32_t addr);
  hpm_efl_stat_t (*program)(void *base, uint32_t channel,
                            const hpm_efl_xpi_nor_config_t *nor_cfg,
                            const uint32_t *src, uint32_t dst_addr,
                            uint32_t length);
  hpm_efl_stat_t (*read)(void *base, uint32_t channel,
                         const hpm_efl_xpi_nor_config_t *nor_cfg,
                         uint32_t *dst, uint32_t start, uint32_t length);
  hpm_efl_stat_t (*page_program_nonblocking)(
      void *base, uint32_t channel, const hpm_efl_xpi_nor_config_t *nor_cfg,
      const uint32_t *src, uint32_t dst_addr, uint32_t length);
  hpm_efl_stat_t (*erase_sector_nonblocking)(
      void *base, uint32_t channel, const hpm_efl_xpi_nor_config_t *nor_cfg,
      uint32_t addr);
  hpm_efl_stat_t (*erase_block_nonblocking)(
      void *base, uint32_t channel, const hpm_efl_xpi_nor_config_t *nor_cfg,
      uint32_t addr);
  hpm_efl_stat_t (*erase_chip_nonblocking)(
      void *base, uint32_t channel, const hpm_efl_xpi_nor_config_t *nor_cfg);
  uint32_t reserved0[3];
  hpm_efl_stat_t (*auto_config)(void *base,
                                hpm_efl_xpi_nor_config_t *nor_cfg,
                                hpm_efl_xpi_nor_config_option_t *cfg_option);
  hpm_efl_stat_t (*get_property)(void *base,
                                 hpm_efl_xpi_nor_config_t *nor_cfg,
                                 uint32_t property_id, uint32_t *value);
} hpm_efl_xpi_nor_driver_if_t;

_Static_assert(sizeof(hpm_efl_xpi_nor_config_option_t) == 16U,
               "unexpected xpi_nor_config_option size");
_Static_assert(sizeof(hpm_efl_xpi_nor_config_t) == 256U,
               "unexpected xpi_nor_config size");
_Static_assert(offsetof(hpm_efl_xpi_nor_driver_if_t, erase_sector) == 0x20U,
               "unexpected erase_sector offset");
_Static_assert(offsetof(hpm_efl_xpi_nor_driver_if_t, program) == 0x28U,
               "unexpected program offset");
_Static_assert(offsetof(hpm_efl_xpi_nor_driver_if_t, auto_config) == 0x4CU,
               "unexpected auto_config offset");
_Static_assert(offsetof(hpm_efl_xpi_nor_driver_if_t, get_property) == 0x50U,
               "unexpected get_property offset");

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   EFL1 driver identifier.
 */
EFlashDriver EFLD1;

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

static hpm_efl_xpi_nor_config_t hpm_efl_nor_config;
static const hpm_efl_xpi_nor_driver_if_t *hpm_efl_nor_if;
static bool hpm_efl_ready;

static flash_descriptor_t hpm_efl_descriptor = {
  .attributes        = FLASH_ATTR_ERASED_IS_ONE |
                       FLASH_ATTR_MEMORY_MAPPED,
  .page_size         = 4U,
  .sectors_count     = HPM_EFL_SECTOR_COUNT,
  .sectors           = NULL,
  .sectors_size      = HPM_EFL_SECTOR_SIZE,
  .address           = (uint8_t *)HPM_EFL_FLASH_BASE,
  .size              = HPM_EFL_FLASH_SIZE
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Configures XPI NOR through the boot ROM API.
 * @note    Mirrors stock firmware 0x196E6/0x17F98. Runs from ILM.
 */
HPM_EFL_RAMFUNC static void hpm_efl_configure(void) {
  hpm_efl_xpi_nor_config_option_t option;
  const hpm_efl_xpi_nor_driver_if_t *iface;
  uint32_t value;
  hpm_efl_stat_t status;

  iface = *(const hpm_efl_xpi_nor_driver_if_t * const volatile *)
            HPM_EFL_ROM_XPI_NOR_IF_ADDR;
  if (iface == NULL) {
    hpm_efl_ready = false;
    return;
  }

  option.header.U = 0xFCF90002UL;
  option.option0.U = 6UL;
  option.option1.U = 0x1000UL;
  option.option2.U = 0UL;

  status = iface->auto_config((void *)HPM_EFL_XPI0_BASE,
                              &hpm_efl_nor_config, &option);
  if (status != HPM_EFL_STATUS_SUCCESS) {
    hpm_efl_ready = false;
    return;
  }

  if ((iface->get_property((void *)HPM_EFL_XPI0_BASE, &hpm_efl_nor_config,
                           HPM_EFL_PROPERTY_SECTOR_SIZE, &value) ==
       HPM_EFL_STATUS_SUCCESS) &&
      (value > 0U) && (value <= hpm_efl_descriptor.size)) {
    hpm_efl_descriptor.sectors_size = value;
    hpm_efl_descriptor.sectors_count =
      hpm_efl_descriptor.size / value;
  }

  hpm_efl_nor_if = iface;
  hpm_efl_ready = true;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level Embedded Flash driver initialization.
 *
 * @notapi
 */
void efl_lld_init(void) {

  eflObjectInit(&EFLD1);
  hpm_efl_configure();
}

/**
 * @brief   Configures and activates the Embedded Flash peripheral.
 *
 * @param[in] eflp      pointer to a @p EFlashDriver structure
 *
 * @notapi
 */
void efl_lld_start(EFlashDriver *eflp) {

  (void)eflp;

  if (!hpm_efl_ready) {
    hpm_efl_configure();
  }
}

/**
 * @brief   Deactivates the Embedded Flash peripheral.
 *
 * @param[in] eflp      pointer to a @p EFlashDriver structure
 *
 * @notapi
 */
void efl_lld_stop(EFlashDriver *eflp) {

  (void)eflp;
}

/**
 * @brief   Gets the flash descriptor structure.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @return                          A flash device descriptor.
 *
 * @notapi
 */
const flash_descriptor_t *efl_lld_get_descriptor(void *instance) {

  (void)instance;

  return &hpm_efl_descriptor;
}

/**
 * @brief   Read operation.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @param[in] offset                flash offset
 * @param[in] n                     number of bytes to be read
 * @param[out] rp                   pointer to the data buffer
 * @return                          An error code.
 * @retval FLASH_NO_ERROR           if there is no erase operation in progress.
 * @retval FLASH_BUSY_ERASING       if an erase operation is in progress.
 * @retval FLASH_ERROR_HW_FAILURE   if flash configuration failed.
 *
 * @notapi
 */
flash_error_t efl_lld_read(void *instance, flash_offset_t offset,
                           size_t n, uint8_t *rp) {
  EFlashDriver *devp = (EFlashDriver *)instance;

  osalDbgCheck((instance != NULL) && (rp != NULL) && (n > 0U));
  osalDbgCheck((size_t)offset + n <= (size_t)hpm_efl_descriptor.size);
  osalDbgAssert((devp->state == FLASH_READY) || (devp->state == FLASH_ERASE),
                "invalid state");

  if (devp->state == FLASH_ERASE) {
    return FLASH_BUSY_ERASING;
  }

  if (!hpm_efl_ready) {
    return FLASH_ERROR_HW_FAILURE;
  }

  devp->state = FLASH_READ;
  memcpy((void *)rp, (const void *)(hpm_efl_descriptor.address + offset), n);
  devp->state = FLASH_READY;

  return FLASH_NO_ERROR;
}

/**
 * @brief   Program operation.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @param[in] offset                flash offset
 * @param[in] n                     number of bytes to be programmed
 * @param[in] pp                    pointer to the data buffer
 * @return                          An error code.
 * @retval FLASH_NO_ERROR           if programming succeeded.
 * @retval FLASH_BUSY_ERASING       if an erase operation is in progress.
 * @retval FLASH_ERROR_PROGRAM      if the program operation failed.
 * @retval FLASH_ERROR_HW_FAILURE   if flash configuration failed.
 *
 * @notapi
 */
HPM_EFL_RAMFUNC flash_error_t efl_lld_program(void *instance,
                                              flash_offset_t offset,
                                              size_t n,
                                              const uint8_t *pp) {
  EFlashDriver *devp = (EFlashDriver *)instance;
  hpm_efl_stat_t status;

  osalDbgCheck((instance != NULL) && (pp != NULL) && (n > 0U));
  osalDbgCheck((size_t)offset + n <= (size_t)hpm_efl_descriptor.size);
  osalDbgAssert((devp->state == FLASH_READY) || (devp->state == FLASH_ERASE),
                "invalid state");

  if (devp->state == FLASH_ERASE) {
    return FLASH_BUSY_ERASING;
  }
  if (!hpm_efl_ready || hpm_efl_nor_if == NULL) {
    return FLASH_ERROR_HW_FAILURE;
  }

  devp->state = FLASH_PGM;
  status = hpm_efl_nor_if->program((void *)HPM_EFL_XPI0_BASE,
                                   HPM_EFL_XFER_CHANNEL_AUTO,
                                   &hpm_efl_nor_config,
                                   (const uint32_t *)pp,
                                   (uint32_t)offset,
                                   (uint32_t)n);
  if (status == HPM_EFL_STATUS_SUCCESS) {
    __asm__ volatile ("fence.i" ::: "memory");
  }
  devp->state = FLASH_READY;

  return (status == HPM_EFL_STATUS_SUCCESS) ? FLASH_NO_ERROR :
                                              FLASH_ERROR_PROGRAM;
}

/**
 * @brief   Starts a whole-device erase operation.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @return                          An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_start_erase_all(void *instance) {

  (void)instance;

  return FLASH_ERROR_UNIMPLEMENTED;
}

/**
 * @brief   Starts a sector erase operation.
 * @note    The ROM erase_sector call is blocking, query_erase reports
 *          completion immediately.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @param[in] sector                sector to be erased
 * @return                          An error code.
 *
 * @notapi
 */
HPM_EFL_RAMFUNC flash_error_t efl_lld_start_erase_sector(
    void *instance, flash_sector_t sector) {
  EFlashDriver *devp = (EFlashDriver *)instance;
  hpm_efl_stat_t status;
  uint32_t address;

  osalDbgCheck(instance != NULL);
  osalDbgCheck(sector < hpm_efl_descriptor.sectors_count);
  osalDbgAssert((devp->state == FLASH_READY) || (devp->state == FLASH_ERASE),
                "invalid state");

  if (devp->state == FLASH_ERASE) {
    return FLASH_BUSY_ERASING;
  }
  if (!hpm_efl_ready || hpm_efl_nor_if == NULL) {
    return FLASH_ERROR_HW_FAILURE;
  }

  address = (uint32_t)(sector * hpm_efl_descriptor.sectors_size);
  devp->state = FLASH_ERASE;
  status = hpm_efl_nor_if->erase_sector((void *)HPM_EFL_XPI0_BASE,
                                        HPM_EFL_XFER_CHANNEL_AUTO,
                                        &hpm_efl_nor_config,
                                        address);
  if (status == HPM_EFL_STATUS_SUCCESS) {
    __asm__ volatile ("fence.i" ::: "memory");
    return FLASH_NO_ERROR;
  }

  devp->state = FLASH_READY;
  return FLASH_ERROR_ERASE;
}

/**
 * @brief   Queries the driver for erase operation progress.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @param[out] wait_time            recommended time in milliseconds
 * @return                          An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_query_erase(void *instance, uint32_t *wait_time) {
  EFlashDriver *devp = (EFlashDriver *)instance;

  if (devp->state == FLASH_ERASE) {
    devp->state = FLASH_READY;
    if (wait_time != NULL) {
      *wait_time = 1U;
    }
  }

  return FLASH_NO_ERROR;
}

/**
 * @brief   Returns the erase state of a sector.
 *
 * @param[in] instance              pointer to a @p EFlashDriver instance
 * @param[in] sector                sector to be verified
 * @return                          An error code.
 * @retval FLASH_NO_ERROR           if the sector is erased.
 * @retval FLASH_BUSY_ERASING       if an erase operation is in progress.
 * @retval FLASH_ERROR_VERIFY       if the verify operation failed.
 *
 * @notapi
 */
flash_error_t efl_lld_verify_erase(void *instance, flash_sector_t sector) {
  EFlashDriver *devp = (EFlashDriver *)instance;
  const uint32_t *address;
  uint32_t i;
  flash_error_t err = FLASH_NO_ERROR;

  osalDbgCheck(instance != NULL);
  osalDbgCheck(sector < hpm_efl_descriptor.sectors_count);
  osalDbgAssert((devp->state == FLASH_READY) || (devp->state == FLASH_ERASE),
                "invalid state");

  if (devp->state == FLASH_ERASE) {
    return FLASH_BUSY_ERASING;
  }

  if (!hpm_efl_ready) {
    return FLASH_ERROR_HW_FAILURE;
  }

  address = (const uint32_t *)(hpm_efl_descriptor.address +
                               (sector * hpm_efl_descriptor.sectors_size));
  devp->state = FLASH_READ;
  for (i = 0U; i < (hpm_efl_descriptor.sectors_size / sizeof(uint32_t)); i++) {
    if (address[i] != 0xFFFFFFFFU) {
      err = FLASH_ERROR_VERIFY;
      break;
    }
  }
  devp->state = FLASH_READY;

  return err;
}

#endif /* HAL_USE_EFL == TRUE */

/** @} */

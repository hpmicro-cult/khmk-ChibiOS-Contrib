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
 * @file    bootheader.h
 * @brief   HPM5300 boot header and NOR configuration option layout.
 *
 * @addtogroup HPM5300_STARTUP
 * @{
 */

#ifndef HPM5300_BOOTHEADER_H
#define HPM5300_BOOTHEADER_H

#include <stdint.h>

#define HPM_BOOTHEADER_TAG          0xBFU
#define HPM_BOOTHEADER_VERSION      0x10U

/**
 * @brief   Firmware info table entry, layout from the HPM SDK
 *          boot/hpm_bootheader.h.
 */
typedef struct {
  uint32_t offset;          /**< Offset to boot header start.            */
  uint32_t size;            /**< Firmware size in bytes.                 */
  uint32_t flags;           /**< Firmware type and hash type.            */
  uint32_t reserved0;
  uint32_t load_addr;       /**< Firmware load address.                  */
  uint32_t reserved1;
  uint32_t entry_point;     /**< Application entry point.                */
  uint32_t reserved2;
  uint8_t  hash[64];        /**< Firmware hash.                          */
  uint8_t  iv[32];          /**< Initial vector.                         */
} hpm_fw_info_table_t;

/**
 * @brief   Boot header, layout from the HPM SDK boot/hpm_bootheader.h.
 */
typedef struct {
  uint8_t  tag;             /**< Must be 0xBF.                           */
  uint8_t  version;         /**< Header version.                         */
  uint16_t length;          /**< Header length including fw_info.        */
  uint32_t flags;           /**< Signature configuration.                */
  uint16_t sw_version;      /**< Software version.                       */
  uint8_t  fuse_version;    /**< Fuse version.                           */
  uint8_t  fw_count;        /**< Number of fw_info entries.              */
  uint16_t dc_block_offset; /**< Device config block offset.             */
  uint16_t sig_block_offset;/**< Signature block offset.                 */
} hpm_boot_header_t;

#endif /* HPM5300_BOOTHEADER_H */

/** @} */

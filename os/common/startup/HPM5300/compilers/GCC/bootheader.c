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
 * @file    bootheader.c
 * @brief   HPM5300 NOR configuration option and boot header.
 *
 * @addtogroup HPM5300_STARTUP
 * @{
 */

#include "bootheader.h"

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/*
 * XPI0 NOR configuration option written at flash offset 0x400.
 * option[0] = 0xFCF90002: IO voltage 3.0-3.3V, 1st pin group, CA_CS0,
 *             drive strength value 2.
 * option[1] = 0x00000006: matches the target C3 HE 8K firmware image
 *             (SDK evk board.c uses 0x00000005 here).
 * option[2] = 0x00001000: reserved / board value from the target image.
 * option[3] = 0x00000000.
 */
#if !defined(__DOXYGEN__)
__attribute__((section(".nor_cfg_option"), used))
const uint32_t hpm_nor_cfg_option[4] = {
  0xFCF90002U, 0x00000006U, 0x00001000U, 0x00000000U
};
#endif

/* Linker-defined symbols (see HPM5300.ld). */
extern uint32_t _start[];
extern uint32_t __app_offset__[];
extern uint32_t __app_load_addr__[];
extern uint32_t __fw_size__[];

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

#if !defined(__DOXYGEN__)
__attribute__((section(".fw_info_table"), used))
const hpm_fw_info_table_t hpm_fw_info = {
  (uint32_t)__app_offset__,   /* offset: boot header -> application      */
  (uint32_t)__fw_size__,      /* size: firmware size computed by ld      */
  0U,                         /* flags                                   */
  0U,                         /* reserved0                               */
  (uint32_t)__app_load_addr__,/* load_addr                               */
  0U,                         /* reserved1                               */
  (uint32_t)_start,           /* entry_point                             */
  0U,                         /* reserved2                               */
  {0U},                       /* hash                                    */
  {0U}                        /* iv                                      */
};

__attribute__((section(".boot_header"), used))
const hpm_boot_header_t hpm_boot_header = {
  HPM_BOOTHEADER_TAG,
  HPM_BOOTHEADER_VERSION,
  sizeof(hpm_boot_header) + sizeof(hpm_fw_info),
  0U,                         /* flags                                   */
  0U,                         /* sw_version                              */
  0U,                         /* fuse_version                            */
  1U,                         /* fw_count                                */
  0U,                         /* dc_block_offset                         */
  0U                          /* sig_block_offset                        */
};
#endif

/** @} */

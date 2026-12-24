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
 * @file    USBv1/hpm_usb_regs.h
 * @brief   HPM5300 USB0 register and descriptor definitions.
 * @note    Register layout and bitfields are taken from the HPM SDK
 *          (soc/HPM5300/ip/hpm_usb_regs.h, BSD-3-Clause).
 *
 * @addtogroup USB
 * @{
 */

#ifndef HPM_USB_REGS_H
#define HPM_USB_REGS_H

#include "hpm_regs.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/* USB0 base address. */
#define HPM_USB0_BASE                       (0xF300C000UL)
#define HPM_USB0                            ((USB_Type *) HPM_USB0_BASE)

/* PHY delay loop counts, hpm_usb_drv.h. */
#define HPM_USB_PHY_INIT_DELAY_COUNT        (25U)
#define HPM_USB_PHY_DEINIT_DELAY_COUNT      (5000U)

/* USBCMD */
#define HPM_USB_USBCMD_RS                   (1UL << 0)
#define HPM_USB_USBCMD_RST                  (1UL << 1)
#define HPM_USB_USBCMD_SUTW                 (1UL << 13)
#define HPM_USB_USBCMD_ITC_MASK             (0xFFUL << 16)

/* USBSTS */
#define HPM_USB_STS_UI                      (1UL << 0)
#define HPM_USB_STS_UEI                     (1UL << 1)
#define HPM_USB_STS_PCI                     (1UL << 2)
#define HPM_USB_STS_URI                     (1UL << 6)
#define HPM_USB_STS_SRI                     (1UL << 7)
#define HPM_USB_STS_SLI                     (1UL << 8)
#define HPM_USB_STS_NAKI                    (1UL << 16)

/* USBINTR */
#define HPM_USB_USBINTR_UE                  (1UL << 0)
#define HPM_USB_USBINTR_UEE                 (1UL << 1)
#define HPM_USB_USBINTR_PCE                 (1UL << 2)
#define HPM_USB_USBINTR_URE                 (1UL << 6)
#define HPM_USB_USBINTR_SRE                 (1UL << 7)
#define HPM_USB_USBINTR_SLE                 (1UL << 8)

/* DEVICEADDR */
#define HPM_USB_DEVICEADDR_USBADR_MASK      (0x7FUL << 25)
#define HPM_USB_DEVICEADDR_USBADRA          (1UL << 24)

/* ENDPTLISTADDR */
#define HPM_USB_ENDPTLISTADDR_EPBASE_MASK   (0xFFFFF800UL)

/* USBMODE */
#define HPM_USB_USBMODE_CM_MASK             (3UL << 0)
#define HPM_USB_USBMODE_CM_DEVICE           (2UL << 0)
#define HPM_USB_USBMODE_ES                  (1UL << 2)
#define HPM_USB_USBMODE_SLOM                (1UL << 3)

/* PORTSC1 */
#define HPM_USB_PORTSC1_CCS                 (1UL << 0)
#define HPM_USB_PORTSC1_FPR                 (1UL << 6)
#define HPM_USB_PORTSC1_SUSP                (1UL << 7)
#define HPM_USB_PORTSC1_PR                  (1UL << 8)
#define HPM_USB_PORTSC1_PFSC                (1UL << 24)
#define HPM_USB_PORTSC1_PTW                 (1UL << 28)
#define HPM_USB_PORTSC1_STS                 (1UL << 29)

/* OTGSC */
#define HPM_USB_OTGSC_VD                    (1UL << 0)

/* ENDPTCTRL, direction fields shifted by 16 for IN. */
#define HPM_USB_EPCTRL_STALL                (1UL << 0)
#define HPM_USB_EPCTRL_TYPE_MASK            (3UL << 2)
#define HPM_USB_EPCTRL_TYPE_BULK            (2UL << 2)
#define HPM_USB_EPCTRL_TOGGLE_INHIBIT       (1UL << 5)
#define HPM_USB_EPCTRL_TOGGLE_RESET         (1UL << 6)
#define HPM_USB_EPCTRL_ENABLE               (1UL << 7)
#define HPM_USB_EPCTRL_RXT_BULK             (2UL << 2)
#define HPM_USB_EPCTRL_TXT_BULK             (2UL << 18)

/* OTG_CTRL0 */
#define HPM_USB_OTG_CTRL0_UTMI_RESET_SW     (1UL << 11)
#define HPM_USB_OTG_CTRL0_UTMI_SUSPENDM_SW  (1UL << 12)
#define HPM_USB_OTG_CTRL0_WKDPDMCHG_EN      (1UL << 25)

/* PHY_CTRL0 */
#define HPM_USB_PHY_CTRL0_PULLDOWN_MASK     (0x001000E0UL)
#define HPM_USB_PHY_CTRL0_SUSPENDM_ENJ      (1UL << 11)

/* PHY_CTRL1 */
#define HPM_USB_PHY_CTRL1_OTG_SUSPENDM      (1UL << 1)
#define HPM_USB_PHY_CTRL1_CFG_RST_N         (1UL << 20)

/* PHY_STATUS / TOP_STATUS */
#define HPM_USB_PHY_STATUS_UTMI_CLK_VALID   (1UL << 31)
#define HPM_USB_TOP_STATUS_WAKEUP_INT       (1UL << 31)

/* dTD token bits. */
#define HPM_USB_QTD_TOKEN_XACT_ERR          (1UL << 3)
#define HPM_USB_QTD_TOKEN_BUFFER_ERR        (1UL << 5)
#define HPM_USB_QTD_TOKEN_HALTED            (1UL << 6)
#define HPM_USB_QTD_TOKEN_ACTIVE            (1UL << 7)
#define HPM_USB_QTD_TOKEN_IOC               (1UL << 15)
#define HPM_USB_QTD_TOKEN_TOTAL_BYTES_MASK  (0x7FFFUL << 16)
#define HPM_USB_QTD_NEXT_INVALID            (1UL)

/* dQH word0 bits. */
#define HPM_USB_QHD_INT_ON_SETUP            (1UL << 15)
#define HPM_USB_QHD_MAX_PACKET_MASK         (0x7FFUL)
#define HPM_USB_QHD_ZLT                     (1UL << 29)
#define HPM_USB_QHD_ISO_MULT_SHIFT          (30U)

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   USB controller registers (ChipIdea/EHCI style device core).
 */
typedef struct {
  __R  uint8_t  RESERVED0[128];
  __RW uint32_t GPTIMER0LD;
  __RW uint32_t GPTIMER0CTRL;
  __RW uint32_t GPTIMER1LD;
  __RW uint32_t GPTIMER1CTRL;
  __RW uint32_t SBUSCFG;
  __R  uint8_t  RESERVED1[172];
  __RW uint32_t USBCMD;
  __RW uint32_t USBSTS;
  __RW uint32_t USBINTR;
  __RW uint32_t FRINDEX;
  __R  uint8_t  RESERVED2[4];
  __RW uint32_t DEVICEADDR;
  __RW uint32_t ENDPTLISTADDR;
  __R  uint8_t  RESERVED3[4];
  __RW uint32_t BURSTSIZE;
  __RW uint32_t TXFILLTUNING;
  __R  uint8_t  RESERVED4[16];
  __RW uint32_t ENDPTNAK;
  __RW uint32_t ENDPTNAKEN;
  __R  uint8_t  RESERVED5[4];
  __RW uint32_t PORTSC1;
  __R  uint8_t  RESERVED6[28];
  __RW uint32_t OTGSC;
  __RW uint32_t USBMODE;
  __RW uint32_t ENDPTSETUPSTAT;
  __RW uint32_t ENDPTPRIME;
  __RW uint32_t ENDPTFLUSH;
  __R  uint32_t ENDPTSTAT;
  __RW uint32_t ENDPTCOMPLETE;
  __RW uint32_t ENDPTCTRL[16];
  __RW uint32_t OTG_CTRL0;
  __R  uint8_t  RESERVED7[12];
  __RW uint32_t PHY_CTRL0;
  __RW uint32_t PHY_CTRL1;
  __R  uint8_t  RESERVED8[8];
  __R  uint32_t TOP_STATUS;
  __RW uint32_t PHY_STATUS;
} USB_Type;

/**
 * @brief   Queue transfer descriptor (dTD).
 */
typedef struct {
  __RW uint32_t next;
  __RW uint32_t token;
  __RW uint32_t buffer[5];
  __RW uint16_t expected_bytes;
  __RW uint8_t  in_use;
  __RW uint8_t  reserved;
} hpm_usb_qtd_t;

/**
 * @brief   Queue head descriptor (dQH).
 */
typedef struct {
  __RW uint32_t  word0;
  __RW uint32_t  qtd_addr;
  hpm_usb_qtd_t  qtd_overlay;
  __RW uint32_t  setup_request[2];
  __RW uint32_t  attached_buffer;
  __RW uint32_t  attached_qtd;
  __RW uint32_t  reserved[2];
} hpm_usb_qhd_t;

#endif /* HPM_USB_REGS_H */

/** @} */

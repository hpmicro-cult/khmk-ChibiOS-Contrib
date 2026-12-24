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
 * @file    USBv1/hal_usb_lld.c
 * @brief   HPM5300 USB subsystem low level driver code.
 * @note    Controller and PHY sequences follow the HPM SDK (hpm_usb_drv.c,
 *          hpm_usb_device.c). The dQH/dTD list layout and endpoint indexing
 *          follow the SDK device stack and TinyUSB dcd_hpm.c.
 *
 * @addtogroup USB
 * @{
 */

#include <string.h>

#include "hal.h"

#if HAL_USE_USB || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Number of queue heads, one per endpoint direction (16 endpoints). */
#define HPM_USB_NUM_QHD                     (32U)

/* Number of dTDs reserved per endpoint direction. */
#define HPM_USB_QTD_COUNT_EACH_ENDPOINT     (8U)

/* Maximum bytes described by a single dTD and chain. */
#define HPM_USB_QTD_MAX_TRANSFER            (0x4000U)
#define HPM_USB_QTD_MAX_XFER                (HPM_USB_QTD_COUNT_EACH_ENDPOINT * \
                                             HPM_USB_QTD_MAX_TRANSFER)

/* EP0 setup status wait timeout, hpm_usb_device.c. */
#define HPM_USB_EP0_SETUP_TIMEOUT           (1000U)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   USB driver identifier.
 */
#if HPM_USB_USE_USB0 || defined(__DOXYGEN__)
USBDriver USBD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Queue head and transfer descriptor memory.
 * @note    ENDPTLISTADDR requires 2KB alignment of the dQH array.
 */
static struct {
  hpm_usb_qhd_t qhd[HPM_USB_NUM_QHD];
  hpm_usb_qtd_t qtd[HPM_USB_NUM_QHD * HPM_USB_QTD_COUNT_EACH_ENDPOINT];
} dcd_data __attribute__((aligned(2048)));

static uint8_t ep0setup[8];
static USBInEndpointState ep0in;
static USBOutEndpointState ep0out;

static const USBEndpointConfig ep0config = {
  .ep_mode      = USB_EP_MODE_TYPE_CTRL,
  .setup_cb     = _usb_ep0setup,
  .in_cb        = _usb_ep0in,
  .out_cb       = _usb_ep0out,
  .in_maxsize   = 64U,
  .out_maxsize  = 64U,
  .in_state     = &ep0in,
  .out_state    = &ep0out,
  .ep_buffers   = 1U,
  .setup_buf    = ep0setup
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Enables the USB0 clock resource.
 */
static void hpm_usb_clock_enable(void) {
  uint32_t resource = HPM_CLOCK_RESOURCE_USB0;
  uint32_t index = (resource - 256U) >> 5U;
  uint32_t bit = (resource - 256U) & 31U;

  HPM_SYSCTL->GROUP0[index].VALUE |= (1UL << bit);
  while ((HPM_SYSCTL->RESOURCE[resource] & 0x40000000UL) != 0U) {
  }
}

/**
 * @brief   De-initializes the USB PHY, usb_phy_deinit() in hpm_usb_drv.c.
 */
static void hpm_usb_phy_deinit(void) {
  volatile uint32_t i;

  HPM_USB0->PHY_CTRL1 &= ~HPM_USB_PHY_CTRL1_OTG_SUSPENDM;
  HPM_USB0->PHY_CTRL1 &= ~HPM_USB_PHY_CTRL1_CFG_RST_N;
  HPM_USB0->OTG_CTRL0 |= HPM_USB_OTG_CTRL0_UTMI_RESET_SW;
  for (i = 0U; i < HPM_USB_PHY_INIT_DELAY_COUNT; i++) {
    (void)HPM_USB0->PHY_CTRL1;
  }
  HPM_USB0->OTG_CTRL0 &= ~HPM_USB_OTG_CTRL0_UTMI_SUSPENDM_SW;
  while ((HPM_USB0->OTG_CTRL0 & HPM_USB_OTG_CTRL0_UTMI_RESET_SW) == 0U) {
  }
  for (i = 0U; i < HPM_USB_PHY_DEINIT_DELAY_COUNT; i++) {
    (void)HPM_USB0->PHY_CTRL1;
  }
}

/**
 * @brief   Initializes the USB PHY, usb_phy_init() in hpm_usb_drv.c.
 */
static void hpm_usb_phy_init(void) {
  volatile uint32_t i;

  hpm_usb_phy_deinit();

  HPM_USB0->PHY_CTRL0 &= ~HPM_USB_PHY_CTRL0_PULLDOWN_MASK;
  HPM_USB0->OTG_CTRL0 |= HPM_USB_OTG_CTRL0_UTMI_SUSPENDM_SW;
  for (i = 0U; i < HPM_USB_PHY_INIT_DELAY_COUNT; i++) {
    (void)HPM_USB0->PHY_CTRL1;
  }
  HPM_USB0->OTG_CTRL0 &= ~HPM_USB_OTG_CTRL0_UTMI_RESET_SW;
  HPM_USB0->OTG_CTRL0 &= ~HPM_USB_OTG_CTRL0_WKDPDMCHG_EN;

  HPM_USB0->PHY_STATUS |= HPM_USB_PHY_STATUS_UTMI_CLK_VALID;
  while ((HPM_USB0->PHY_STATUS & HPM_USB_PHY_STATUS_UTMI_CLK_VALID) == 0U) {
  }

  HPM_USB0->PHY_CTRL0 |= HPM_USB_PHY_CTRL0_SUSPENDM_ENJ;
  HPM_USB0->PHY_CTRL1 |= HPM_USB_PHY_CTRL1_CFG_RST_N;
}

/**
 * @brief   Initializes a queue head or clears it.
 *
 * @param[in] ep_idx    endpoint direction index (2 * ep + dir)
 * @param[in] maxsize   endpoint max packet size
 * @param[in] xfer      endpoint transfer type
 */
static void hpm_usb_init_qhd(uint32_t ep_idx, uint16_t maxsize,
                             uint32_t xfer) {
  hpm_usb_qhd_t *qhd = &dcd_data.qhd[ep_idx];
  uint32_t word0;

  memset(qhd, 0, sizeof(*qhd));

  word0 = HPM_USB_QHD_ZLT |
          ((uint32_t)maxsize & HPM_USB_QHD_MAX_PACKET_MASK) << 16U;
  if (ep_idx == 0U) {
    word0 |= HPM_USB_QHD_INT_ON_SETUP;
  }
  if (xfer == 1U) {
    word0 |= (((((uint32_t)maxsize >> 11U) & 3UL) + 1UL) <<
              HPM_USB_QHD_ISO_MULT_SHIFT);
  }
  qhd->word0 = word0;
  qhd->qtd_overlay.next = HPM_USB_QTD_NEXT_INVALID;
}

/**
 * @brief   Initializes a queue transfer descriptor.
 *
 * @param[in] qtd       descriptor to initialize
 * @param[in] buf       data buffer or @p NULL
 * @param[in] n         transfer size
 * @param[in] ioc       last descriptor of the transfer
 */
static void hpm_usb_qtd_init(hpm_usb_qtd_t *qtd, const uint8_t *buf,
                             uint16_t n, bool ioc) {
  uint32_t page;
  uint32_t i;

  memset(qtd, 0, sizeof(*qtd));
  qtd->next = HPM_USB_QTD_NEXT_INVALID;
  qtd->token = HPM_USB_QTD_TOKEN_ACTIVE | ((uint32_t)n << 16U) |
               (ioc ? HPM_USB_QTD_TOKEN_IOC : 0U);
  qtd->expected_bytes = n;

  if (buf != NULL) {
    qtd->buffer[0] = (uint32_t)(uintptr_t)buf;
    page = qtd->buffer[0] & 0xFFFFF000UL;
    for (i = 1U; i < 5U; i++) {
      page += 0x1000UL;
      qtd->buffer[i] = page;
    }
  }
}

/**
 * @brief   Builds and primes a dTD chain on an endpoint direction.
 *
 * @param[in] ep        endpoint number
 * @param[in] dir       0 = OUT, 1 = IN
 * @param[in] buf       data buffer or @p NULL
 * @param[in] n         transfer size
 * @return              The operation status.
 */
static bool hpm_usb_start_transfer(usbep_t ep, uint32_t dir,
                                   const uint8_t *buf, size_t n) {
  uint32_t ep_idx = (uint32_t)ep * 2U + dir;
  hpm_usb_qhd_t *qhd = &dcd_data.qhd[ep_idx];
  hpm_usb_qtd_t *first = NULL;
  hpm_usb_qtd_t *prev = NULL;
  const uint8_t *data = buf;
  size_t remaining = n;
  uint32_t i = 0U;

  osalDbgAssert(n <= HPM_USB_QTD_MAX_XFER, "transfer too large");
  if (n > HPM_USB_QTD_MAX_XFER) {
    return false;
  }

  if (ep == 0U) {
    uint32_t timeout = HPM_USB_EP0_SETUP_TIMEOUT;

    while (((HPM_USB0->ENDPTSETUPSTAT & 1UL) != 0U) && (timeout > 0U)) {
      timeout--;
    }
    if (timeout == 0U) {
      return false;
    }
  }

  do {
    hpm_usb_qtd_t *qtd =
      &dcd_data.qtd[ep_idx * HPM_USB_QTD_COUNT_EACH_ENDPOINT + i];
    uint16_t chunk;

    if (remaining > HPM_USB_QTD_MAX_TRANSFER) {
      chunk = (uint16_t)HPM_USB_QTD_MAX_TRANSFER;
      remaining -= HPM_USB_QTD_MAX_TRANSFER;
    }
    else {
      chunk = (uint16_t)remaining;
      remaining = 0U;
    }

    hpm_usb_qtd_init(qtd, data, chunk, remaining == 0U);
    if (data != NULL) {
      data += chunk;
    }

    if (prev != NULL) {
      prev->next = (uint32_t)(uintptr_t)qtd;
    }
    else {
      first = qtd;
    }
    prev = qtd;
    i++;
  } while (remaining > 0U);

  qhd->attached_buffer = (uint32_t)(uintptr_t)buf;
  qhd->attached_qtd = (uint32_t)(uintptr_t)first;
  qhd->qtd_overlay.next = (uint32_t)(uintptr_t)first;

  HPM_USB0->ENDPTPRIME = 1UL << ((uint32_t)ep + ((dir != 0U) ? 16U : 0U));

  return true;
}

/**
 * @brief   Serves endpoint completion and setup events.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 */
static void hpm_usb_serve_endpoints(USBDriver *usbp) {
  uint32_t edpt_complete = HPM_USB0->ENDPTCOMPLETE;
  uint32_t ep_idx;

  if (edpt_complete != 0U) {
    HPM_USB0->ENDPTCOMPLETE = edpt_complete;
  }

  for (ep_idx = 0U; ep_idx < HPM_USB_NUM_QHD; ep_idx++) {
    uint32_t bit = 1UL << (ep_idx / 2U +
                           (((ep_idx & 1U) != 0U) ? 16U : 0U));
    hpm_usb_qhd_t *qhd;
    hpm_usb_qtd_t *qtd;
    size_t bytes = 0U;
    bool active = false;

    if ((edpt_complete & bit) == 0U) {
      continue;
    }

    qhd = &dcd_data.qhd[ep_idx];
    qtd = (hpm_usb_qtd_t *)(uintptr_t)qhd->attached_qtd;
    if (qtd == NULL) {
      continue;
    }

    while (true) {
      uint32_t token = qtd->token;

      if ((token & HPM_USB_QTD_TOKEN_HALTED) != 0U) {
        break;
      }
      if ((token & (HPM_USB_QTD_TOKEN_XACT_ERR |
                    HPM_USB_QTD_TOKEN_BUFFER_ERR)) != 0U) {
        break;
      }
      if ((token & HPM_USB_QTD_TOKEN_ACTIVE) != 0U) {
        active = true;
        break;
      }

      bytes += (size_t)qtd->expected_bytes -
               (size_t)((token & HPM_USB_QTD_TOKEN_TOTAL_BYTES_MASK) >> 16U);
      qtd->in_use = 0U;

      if (qtd->next == HPM_USB_QTD_NEXT_INVALID) {
        break;
      }
      qtd = (hpm_usb_qtd_t *)(uintptr_t)qtd->next;
    }

    if (!active) {
      usbep_t ep = (usbep_t)(ep_idx / 2U);
      const USBEndpointConfig *epcp = usbp->epc[ep];

      if (epcp == NULL) {
        continue;
      }
      if ((ep_idx & 1U) != 0U) {
        if (epcp->in_state != NULL) {
          epcp->in_state->txcnt += bytes;
          _usb_isr_invoke_in_cb(usbp, ep);
        }
      }
      else {
        if (epcp->out_state != NULL) {
          epcp->out_state->rxcnt += bytes;
          _usb_isr_invoke_out_cb(usbp, ep);
        }
      }
    }
  }

  {
    uint32_t edpt_setup = HPM_USB0->ENDPTSETUPSTAT;

    if (edpt_setup != 0U) {
      HPM_USB0->ENDPTSETUPSTAT = edpt_setup;
      _usb_isr_invoke_setup_cb(usbp, 0);
    }
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/**
 * @brief   USB0 interrupt handler.
 *
 * @isr
 */
PORT_IRQ_HANDLER(default_isr_51) {
  USBDriver *usbp = &USBD1;
  uint32_t int_status;

  int_status = HPM_USB0->USBSTS & HPM_USB0->USBINTR;
  HPM_USB0->USBSTS = int_status;

  /* Bus reset. */
  if ((int_status & HPM_USB_STS_URI) != 0U) {
    _usb_reset(usbp);
  }
  else {
    /* Suspend and wakeup. */
    if ((int_status & HPM_USB_STS_SLI) != 0U) {
      if ((HPM_USB0->PORTSC1 & HPM_USB_PORTSC1_SUSP) != 0U) {
        _usb_suspend(usbp);
      }
      else {
        _usb_wakeup(usbp);
      }
    }

    if ((int_status & HPM_USB_STS_PCI) != 0U) {
      if ((HPM_USB0->PORTSC1 & HPM_USB_PORTSC1_SUSP) == 0U) {
        _usb_wakeup(usbp);
      }
    }

    if ((int_status & HPM_USB_STS_SRI) != 0U) {
      _usb_isr_invoke_sof_cb(usbp);
    }

    if ((int_status & HPM_USB_STS_UI) != 0U) {
      hpm_usb_serve_endpoints(usbp);
    }
  }

  /* USB error (UEI) and NAK (NAKI) have no ChibiOS event, status was
     already cleared above. */

  PORT_IRQ_EPILOGUE();
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level USB driver initialization.
 *
 * @notapi
 */
void usb_lld_init(void) {

  usbObjectInit(&USBD1);
}

/**
 * @brief   Configures and activates the USB peripheral.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_start(USBDriver *usbp) {

  if (usbp->state == USB_STOP) {
    uint32_t intr;

    hpm_usb_clock_enable();
    hpm_usb_phy_init();

    /* Controller reset, usb_dcd_init() in hpm_usb_drv.c. */
    HPM_USB0->USBINTR = 0U;
    HPM_USB0->USBCMD &= ~HPM_USB_USBCMD_RS;
    HPM_USB0->USBCMD |= HPM_USB_USBCMD_RST;
    while ((HPM_USB0->USBCMD & HPM_USB_USBCMD_RST) != 0U) {
    }

    HPM_USB0->USBMODE = (HPM_USB0->USBMODE & ~HPM_USB_USBMODE_CM_MASK) |
                        HPM_USB_USBMODE_CM_DEVICE;
    HPM_USB0->USBMODE |= HPM_USB_USBMODE_SLOM;
    HPM_USB0->USBMODE &= ~HPM_USB_USBMODE_ES;

    HPM_USB0->PORTSC1 &= ~HPM_USB_PORTSC1_STS;
    HPM_USB0->PORTSC1 &= ~HPM_USB_PORTSC1_PTW;
    HPM_USB0->USBCMD &= ~HPM_USB_USBCMD_ITC_MASK;
    HPM_USB0->OTGSC |= HPM_USB_OTGSC_VD;

    memset(&dcd_data, 0, sizeof(dcd_data));
    HPM_USB0->ENDPTLISTADDR = (uint32_t)(uintptr_t)&dcd_data.qhd[0];

    {
      uint32_t sts = HPM_USB0->USBSTS;
      HPM_USB0->USBSTS = sts;
    }

    intr = HPM_USB_USBINTR_UE | HPM_USB_USBINTR_UEE |
           HPM_USB_USBINTR_PCE | HPM_USB_USBINTR_URE |
           HPM_USB_USBINTR_SLE;
    if (usbp->config->sof_cb != NULL) {
      intr |= HPM_USB_USBINTR_SRE;
    }
    HPM_USB0->USBINTR = intr;

    hal_lld_plic_enable_irq_with_priority(HPM_IRQ_USB0, 1U);

    usb_lld_reset(usbp);
  }
}

/**
 * @brief   Deactivates the USB peripheral.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_stop(USBDriver *usbp) {
  uint32_t sts;

  (void)usbp;

  HPM_USB0->USBINTR = 0U;
  HPM_USB0->USBCMD &= ~HPM_USB_USBCMD_RS;
  HPM_USB0->USBCMD |= HPM_USB_USBCMD_RST;
  while ((HPM_USB0->USBCMD & HPM_USB_USBCMD_RST) != 0U) {
  }

  HPM_USB0->ENDPTLISTADDR = 0U;
  sts = HPM_USB0->USBSTS;
  HPM_USB0->USBSTS = sts;

  hal_lld_plic_disable_irq(HPM_IRQ_USB0);
  hpm_usb_phy_deinit();
}

/**
 * @brief   USB low level reset routine.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_reset(USBDriver *usbp) {
  uint32_t i;
  uint32_t reg;

  /* usb_dcd_bus_reset() in hpm_usb_drv.c. */
  for (i = 1U; i < 16U; i++) {
    HPM_USB0->ENDPTCTRL[i] = HPM_USB_EPCTRL_TXT_BULK |
                             HPM_USB_EPCTRL_RXT_BULK;
  }

  reg = HPM_USB0->ENDPTNAK;
  HPM_USB0->ENDPTNAK = reg;
  HPM_USB0->ENDPTNAKEN = 0U;
  reg = HPM_USB0->USBSTS;
  HPM_USB0->USBSTS = reg;
  reg = HPM_USB0->ENDPTSETUPSTAT;
  HPM_USB0->ENDPTSETUPSTAT = reg;
  reg = HPM_USB0->ENDPTCOMPLETE;
  HPM_USB0->ENDPTCOMPLETE = reg;

  while (HPM_USB0->ENDPTPRIME != 0U) {
  }
  HPM_USB0->ENDPTFLUSH = 0xFFFFFFFFUL;
  while (HPM_USB0->ENDPTFLUSH != 0U) {
  }

  memset(&dcd_data, 0, sizeof(dcd_data));

  /* EP0 initialization. */
  usbp->epc[0] = &ep0config;
  usb_lld_init_endpoint(usbp, 0U);
}

/**
 * @brief   Sets the USB address.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_set_address(USBDriver *usbp) {

  HPM_USB0->DEVICEADDR = (((uint32_t)usbp->address << 25U) &
                          HPM_USB_DEVICEADDR_USBADR_MASK) |
                         HPM_USB_DEVICEADDR_USBADRA;
}

/**
 * @brief   Enables an endpoint.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_init_endpoint(USBDriver *usbp, usbep_t ep) {
  const USBEndpointConfig *epcp = usbp->epc[ep];
  uint32_t xfer = epcp->ep_mode & USB_EP_MODE_TYPE;
  uint32_t dir;

  osalDbgAssert(epcp != NULL, "invalid endpoint config");
  osalDbgAssert(ep <= USB_MAX_ENDPOINTS, "invalid endpoint");

  for (dir = 0U; dir < 2U; dir++) {
    uint32_t ep_idx = (uint32_t)ep * 2U + dir;
    bool used = (dir != 0U) ? (epcp->in_state != NULL) :
                              (epcp->out_state != NULL);
    uint16_t maxsize = (dir != 0U) ? epcp->in_maxsize : epcp->out_maxsize;
    uint32_t shift = (dir != 0U) ? 16U : 0U;
    uint32_t ctrl;

    if (!used) {
      continue;
    }

    hpm_usb_init_qhd(ep_idx, maxsize, xfer);

    ctrl = HPM_USB0->ENDPTCTRL[ep];
    ctrl &= ~(HPM_USB_EPCTRL_TYPE_MASK << shift);
    ctrl |= ((xfer << 2U) | HPM_USB_EPCTRL_ENABLE |
             HPM_USB_EPCTRL_TOGGLE_RESET) << shift;
    HPM_USB0->ENDPTCTRL[ep] = ctrl;
  }
}

/**
 * @brief   Disables all the active endpoints except the endpoint zero.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_disable_endpoints(USBDriver *usbp) {
  uint32_t ep;

  (void)usbp;

  for (ep = 1U; ep < 16U; ep++) {
    uint32_t dir;

    for (dir = 0U; dir < 2U; dir++) {
      uint32_t primebit = 1UL << (ep + ((dir != 0U) ? 16U : 0U));
      uint32_t shift = (dir != 0U) ? 16U : 0U;
      uint32_t ctrl;

      /* usb_dcd_edpt_close() in hpm_usb_drv.c. */
      do {
        HPM_USB0->ENDPTFLUSH |= primebit;
        while ((HPM_USB0->ENDPTFLUSH & primebit) != 0U) {
        }
      } while ((HPM_USB0->ENDPTSTAT & primebit) != 0U);

      ctrl = HPM_USB0->ENDPTCTRL[ep];
      ctrl &= ~((HPM_USB_EPCTRL_TYPE_MASK | HPM_USB_EPCTRL_ENABLE |
                 HPM_USB_EPCTRL_STALL) << shift);
      ctrl |= HPM_USB_EPCTRL_TYPE_BULK << shift;
      HPM_USB0->ENDPTCTRL[ep] = ctrl;

      memset(&dcd_data.qhd[ep * 2U + dir], 0, sizeof(dcd_data.qhd[0]));
    }
  }

  HPM_USB0->ENDPTCOMPLETE = HPM_USB0->ENDPTCOMPLETE;
}

/**
 * @brief   Returns the status of an IN endpoint.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 * @return              The endpoint status.
 *
 * @notapi
 */
usbepstatus_t usb_lld_get_status_in(USBDriver *usbp, usbep_t ep) {
  uint32_t ctrl;

  (void)usbp;

  if (ep > USB_MAX_ENDPOINTS) {
    return EP_STATUS_DISABLED;
  }

  ctrl = HPM_USB0->ENDPTCTRL[ep] >> 16U;
  if ((ctrl & HPM_USB_EPCTRL_ENABLE) == 0U) {
    return EP_STATUS_DISABLED;
  }
  if ((ctrl & HPM_USB_EPCTRL_STALL) != 0U) {
    return EP_STATUS_STALLED;
  }
  return EP_STATUS_ACTIVE;
}

/**
 * @brief   Returns the status of an OUT endpoint.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 * @return              The endpoint status.
 *
 * @notapi
 */
usbepstatus_t usb_lld_get_status_out(USBDriver *usbp, usbep_t ep) {
  uint32_t ctrl;

  (void)usbp;

  if (ep > USB_MAX_ENDPOINTS) {
    return EP_STATUS_DISABLED;
  }

  ctrl = HPM_USB0->ENDPTCTRL[ep];
  if ((ctrl & HPM_USB_EPCTRL_ENABLE) == 0U) {
    return EP_STATUS_DISABLED;
  }
  if ((ctrl & HPM_USB_EPCTRL_STALL) != 0U) {
    return EP_STATUS_STALLED;
  }
  return EP_STATUS_ACTIVE;
}

/**
 * @brief   Reads a setup packet from the dedicated buffer.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 * @param[out] buf      buffer where to copy the packet data
 *
 * @notapi
 */
void usb_lld_read_setup(USBDriver *usbp, usbep_t ep, uint8_t *buf) {
  hpm_usb_qhd_t *qhd = &dcd_data.qhd[0];
  uint32_t w0;
  uint32_t w1;
  uint32_t reg;

  (void)usbp;
  osalDbgAssert(ep == 0U, "invalid endpoint");

  /* Setup tripwire, TinyUSB dcd_hpm.c. */
  do {
    HPM_USB0->USBCMD = (HPM_USB0->USBCMD & ~HPM_USB_USBCMD_SUTW) |
                       HPM_USB_USBCMD_SUTW;
    w0 = qhd->setup_request[0];
    w1 = qhd->setup_request[1];
  } while ((HPM_USB0->USBCMD & HPM_USB_USBCMD_SUTW) == 0U);

  reg = HPM_USB0->USBCMD;
  HPM_USB0->USBCMD = reg & ~HPM_USB_USBCMD_SUTW;

  buf[0] = (uint8_t)w0;
  buf[1] = (uint8_t)(w0 >> 8U);
  buf[2] = (uint8_t)(w0 >> 16U);
  buf[3] = (uint8_t)(w0 >> 24U);
  buf[4] = (uint8_t)w1;
  buf[5] = (uint8_t)(w1 >> 8U);
  buf[6] = (uint8_t)(w1 >> 16U);
  buf[7] = (uint8_t)(w1 >> 24U);
}

/**
 * @brief   Starts a receive operation on an OUT endpoint.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_start_out(USBDriver *usbp, usbep_t ep) {
  USBOutEndpointState *osp = usbp->epc[ep]->out_state;

  if (osp == NULL) {
    return;
  }

  if (osp->rxsize == 0U) {
    osp->rxpkts = 1U;
  }
  else {
    osp->rxpkts = (uint16_t)((osp->rxsize + usbp->epc[ep]->out_maxsize - 1U) /
                             usbp->epc[ep]->out_maxsize);
  }

  (void)hpm_usb_start_transfer(ep, 0U, osp->rxbuf, osp->rxsize);
}

/**
 * @brief   Starts a transmit operation on an IN endpoint.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_start_in(USBDriver *usbp, usbep_t ep) {
  USBInEndpointState *isp = usbp->epc[ep]->in_state;

  if (isp == NULL) {
    return;
  }

  (void)hpm_usb_start_transfer(ep, 1U, isp->txbuf, isp->txsize);
}

/**
 * @brief   Brings an OUT endpoint in the stalled state.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_stall_out(USBDriver *usbp, usbep_t ep) {

  (void)usbp;

  HPM_USB0->ENDPTCTRL[ep] |= HPM_USB_EPCTRL_STALL;
}

/**
 * @brief   Brings an IN endpoint in the stalled state.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_stall_in(USBDriver *usbp, usbep_t ep) {

  (void)usbp;

  HPM_USB0->ENDPTCTRL[ep] |= HPM_USB_EPCTRL_STALL << 16U;
}

/**
 * @brief   Brings an OUT endpoint in the active state.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_clear_out(USBDriver *usbp, usbep_t ep) {
  uint32_t ctrl;

  (void)usbp;

  /* usb_dcd_edpt_clear_stall() in hpm_usb_drv.c. */
  ctrl = HPM_USB0->ENDPTCTRL[ep];
  ctrl |= HPM_USB_EPCTRL_TOGGLE_RESET;
  ctrl &= ~HPM_USB_EPCTRL_STALL;
  HPM_USB0->ENDPTCTRL[ep] = ctrl;
}

/**
 * @brief   Brings an IN endpoint in the active state.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_clear_in(USBDriver *usbp, usbep_t ep) {
  uint32_t ctrl;

  (void)usbp;

  /* usb_dcd_edpt_clear_stall() in hpm_usb_drv.c. */
  ctrl = HPM_USB0->ENDPTCTRL[ep];
  ctrl |= HPM_USB_EPCTRL_TOGGLE_RESET << 16U;
  ctrl &= ~(HPM_USB_EPCTRL_STALL << 16U);
  HPM_USB0->ENDPTCTRL[ep] = ctrl;
}

/**
 * @brief   Connects the USB device.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_connect_bus(USBDriver *usbp) {

  (void)usbp;

  HPM_USB0->USBCMD |= HPM_USB_USBCMD_RS;
}

/**
 * @brief   Disconnects the USB device.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_disconnect_bus(USBDriver *usbp) {

  /*
   * Called before usb_lld_start() by the standard ChibiOS init sequence
   * (usbDisconnectBus() right after sduStart()); the USB0 clock is still
   * gated at that point, so touching the registers would fault/hang.
   */
  if (usbp->state == USB_STOP) {
    return;
  }

  /* usb_dcd_disconnect() in hpm_usb_drv.c. */
  HPM_USB0->USBCMD &= ~HPM_USB_USBCMD_RS;
  HPM_USB0->USBCMD |= HPM_USB_USBCMD_RS;
  HPM_USB0->USBSTS |= HPM_USB_STS_SRI;
  while ((HPM_USB0->USBSTS & HPM_USB_STS_SRI) == 0U) {
  }
  HPM_USB0->USBCMD &= ~HPM_USB_USBCMD_RS;
}

/**
 * @brief   Starts the host wakeup procedure.
 *
 * @param[in] usbp      pointer to the @p USBDriver object
 *
 * @notapi
 */
void usb_lld_wakeup_host(USBDriver *usbp) {

  (void)usbp;

  HPM_USB0->PORTSC1 |= HPM_USB_PORTSC1_FPR;
  while ((HPM_USB0->PORTSC1 & HPM_USB_PORTSC1_FPR) != 0U) {
  }
}

#endif /* HAL_USE_USB */

/** @} */

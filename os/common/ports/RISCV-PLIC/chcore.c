/*
    ChibiOS - Copyright (C) 2021 Stefan Kerkmann.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 3 of the License, or
    (at your option) any later version.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/**
 * @file    RISCV-PLIC/chcore.c
 * @brief   RISC-V PLIC (direct mode) port code.
 *
 * @addtogroup port_core
 * @{
 */

#include "ch.h"

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/*
 * PLIC machine-mode target (context 0) registers, sourced from the HPM5300
 * PLIC layout (hpm_plic_drv.h / hpm_plic_regs.h):
 *   priority  = base + 0x000004 + (irq - 1) * 4  -> base + 4 * irq
 *   enable    = base + 0x002000 + (irq >> 5) * 4
 *   threshold = base + 0x200000
 *   claim     = base + 0x200004 (read to claim, write to complete)
 * The QEMU "virt" PLIC uses the same claim/complete/threshold layout.
 */
#define PLIC_CLAIM_OFFSET         0x00200004UL

#define MCAUSE_INTERRUPT          0x80000000UL
#define MCAUSE_CODE_MASK          0x00000FFFUL
#define MCAUSE_CODE_M_TIMER       7UL
#define MCAUSE_CODE_M_EXT         11UL

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   Trap (ISR) context nesting level.
 */
volatile uint32_t _port_isr_nesting = 0U;

/*===========================================================================*/
/* Module local types.                                                       */
/*===========================================================================*/

typedef bool (*port_irq_handler_t)(void);

/*===========================================================================*/
/* Module local functions.                                                   */
/*===========================================================================*/

static inline uint32_t plic_claim(void) {

  return *(volatile uint32_t *)(PORT_PLIC_BASE + PLIC_CLAIM_OFFSET);
}

static inline void plic_complete(uint32_t irq) {

  *(volatile uint32_t *)(PORT_PLIC_BASE + PLIC_CLAIM_OFFSET) = irq;
}

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Machine timer interrupt hook.
 * @details Overridden by the platform ST driver. Returns true when the
 *          handler requested a preemption.
 */
__attribute__((weak)) PORT_IRQ_HANDLER(_port_mtimer_isr) {

  return false;
}

/**
 * @brief   Unhandled exception hook.
 * @details Called for non-interrupt traps. The default implementation does
 *          nothing and the trap returns to the faulting instruction.
 */
__attribute__((weak)) void _port_exception_hook(uint32_t mcause,
                                                uint32_t mepc,
                                                uint32_t mtval) {

  (void)mcause;
  (void)mepc;
  (void)mtval;
}

/**
 * @brief   C trap dispatcher.
 * @details Invoked from @p _start_trap with mstatus.MIE clear and a full
 *          @p port_extctx frame on the stack. Returns true when a thread
 *          switch must be performed on trap exit.
 *
 * @param[in] ctx       pointer to the saved trap frame
 * @return              true if preemption is required.
 */
bool _port_trap_dispatch(struct port_intctx *ctx) {
  uint32_t mcause;
  uint32_t code;
  bool preempt = false;

  (void)ctx;
  mcause = port_read_mcause();
  code = mcause & MCAUSE_CODE_MASK;

  _port_isr_nesting++;

  if ((mcause & MCAUSE_INTERRUPT) != 0U) {
    if (code == MCAUSE_CODE_M_TIMER) {
      preempt = _port_mtimer_isr();
    }
    else if (code == MCAUSE_CODE_M_EXT) {
      /* Drain every pending PLIC source at this priority level. MIE stays
         clear, so handlers run back-to-back without nesting. */
      for (;;) {
        uint32_t irq = plic_claim();

        if (irq == 0U) {
          break;
        }
        if (irq <= PORT_PLIC_NUM_IRQS) {
          port_irq_handler_t fn =
            (port_irq_handler_t)__vector_table[irq];
          if ((fn != NULL) && fn()) {
            preempt = true;
          }
        }
        plic_complete(irq);
      }
    }
    else {
      /* Machine software interrupt or any other interrupt cause: not used
         by this port. */
    }
  }
  else {
    _port_exception_hook(mcause, port_read_mepc(), port_read_mtval());
  }

  _port_isr_nesting--;

  return preempt;
}

/** @} */

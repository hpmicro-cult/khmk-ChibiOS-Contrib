/*
    ChibiOS - Copyright (C) 2021 Stefan Kerkmann.
    ChibiOS - Copyright (C) 2020 Patrick Seidel.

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
 * @file    compilers/GCC/chcoreasm.S
 * @brief   RISC-V PLIC architecture port low level code.
 *
 * @addtogroup RISCV_PLIC_GCC_CORE
 * @{
 */

#if !defined(FALSE) || defined(__DOXYGEN__)
#define FALSE   0
#endif

#if !defined(TRUE) || defined(__DOXYGEN__)
#define TRUE    1
#endif

#define _FROM_ASM_
#include "chlicense.h"
#include "chconf.h"
#include "chcore.h"

#if !defined(__DOXYGEN__)

#define REGBYTES 4

#define MSTATUS_MIE   0x00000008
#define MSTATUS_MPIE  0x00000080

# --------------------------------------------------------------------------
# RTOS-specific context offset.
# --------------------------------------------------------------------------
#if defined(_CHIBIOS_RT_CONF_)
#define CONTEXT_OFFSET  12
#elif defined(_CHIBIOS_NIL_CONF_)
#define CONTEXT_OFFSET  0
#else
#error "invalid chconf.h"
#endif

# Disable interrupts globally (clear mstatus.MIE).
.macro DISABLE_MIE
    csrci mstatus, 8
.endm

# Enable interrupts globally (set mstatus.MIE).
.macro ENABLE_MIE
    csrsi mstatus, 8
.endm

# --------------------------------------------------------------------------
# Trap context save macro.
# Frame layout (20 words, keeps the 16-byte stack alignment):
#   0:ra 1:tp 2:t0 3:t1 4:t2 5:a0 6:a1 7:a2 8:a3 9:a4 10:a5
#   11:mepc 12:mcause 13:reserved 14:a6 15:a7 16:t3 17:t4 18:t5 19:t6
# --------------------------------------------------------------------------
.macro SAVE_CONTEXT
    addi sp, sp, -20*REGBYTES

    # Save t0 first, then use it as scratch to read the CSRs.
    sw   t0, 2*REGBYTES(sp)
    csrr t0, mepc
    sw   t0, 11*REGBYTES(sp)
    csrr t0, mcause
    sw   t0, 12*REGBYTES(sp)
    sw   zero, 13*REGBYTES(sp)

    sw   ra, 0*REGBYTES(sp)
    sw   tp, 1*REGBYTES(sp)
    sw   t1, 3*REGBYTES(sp)
    sw   t2, 4*REGBYTES(sp)
    sw   a0, 5*REGBYTES(sp)
    sw   a1, 6*REGBYTES(sp)
    sw   a2, 7*REGBYTES(sp)
    sw   a3, 8*REGBYTES(sp)
    sw   a4, 9*REGBYTES(sp)
    sw   a5, 10*REGBYTES(sp)
    sw   a6, 14*REGBYTES(sp)
    sw   a7, 15*REGBYTES(sp)
    sw   t3, 16*REGBYTES(sp)
    sw   t4, 17*REGBYTES(sp)
    sw   t5, 18*REGBYTES(sp)
    sw   t6, 19*REGBYTES(sp)
.endm

# --------------------------------------------------------------------------
# Trap context restore macro.
# --------------------------------------------------------------------------
.macro RESTORE_CONTEXT
    lw   t0, 11*REGBYTES(sp)
    csrw mepc, t0

    lw   ra, 0*REGBYTES(sp)
    lw   tp, 1*REGBYTES(sp)
    lw   t0, 2*REGBYTES(sp)
    lw   t1, 3*REGBYTES(sp)
    lw   t2, 4*REGBYTES(sp)
    lw   a0, 5*REGBYTES(sp)
    lw   a1, 6*REGBYTES(sp)
    lw   a2, 7*REGBYTES(sp)
    lw   a3, 8*REGBYTES(sp)
    lw   a4, 9*REGBYTES(sp)
    lw   a5, 10*REGBYTES(sp)
    lw   a6, 14*REGBYTES(sp)
    lw   a7, 15*REGBYTES(sp)
    lw   t3, 16*REGBYTES(sp)
    lw   t4, 17*REGBYTES(sp)
    lw   t5, 18*REGBYTES(sp)
    lw   t6, 19*REGBYTES(sp)

    addi sp, sp, 20*REGBYTES
.endm

# --------------------------------------------------------------------------
# Trap entry point (_start_trap), direct mode: mtvec holds this address.
# --------------------------------------------------------------------------
.section .text
.option push
.option norelax
.align 2
.globl _start_trap
.type _start_trap, @function
_start_trap:
    # Save the caller-saved registers and the trap CSRs.
    SAVE_CONTEXT

    # _port_trap_dispatch(struct port_intctx *ctx)
    mv   a0, sp
    call _port_trap_dispatch

    # No preemption requested: restore and return to the interrupted pc.
    beqz a0, _port_exit_from_isr

    # Preemption requested: return (with mstatus.MIE clear) to the switch
    # trampoline. mstatus.MPIE is cleared so the mret leaves MIE=0 and sets
    # MPIE=1; the final _port_exit_from_isr mret then restores MIE=1.
    la   t0, _port_switch_from_isr
    csrw mepc, t0
    li   t0, MSTATUS_MPIE
    csrc mstatus, t0
    mret
.option pop

# --------------------------------------------------------------------------
# Start a thread by invoking its work function.
# --------------------------------------------------------------------------
.section .text
.option push
.option norelax
.align 2
.globl  _port_thread_start
_port_thread_start:
#if CH_DBG_SYSTEM_STATE_CHECK
    jal     ra, _dbg_check_unlock
#endif
#if CH_DBG_STATISTICS
    jal     ra, _stats_stop_measure_crit_thd
#endif
    ENABLE_MIE
    mv      a0, s1
    jalr    ra, s0
    li      a0, 0              # MSG_OK
    jal     ra, chThdExit

_zombies:
    j       _zombies
.option pop

# --------------------------------------------------------------------------
# Performs a context switch between two threads.
# a0 = ntp, a1 = otp
# --------------------------------------------------------------------------
.option push
.option norelax
.align 4
.globl  _port_switch
.type _port_switch,@function
_port_switch:
    # OLD THREAD CONTEXT SAVE BEGIN
    # The stack pointer is 16-byte aligned as required by the RISC-V psABI.
    addi sp, sp, -16*REGBYTES

    sw      ra,  0*REGBYTES(sp)
    sw      s0,  1*REGBYTES(sp)
    sw      s1,  2*REGBYTES(sp)
    sw      s2,  3*REGBYTES(sp)
    sw      s3,  4*REGBYTES(sp)
    sw      s4,  5*REGBYTES(sp)
    sw      s5,  6*REGBYTES(sp)
    sw      s6,  7*REGBYTES(sp)
    sw      s7,  8*REGBYTES(sp)
    sw      s8,  9*REGBYTES(sp)
    sw      s9,  10*REGBYTES(sp)
    sw      s10, 11*REGBYTES(sp)
    sw      s11, 12*REGBYTES(sp)

    # Store stack pointer in otp->ctx
    sw      sp, CONTEXT_OFFSET(a1)
    # OLD THREAD CONTEXT SAVE END

    # NEW THREAD CONTEXT RESTORE BEGIN
    lw      sp, CONTEXT_OFFSET(a0)

    lw      ra,  0*REGBYTES(sp)
    lw      s0,  1*REGBYTES(sp)
    lw      s1,  2*REGBYTES(sp)
    lw      s2,  3*REGBYTES(sp)
    lw      s3,  4*REGBYTES(sp)
    lw      s4,  5*REGBYTES(sp)
    lw      s5,  6*REGBYTES(sp)
    lw      s6,  7*REGBYTES(sp)
    lw      s7,  8*REGBYTES(sp)
    lw      s8,  9*REGBYTES(sp)
    lw      s9,  10*REGBYTES(sp)
    lw      s10, 11*REGBYTES(sp)
    lw      s11, 12*REGBYTES(sp)

    addi sp, sp, 16*REGBYTES
    # NEW THREAD CONTEXT RESTORE END

    ret
.option pop

# --------------------------------------------------------------------------
# Post-trap switch code.
# --------------------------------------------------------------------------
.section .text
.option push
.option norelax
.align 4
.globl _port_switch_from_isr
_port_switch_from_isr:
#if CH_DBG_STATISTICS
    jal     ra, _stats_start_measure_crit_thd
#endif
#if CH_DBG_SYSTEM_STATE_CHECK
    jal     ra, _dbg_check_lock
#endif
    jal     ra, chSchDoPreemption
#if CH_DBG_SYSTEM_STATE_CHECK
    jal     ra, _dbg_check_unlock
#endif
#if CH_DBG_STATISTICS
    jal     ra, _stats_stop_measure_crit_thd
#endif

.globl _port_exit_from_isr
_port_exit_from_isr:
    RESTORE_CONTEXT
    mret
.option pop

#endif /* !defined(__DOXYGEN__) */

/** @} */

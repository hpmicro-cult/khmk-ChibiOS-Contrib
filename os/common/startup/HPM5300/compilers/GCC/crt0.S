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
 * @file    crt0.S
 * @brief   HPM5300 startup file for ChibiOS.
 *
 * @details Mirrors the vendor SDK startup sequence (start.S / reset.c):
 *          - enables and invalidates the L1 caches,
 *          - copies the PLIC vector table to ILM,
 *          - initializes the RAM sections from their flash load addresses,
 *          - selects direct PLIC trap mode (mtvec = _start_trap).
 *
 * @addtogroup HPM5300_STARTUP
 * @{
 */

#if !defined(FALSE) || defined(__DOXYGEN__)
#define FALSE                               0
#endif

#if !defined(TRUE) || defined(__DOXYGEN__)
#define TRUE                                1
#endif

/* HPM5300 machine-mode CSRs (from soc/HPM5300/HPM5361/hpm_csr_regs.h). */
#define HPM_CSR_MSTATUS                     0x300
#define HPM_CSR_MTVEC                       0x305
#define HPM_CSR_MCOUNTINHIBIT               0x320
#define HPM_CSR_MCACHE_CTL                  0x7CA
#define HPM_CSR_MCCTLCOMMAND                0x7CC
#define HPM_CSR_MMISC_CTL                   0x7D0

/* L1 cache control values (arch/riscv/l1c/hpm_l1c_drv.{c,h}). */
#define HPM_MCACHE_CTL_IC_ENABLE_VAL        0x301   /* IPREF_EN | CCTL_SUEN | IC_EN */
#define HPM_MCACHE_CTL_DC_ENABLE_VAL        0x6402  /* DC_WAROUND | DPREF_EN | DC_EN */
#define HPM_L1C_CMD_L1D_INVAL_ALL           23

#if !defined(__DOXYGEN__)

/*
 * Copies a word-aligned RAM section from its flash load address.
 * Sections produced by HPM5300.ld are 8-byte aligned with a multiple of
 * four bytes in size.
 */
.macro HPM_COPY_SECTION start, end, load
    la      a0, \load
    la      a1, \start
    la      a2, \end
1:  bgeu    a1, a2, 2f
    lw      t0, 0(a0)
    sw      t0, 0(a1)
    addi    a0, a0, 4
    addi    a1, a1, 4
    j       1b
2:
.endm

/*
 * Clears a word-aligned RAM section.
 */
.macro HPM_CLEAR_SECTION start, end
    la      a1, \start
    la      a2, \end
1:  bgeu    a1, a2, 2f
    sw      zero, 0(a1)
    addi    a1, a1, 4
    j       1b
2:
.endm

    .section .start, "ax", %progbits
    .option push
    .option norelax
    .align 3
    .globl _start
    .type _start, @function
_start:
    la      gp, __global_pointer$
    la      tp, __thread_pointer$
    .option pop

    /* Reset mstatus (MIE/MPIE/FS clear). */
    csrw    HPM_CSR_MSTATUS, zero

#ifdef __riscv_flen
    /* Enable the FPU (FS = Dirty) and clear fcsr. */
    li      t0, 0x6000
    csrs    HPM_CSR_MSTATUS, t0
    fscsr   zero
#endif

    /* Initialize the main/process stack pointer. */
    la      sp, __process_stack_end__

    /* Enable the L1 instruction cache. */
    li      t0, HPM_MCACHE_CTL_IC_ENABLE_VAL
    csrs    HPM_CSR_MCACHE_CTL, t0

    /* Enable the L1 data cache (write-around) and invalidate it. */
    li      t0, HPM_MCACHE_CTL_DC_ENABLE_VAL
    csrs    HPM_CSR_MCACHE_CTL, t0
    li      t0, HPM_L1C_CMD_L1D_INVAL_ALL
    csrw    HPM_CSR_MCCTLCOMMAND, t0

    /* Enable mcycle/minstret (clear MCOUNTINHIBIT IR and CY bits). */
    csrci   HPM_CSR_MCOUNTINHIBIT, 0x5

    /*
     * Direct PLIC trap mode: mtvec points at the ChibiOS trap entry and
     * MMISC_CTL bit 1 (PLIC vectored mode) is cleared.
     */
    la      t0, _start_trap
    csrw    HPM_CSR_MTVEC, t0
    csrci   HPM_CSR_MMISC_CTL, 0x2

    /* ChibiOS startup hooks (weak default implementations in crt1.c). */
    call    __core_init
    call    __early_init

    /* Copy the vector table from flash to ILM. */
    HPM_COPY_SECTION __vector_ram_start__, __vector_ram_end__, __vector_load_addr__

    /* Clear the BSS-type sections. */
    HPM_CLEAR_SECTION __bss_start__, __bss_end__
    HPM_CLEAR_SECTION __noncacheable_bss_start__, __noncacheable_bss_end__
    HPM_CLEAR_SECTION __fast_ram_bss_start__, __fast_ram_bss_end__

    /* Copy the initialized RAM sections from flash. */
    HPM_COPY_SECTION __data_start__, __data_end__, __data_load_addr__
    HPM_COPY_SECTION __ramfunc_start__, __ramfunc_end__, __fast_load_addr__
    HPM_COPY_SECTION __tdata_start__, __tdata_end__, __tdata_load_addr__
    HPM_COPY_SECTION __noncacheable_init_start__, __noncacheable_init_end__, __noncacheable_init_load_addr__
    HPM_COPY_SECTION __fast_ram_init_start__, __fast_ram_init_end__, __fast_ram_init_load_addr__

    fence.i

    /* RAM areas managed by crt1.c (none for this startup by default). */
    call    __init_ram_areas
    call    __late_init

    /* Invoke constructors. */
    la      s1, __init_array_base__
    la      s2, __init_array_end__
1:  bgeu    s1, s2, 2f
    lw      a0, 0(s1)
    jalr    ra, a0, 0
    addi    s1, s1, 4
    j       1b
2:

    /* Invoke main(). */
    call    main

    /* Invoke destructors. */
    la      s1, __fini_array_base__
    la      s2, __fini_array_end__
1:  bgeu    s1, s2, 2f
    lw      a0, 0(s1)
    jalr    ra, a0, 0
    addi    s1, s1, 4
    j       1b
2:

    call    __default_exit
    .size _start, . - _start
#endif /* !defined(__DOXYGEN__) */

/** @} */

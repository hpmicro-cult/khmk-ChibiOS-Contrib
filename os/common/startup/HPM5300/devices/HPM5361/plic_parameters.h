/*
 * HPM5361 (HPM5300 family) PLIC parameters for the RISCV-PLIC ChibiOS port.
 *
 * PLIC base and source count are taken from the HPM5361 HPM SDK headers
 * (hpm_soc.h / hpm_plic_regs.h) and the 72-entry interrupt table in the
 * vendor vectors.h.
 */

#ifndef HPM5300_PLIC_PARAMETERS_H
#define HPM5300_PLIC_PARAMETERS_H

#define PORT_PLIC_BASE      0xE4000000UL
#define PORT_PLIC_NUM_IRQS  72U

#endif /* HPM5300_PLIC_PARAMETERS_H */

# List of the ChibiOS/RT RISC-V PLIC generic port files.
PORTSRC = $(CHIBIOS_CONTRIB)/os/common/ports/RISCV-PLIC/chcore.c

PORTASM = $(CHIBIOS_CONTRIB)/os/common/ports/RISCV-PLIC/compilers/GCC/chcoreasm.S

PORTINC = $(CHIBIOS_CONTRIB)/os/common/ports/RISCV-PLIC \
          $(CHIBIOS_CONTRIB)/os/common/ports/RISCV-PLIC/compilers/GCC

# Shared variables
ALLXASMSRC += $(PORTASM)
ALLCSRC    += $(PORTSRC)
ALLINC     += $(PORTINC)

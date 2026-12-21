# HPM5300 startup files for the ChibiOS RISCV-PLIC port.
STARTUPSRC = $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/compilers/GCC/crt1.c \
             $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/compilers/GCC/bootheader.c

STARTUPASM = $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/compilers/GCC/crt0.S \
             $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/compilers/GCC/vectors.S

STARTUPINC = $(CHIBIOS)/os/common/portability/GCC \
             $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/compilers/GCC \
             $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/devices/HPM5361

STARTUPLD  = $(CHIBIOS_CONTRIB)/os/common/startup/HPM5300/compilers/GCC/ld

# Shared variables
ALLXASMSRC += $(STARTUPASM)
ALLCSRC    += $(STARTUPSRC)
ALLINC     += $(STARTUPINC)

# Required platform files.
PLATFORMSRC_CONTRIB := ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/hal_lld.c

# Required include directories.
PLATFORMINC_CONTRIB := ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300

# Optional platform files.
ifeq ($(USE_SMART_BUILD),yes)

# Configuration files directory
ifeq ($(HALCONFDIR),)
  ifeq ($(CONFDIR),)
    HALCONFDIR = .
  else
    HALCONFDIR := $(CONFDIR)
  endif
endif

HALCONF := $(strip $(shell cat $(HALCONFDIR)/halconf.h $(HALCONFDIR)/halconf_community.h | egrep -e "\#define"))

endif

# Drivers compatible with the platform.
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/GPIOv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/TIMv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/USBv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/ADCv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/GPTv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/SPIv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/I2Cv1/driver.mk
include ${CHIBIOS_CONTRIB}/os/hal/ports/HPM/HPM5300/EFLv1/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC_CONTRIB)
ALLINC  += $(PLATFORMINC_CONTRIB)

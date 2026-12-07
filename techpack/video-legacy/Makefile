# SPDX-License-Identifier: GPL-2.0-only

# auto-detect subdirs

ifeq ($(CONFIG_ARCH_SDM845), y)
include $(srctree)/techpack/video-legacy/config/sdm845vid.conf
endif

ifeq ($(CONFIG_ARCH_SDM845), y)
LINUXINCLUDE    += -include $(srctree)/techpack/video-legacy/config/sdm845vidconf.h
endif

# Pixel 3 (b1c1) uses the msm-4.9 vidc in drivers/media/platform/msm/vidc_b1c1
ifneq ($(CONFIG_BOARD_B1C1),y)
obj-y +=msm/
endif

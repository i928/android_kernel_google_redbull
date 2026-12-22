# SPDX-License-Identifier: GPL-2.0-only

# auto-detect subdirs
ifeq ($(CONFIG_ARCH_KONA), y)
include $(srctree)/techpack/video/config/konavid.conf
endif

ifeq ($(CONFIG_ARCH_KONA), y)
LINUXINCLUDE    += -include $(srctree)/techpack/video/config/konavidconf.h
endif

ifeq ($(CONFIG_ARCH_SM8150), y)
include $(srctree)/techpack/video/config/msmnilevid.conf
endif

ifeq ($(CONFIG_ARCH_SM8150), y)
LINUXINCLUDE    += -include $(srctree)/techpack/video/config/msmnilevidconf.h
endif

# auto-detect subdirs
ifeq ($(CONFIG_ARCH_LITO), y)
include $(srctree)/techpack/video/config/litovid.conf
endif

ifeq ($(CONFIG_ARCH_LITO), y)
LINUXINCLUDE    += -include $(srctree)/techpack/video/config/litovidconf.h
endif

# auto-detect subdirs
ifeq ($(CONFIG_ARCH_BENGAL), y)
include $(srctree)/techpack/video/config/bengalvid.conf
endif

ifeq ($(CONFIG_ARCH_BENGAL), y)
LINUXINCLUDE    += -include $(srctree)/techpack/video/config/bengalvidconf.h
endif

# Pixel 3 (b1c1) uses the msm-4.9 vidc in drivers/media/platform/msm/vidc_b1c1
# and Pixel 4 / 4a (floral, sunfish) the msm-4.14 one in vidc_floral; this tree builds off
# CONFIG_MSM_VIDC_V4L2 too, so keep it out
ifneq ($(CONFIG_BOARD_B1C1),y)
ifeq ($(CONFIG_BOARD_FLORAL)$(CONFIG_BOARD_SUNFISH),)
obj-y +=msm/
endif
endif

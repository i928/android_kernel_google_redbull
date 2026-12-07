# SPDX-License-Identifier: GPL-2.0
# Pixel 3 (b1 = blueline) / Pixel 3 XL (c1 = crosshatch) board overlays on the sdm845 v2.1 SoC dtb.
ifeq ($(CONFIG_BUILD_ARM64_DT_OVERLAY),y)
dtb-$(CONFIG_BOARD_B1C1) += sdm845-v2.1-b1c1.dtb
dtbo-$(CONFIG_BOARD_B1C1) += \
	sdm845-b1-dvt1.1.dtbo \
	sdm845-c1-dvt1.1.dtbo

sdm845-b1-dvt1.1.dtbo-base := sdm845-v2.1-b1c1.dtb
sdm845-c1-dvt1.1.dtbo-base := sdm845-v2.1-b1c1.dtb
endif

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb *.dtbo

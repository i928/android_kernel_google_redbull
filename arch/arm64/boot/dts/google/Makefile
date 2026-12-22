# SPDX-License-Identifier: GPL-2.0
# Pixel 3 (b1 = blueline) / Pixel 3 XL (c1 = crosshatch) board overlays on the sdm845 v2.1 SoC dtb.
ifeq ($(CONFIG_BUILD_ARM64_DT_OVERLAY),y)
dtb-$(CONFIG_BOARD_B1C1) += sdm845-v2.1-b1c1.dtb
dtbo-$(CONFIG_BOARD_B1C1) += \
	sdm845-b1-dvt1.1.dtbo \
	sdm845-c1-dvt1.1.dtbo

sdm845-b1-dvt1.1.dtbo-base := sdm845-v2.1-b1c1.dtb
sdm845-c1-dvt1.1.dtbo-base := sdm845-v2.1-b1c1.dtb

# Pixel 4 (flame) / Pixel 4 XL (coral) overlays on the sm8150 v2 SoC dtb.
dtb-$(CONFIG_BOARD_FLORAL) += sm8150-v2-floral.dtb
FLORAL_DTBO := \
	sm8150-coral-proto-overlay.dtbo \
	sm8150-coral-evt-overlay.dtbo \
	sm8150-coral-evt1_1-overlay.dtbo \
	sm8150-coral-dvt-overlay.dtbo \
	sm8150-coral-overlay.dtbo \
	sm8150-flame-proto-overlay.dtbo \
	sm8150-flame-notouch-overlay.dtbo \
	sm8150-flame-evt-overlay.dtbo \
	sm8150-flame-evt1_1-overlay.dtbo \
	sm8150-flame-dvt-overlay.dtbo \
	sm8150-flame-overlay.dtbo
dtbo-$(CONFIG_BOARD_FLORAL) += $(FLORAL_DTBO)
$(foreach o,$(FLORAL_DTBO),$(eval $(o)-base := sm8150-v2-floral.dtb))

# Pixel 4a (sunfish) overlays on the sdmmagpie SoC dtb.
dtb-$(CONFIG_BOARD_SUNFISH) += sdmmagpie-sunfish.dtb
SUNFISH_DTBO := \
	sm7150-sunfish-dvt1.0-overlay.dtbo \
	sm7150-sunfish-pvt1.0-overlay.dtbo \
	sm7150-sunfish-mp1.0-overlay.dtbo
dtbo-$(CONFIG_BOARD_SUNFISH) += $(SUNFISH_DTBO)
$(foreach o,$(SUNFISH_DTBO),$(eval $(o)-base := sdmmagpie-sunfish.dtb))
endif

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb *.dtbo

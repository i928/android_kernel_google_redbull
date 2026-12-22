# SPDX-License-Identifier: GPL-2.0-only

#
# Makefile for the qti specific video device drivers
# based on V4L2.
#
obj-y += sde/
obj-$(CONFIG_MSM_VIDC_3X_V4L2) += vidc_3x/
obj-$(CONFIG_MSM_CVP_V4L2) += cvp/
obj-$(CONFIG_MSM_NPU) += npu/
obj-$(CONFIG_MSM_NPU_LEGACY) += npu_legacy/
obj-$(CONFIG_MSM_GLOBAL_SYNX) += synx/
obj-$(CONFIG_TSPP) += broadcast/
obj-$(CONFIG_DVB_MPQ) += dvb/
obj-$(CONFIG_MSMB_CAMERA) += camera_v2/
ifeq ($(CONFIG_BOARD_B1C1),y)
# Pixel 3: msm-4.9 b1c1 Spectra driver + UAPI (ported via msm-4.14)
obj-$(CONFIG_SPECTRA_CAMERA) += camera_b1c1/
obj-$(CONFIG_MSM_VIDC_V4L2) += vidc_b1c1/
else ifeq ($(CONFIG_BOARD_FLORAL),y)
# Pixel 4: the msm-4.14 floral Spectra driver + UAPI (include/uapi/media/floral)
obj-$(CONFIG_SPECTRA_CAMERA) += camera_floral/
obj-$(CONFIG_MSM_VIDC_V4L2) += vidc_floral/
else ifeq ($(CONFIG_BOARD_SUNFISH),y)
# Pixel 4a: same msm-4.14 vidc as floral, it has the sdmmagpie platform data.
# camera_sunfish is msm-4.14's drivers/media/platform/msm/camera, with its UAPI
# (the BOARD_SUNFISH parts of include/uapi/media/floral).
obj-$(CONFIG_SPECTRA_CAMERA) += camera_sunfish/
obj-$(CONFIG_MSM_VIDC_V4L2) += vidc_floral/
else
obj-$(CONFIG_SPECTRA_CAMERA) += camera_oneplus/
endif

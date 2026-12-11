# Pixel 4: the msm-4.14 vidc, matched to the floral Codec2 blobs. Its UAPI
# (VIDC control ids, buffer size macros) predates the kona one in include/;
# force-include the 4.14 copies so they win the header guards.
FLORAL_VIDC := $(srctree)/drivers/media/platform/msm/vidc_floral
ccflags-y += -I$(FLORAL_VIDC)/ -I$(srctree)/drivers/devfreq/
subdir-ccflags-y += -include $(FLORAL_VIDC)/floral_uapi/linux/v4l2-controls.h \
	-include $(FLORAL_VIDC)/floral_uapi/media/msm_media_info.h \
	-include $(FLORAL_VIDC)/floral_uapi/media/msm_vidc_utils.h \
	-include $(FLORAL_VIDC)/floral_compat.h

msm-vidc-objs := msm_v4l2_vidc.o \
                                msm_v4l2_private.o \
				msm_vidc_platform.o \
                                msm_vidc_common.o \
                                msm_vidc.o \
                                msm_vdec.o \
                                msm_venc.o \
                                msm_cvp.o \
                                msm_smem.o \
                                msm_vidc_debug.o \
                                msm_vidc_res_parse.o \
                                venus_hfi.o \
                                hfi_response_handler.o \
                                hfi_packetization.o \
                                vidc_hfi.o \
                                venus_boot.o \
                                msm_vidc_clocks.o

obj-$(CONFIG_MSM_VIDC_V4L2) := msm-vidc.o

obj-$(CONFIG_MSM_VIDC_V4L2) += governors/

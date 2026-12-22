# SPDX-License-Identifier: GPL-2.0
# Pixel 4a (sunfish) codecs, from msm-4.14
ccflags-y += -DCONFIG_SND_SOC_CODEC_DETECT=1 -DCONFIG_SND_SOC_RT5514_SPI=1

snd-soc-sunfish-wm-adsp-objs := wm_adsp.o
snd-soc-sunfish-cs35l41-objs := cs35l41.o cs35l41-tables.o cs35l41-i2c.o
snd-soc-sunfish-rt5514-objs := rt5514.o rt5514-spi.o

obj-$(CONFIG_SND_SOC_SUNFISH_CODECS) += codec-misc.o
obj-$(CONFIG_SND_SOC_SUNFISH_CODECS) += snd-soc-sunfish-wm-adsp.o
obj-$(CONFIG_SND_SOC_SUNFISH_CODECS) += snd-soc-sunfish-cs35l41.o
obj-$(CONFIG_SND_SOC_SUNFISH_CODECS) += snd-soc-sunfish-rt5514.o

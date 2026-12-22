obj-y += coretech/
obj-y += drivers/
# Pixel 3 (b1c1) uses fs/exfat; this OnePlus copy does not build on 4.19
ifeq ($(CONFIG_BOARD_B1C1)$(CONFIG_BOARD_FLORAL)$(CONFIG_BOARD_SUNFISH),)
obj-y += fs/
endif
obj-$(CONFIG_OP_FREEZER) += op_freezer/

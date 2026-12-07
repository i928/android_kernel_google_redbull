obj-$(CONFIG_QRTR) := qrtr.o
# Pixel 3: in-kernel name service (from msm-4.14 b1c1, 5.15 backport);
# the crosshatch vendor image doesn't run a qrtr-ns QMI lookups can reach
ifeq ($(CONFIG_QRTR),y)
obj-$(CONFIG_BOARD_B1C1) += ns.o
endif

obj-$(CONFIG_QRTR_SMD) += qrtr-smd.o
qrtr-smd-y	:= smd.o
obj-$(CONFIG_QRTR_TUN) += qrtr-tun.o
qrtr-tun-y	:= tun.o
obj-$(CONFIG_QRTR_MHI) += qrtr-mhi.o
qrtr-mhi-y	:= mhi.o

obj-$(CONFIG_QRTR_USB) += qrtr-usb.o
qrtr-usb-y      := usb.o

obj-$(CONFIG_QRTR_FIFO) += qrtr-fifo.o
qrtr-fifo-y	:= fifo.o

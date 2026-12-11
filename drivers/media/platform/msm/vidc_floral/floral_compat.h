/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * msm-4.14 kernel APIs and UAPI names the floral vidc uses that msm-4.19
 * lacks or renamed.
 */
#ifndef _VIDC_FLORAL_COMPAT_H_
#define _VIDC_FLORAL_COMPAT_H_

#include <linux/errno.h>
#include <linux/types.h>
#include <linux/videodev2.h>
#include <soc/qcom/subsystem_restart.h>

/* Google's SSR crash-reason hook (msm-4.14 only): no-op here */
#ifndef MAX_SSR_REASON_LEN
#define MAX_SSR_REASON_LEN 256U
static inline int subsystem_set_crash_reason(const char *name,
					     const char *crash_reason)
{
	return 0;
}
#endif

/* 4.14 buffer flag names; 4.19 renamed some, same values */
#ifndef V4L2_QCOM_BUF_END_OF_SUBFRAME
#define V4L2_QCOM_BUF_END_OF_SUBFRAME		0x00000080
#endif
#ifndef V4L2_QCOM_BUF_FLAG_CODECCONFIG
#define V4L2_QCOM_BUF_FLAG_CODECCONFIG		0x00020000
#endif
#ifndef V4L2_QCOM_BUF_INPUT_UNSUPPORTED
#define V4L2_QCOM_BUF_INPUT_UNSUPPORTED		0x01000000
#endif
#ifndef V4L2_QCOM_BUF_FLAG_EOS
#define V4L2_QCOM_BUF_FLAG_EOS			0x02000000
#endif
#ifndef V4L2_QCOM_BUF_FLAG_READONLY
#define V4L2_QCOM_BUF_FLAG_READONLY		0x04000000
#endif
#ifndef V4L2_QCOM_BUF_FLAG_PERF_MODE
#define V4L2_QCOM_BUF_FLAG_PERF_MODE		0x20000000
#endif
#ifndef V4L2_QCOM_BUF_FLAG_IDRFRAME
#define V4L2_QCOM_BUF_FLAG_IDRFRAME		0x80000000
#endif

/* boot_stats.h on 4.19 has no boot-marker API */
static inline void place_marker(const char *name) {}

#endif /* _VIDC_FLORAL_COMPAT_H_ */

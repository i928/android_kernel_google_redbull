/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * msm-4.14 kernel APIs the b1c1 (msm-4.9) vidc uses that msm-4.19 lacks.
 */
#ifndef _VIDC_B1C1_COMPAT_H_
#define _VIDC_B1C1_COMPAT_H_

#include <linux/errno.h>
#include <linux/types.h>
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

/* 4.19 has only the ARMv8 SCM convention; sdm845 never takes this path */
static inline int scm_call(u32 svc_id, u32 cmd_id, const void *cmd_buf,
			   size_t cmd_len, void *resp_buf, size_t resp_len)
{
	return -EOPNOTSUPP;
}

#endif /* _VIDC_B1C1_COMPAT_H_ */

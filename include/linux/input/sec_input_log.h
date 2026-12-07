/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Samsung touch log macros. msm-4.14 kept these in uapi/linux/input.h;
 * they are kernel-only, so they live here on 4.19 (as redbull sec_cmd.h).
 */
#ifndef _SEC_INPUT_LOG_H
#define _SEC_INPUT_LOG_H

#include <linux/device.h>

#define SECLOG			"[sec_input]"
#define INPUT_LOG_BUF_SIZE	512

#ifdef CONFIG_SEC_DEBUG_TSP_LOG
#include <linux/sec_debug.h>

#define input_dbg(mode, dev, fmt, ...)						\
({										\
	static char input_log_buf[INPUT_LOG_BUF_SIZE];				\
	snprintf(input_log_buf, sizeof(input_log_buf), "%s %s", SECLOG, fmt);	\
	dev_dbg(dev, input_log_buf, ## __VA_ARGS__);				\
	if (mode) {								\
		if (dev)							\
			snprintf(input_log_buf, sizeof(input_log_buf), "%s %s",	\
					dev_driver_string(dev), dev_name(dev));	\
		else								\
			snprintf(input_log_buf, sizeof(input_log_buf), "NULL");	\
		sec_debug_tsp_log_msg(input_log_buf, fmt, ## __VA_ARGS__);	\
	}									\
})
#define input_info(mode, dev, fmt, ...)						\
({										\
	static char input_log_buf[INPUT_LOG_BUF_SIZE];				\
	snprintf(input_log_buf, sizeof(input_log_buf), "%s %s", SECLOG, fmt);	\
	dev_info(dev, input_log_buf, ## __VA_ARGS__);				\
	if (mode) {								\
		if (dev)							\
			snprintf(input_log_buf, sizeof(input_log_buf), "%s %s",	\
					dev_driver_string(dev), dev_name(dev));	\
		else								\
			snprintf(input_log_buf, sizeof(input_log_buf), "NULL");	\
		sec_debug_tsp_log_msg(input_log_buf, fmt, ## __VA_ARGS__);	\
	}									\
})
#define input_err(mode, dev, fmt, ...)						\
({										\
	static char input_log_buf[INPUT_LOG_BUF_SIZE];				\
	snprintf(input_log_buf, sizeof(input_log_buf), "%s %s", SECLOG, fmt);	\
	dev_err(dev, input_log_buf, ## __VA_ARGS__);				\
	if (mode) {								\
		if (dev)							\
			snprintf(input_log_buf, sizeof(input_log_buf), "%s %s",	\
					dev_driver_string(dev), dev_name(dev));	\
		else								\
			snprintf(input_log_buf, sizeof(input_log_buf), "NULL");	\
		sec_debug_tsp_log_msg(input_log_buf, fmt, ## __VA_ARGS__);	\
	}									\
})
#define input_log_fix() {}
#else
#define input_dbg(mode, dev, fmt, ...)						\
({										\
	static char input_log_buf[INPUT_LOG_BUF_SIZE];				\
	snprintf(input_log_buf, sizeof(input_log_buf), "%s %s", SECLOG, fmt);	\
	dev_dbg(dev, input_log_buf, ## __VA_ARGS__);				\
})
#define input_info(mode, dev, fmt, ...)						\
({										\
	static char input_log_buf[INPUT_LOG_BUF_SIZE];				\
	snprintf(input_log_buf, sizeof(input_log_buf), "%s %s", SECLOG, fmt);	\
	dev_info(dev, input_log_buf, ## __VA_ARGS__);				\
})
#define input_err(mode, dev, fmt, ...)						\
({										\
	static char input_log_buf[INPUT_LOG_BUF_SIZE];				\
	snprintf(input_log_buf, sizeof(input_log_buf), "%s %s", SECLOG, fmt);	\
	dev_err(dev, input_log_buf, ## __VA_ARGS__);				\
})
#define input_log_fix() {}
#endif

/* msm-4.14 input-event-codes (Samsung/Qualcomm additions), same numbers */
#ifndef ABS_MT_CUSTOM
#define ABS_MT_CUSTOM		0x3e	/* custom event */
#endif
#ifndef ABS_MT_GRIP
#define ABS_MT_GRIP		0x3f	/* grip touch */
#endif
#ifndef SW_GLOVE
#define SW_GLOVE		0x0f	/* set = glove mode (= SW_PEN_INSERTED) */
#endif

#ifndef KEY_SIDE_GESTURE
#define KEY_SIDE_GESTURE	0x1c6
#endif
#ifndef KEY_BLACK_UI_GESTURE
#define KEY_BLACK_UI_GESTURE	0x1c7
#endif
#ifndef KEY_SIDE_GESTURE_RIGHT
#define KEY_SIDE_GESTURE_RIGHT	0x1ca
#endif
#ifndef KEY_SIDE_GESTURE_LEFT
#define KEY_SIDE_GESTURE_LEFT	0x1cb
#endif

#endif /* _SEC_INPUT_LOG_H */

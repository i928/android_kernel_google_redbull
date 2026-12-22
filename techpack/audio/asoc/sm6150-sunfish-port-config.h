/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) 2018-2019, The Linux Foundation. All rights reserved.
 *
 * SoundWire master port tables for sunfish (wcd937x), from the msm-4.14
 * soc/swrm_port_config.h. The 4.19 master has no built-in tables, the
 * machine driver hands them over with bolero_set_port_map().
 */

#ifndef _SM6150_SUNFISH_PORT_CONFIG
#define _SM6150_SUNFISH_PORT_CONFIG

#include <soc/swr-common.h>

/*
 * Port configuration in the format
 *{ si, off1, off2, hstart, hstop, wd_len, bp_mode, bgp_ctrl, lane_ctrl}
 */

/* RX ports - HPH, CLSH, COMP, LO, DSD */
static struct port_params rx_frame_params_default[SWR_MSTR_PORT_LEN] = {
	{3,  0,  0,  0xFF, 0xFF, 1,    0xFF, 0xFF, 1},
	{31, 0,  0,  3,    6,    7,    0,    0xFF, 0},
	{31, 11, 11, 0xFF, 0xFF, 4,    1,    0xFF, 0},
	{7,  1,  0,  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0},
	{0,  0,  0,  0xFF, 0xFF, 0xFF, 0xFF, 0,    0},
};

static struct port_params rx_frame_params_dsd[SWR_MSTR_PORT_LEN] = {
	{3,  0,  0,  0xFF, 0xFF, 1,    0xFF, 0xFF, 1},
	{31, 0,  0,  3,    6,    7,    0,    0xFF, 0},
	{31, 11, 11, 0xFF, 0xFF, 4,    1,    0xFF, 0},
	{7,  9,  0,  0xFF, 0xFF, 0xFF, 0xFF, 1,    0},
	{3,  1,  0,  0xFF, 0xFF, 0xFF, 0xFF, 3,    0},
};

/* TX ports - PCM_OUT, TX1, TX2, TX3, TX4 */
static struct port_params tx_frame_params_default[SWR_MSTR_PORT_LEN] = {
	{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
	{3,    1,    0,    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0},
	{3,    2,    0,    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0},
	{3,    1,    0,    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0},
	{3,    0,    0,    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0},
};

static struct swr_mstr_port_map sunfish_port_map[] = {
	{TX_MACRO, SWR_UC0, tx_frame_params_default},
	{RX_MACRO, SWR_UC0, rx_frame_params_default},
	{RX_MACRO, SWR_UC1, rx_frame_params_dsd},
};

#endif /* _SM6150_SUNFISH_PORT_CONFIG */

// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2016-2020, The Linux Foundation. All rights reserved.
 *
 * Pixel 3 (b1c1) panel features from msm-4.14 dsi_panel.c / sde_kms.c:
 * DT command sets outside the per-mode cmd_sets table (HBM, binned LP,
 * VR), VR and HBM state, panel serial number / vendor / extinfo and the
 * panel_info sysfs device. The op6 dsi_panel.c calls in through the
 * CONFIG_PIXEL_DSI_PANEL hooks.
 */

#define pr_fmt(fmt)	"%s:%d: " fmt, __func__, __LINE__
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/workqueue.h>
#include <video/mipi_display.h>

#include "dsi_panel.h"

#define DSI_PANEL_VENDOR_DEFAULT_LABEL "Undefined vendor"
#define PANEL_INFO_CLASS_NAME "panel_info"

/* ---- DT command sets ---------------------------------------------------- */

int dsi_panel_cmd_set_transfer(struct dsi_panel *panel,
			       struct dsi_panel_cmd_set *cmd)
{
	int rc = 0, i = 0;
	ssize_t len;
	struct dsi_cmd_desc *cmds;
	const struct mipi_dsi_host_ops *ops = panel->host->ops;

	cmds = cmd->cmds;

	if (cmd->count == 0) {
		pr_debug("[%s] No commands to be sent\n", panel->name);
		goto error;
	}

	for (i = 0; i < cmd->count; i++) {
		if (cmd->state == DSI_CMD_SET_STATE_LP)
			cmds->msg.flags |= MIPI_DSI_MSG_USE_LPM;

		if (cmds->last_command)
			cmds->msg.flags |= MIPI_DSI_MSG_LASTCOMMAND;

		len = ops->transfer(panel->host, &cmds->msg);
		if (len < 0) {
			rc = len;
			pr_err("failed to set cmds, rc=%d\n", rc);
			goto error;
		}
		if (cmds->post_wait_ms)
			usleep_range(cmds->post_wait_ms * 1000,
				     ((cmds->post_wait_ms * 1000) + 10));
		cmds++;
	}
error:
	return rc;
}

static int google_cmd_pkt_count(const char *data, u32 length, u32 *cnt)
{
	const u32 cmd_set_min_size = 7;
	u32 count = 0;
	u32 packet_length;

	while (length >= cmd_set_min_size) {
		packet_length = cmd_set_min_size + ((data[5] << 8) | (data[6]));
		if (packet_length > length) {
			pr_err("format error\n");
			return -EINVAL;
		}
		length -= packet_length;
		data += packet_length;
		count++;
	}

	*cnt = count;
	return 0;
}

static int google_create_cmd_packets(const char *data, u32 count,
				     struct dsi_cmd_desc *cmd)
{
	int i;
	u8 *payload;

	for (i = 0; i < count; i++) {
		cmd[i].msg.type = data[0];
		cmd[i].last_command = (data[1] == 1);
		cmd[i].msg.channel = data[2];
		cmd[i].msg.flags |= data[3];
		cmd[i].msg.ctrl = 0;
		cmd[i].post_wait_ms = cmd[i].msg.wait_ms = data[4];
		cmd[i].msg.tx_len = ((data[5] << 8) | (data[6]));

		payload = kmemdup(&data[7], cmd[i].msg.tx_len, GFP_KERNEL);
		if (!payload)
			goto error_free;

		cmd[i].msg.tx_buf = payload;
		data += (7 + cmd[i].msg.tx_len);
	}

	return 0;

error_free:
	while (--i >= 0) {
		kfree(cmd[i].msg.tx_buf);
		cmd[i].msg.tx_buf = NULL;
	}
	return -ENOMEM;
}

void dsi_panel_free_cmd_set(struct dsi_panel_cmd_set *set)
{
	u32 i;

	if (!set->cmds)
		return;

	for (i = 0; i < set->count; i++) {
		kfree(set->cmds[i].msg.tx_buf);
		set->cmds[i].msg.tx_buf = NULL;
	}
	kfree(set->cmds);
	set->cmds = NULL;
	set->count = 0;
}

int dsi_panel_parse_dt_cmd_set(struct device_node *of_node,
			       const char *cmd_str,
			       const char *cmd_state_str,
			       struct dsi_panel_cmd_set *cmd)
{
	const char *data;
	const char *state;
	enum dsi_cmd_set_state st;
	u32 length = 0;
	u32 packet_count = 0;
	int rc;

	data = of_get_property(of_node, cmd_str, &length);
	if (!data) {
		pr_debug("%s commands not defined\n", cmd_str);
		return -ENOTSUPP;
	}

	state = of_get_property(of_node, cmd_state_str, NULL);
	if (!state || !strcmp(state, "dsi_lp_mode")) {
		st = DSI_CMD_SET_STATE_LP;
	} else if (!strcmp(state, "dsi_hs_mode")) {
		st = DSI_CMD_SET_STATE_HS;
	} else {
		pr_err("[%s] command state unrecognized-%s\n",
		       cmd_state_str, state);
		return -ENOTSUPP;
	}

	rc = google_cmd_pkt_count(data, length, &packet_count);
	if (rc)
		return rc;

	cmd->cmds = kcalloc(packet_count, sizeof(*cmd->cmds), GFP_KERNEL);
	if (!cmd->cmds)
		return -ENOMEM;

	rc = google_create_cmd_packets(data, packet_count, cmd->cmds);
	if (rc) {
		kfree(cmd->cmds);
		cmd->cmds = NULL;
		return rc;
	}

	cmd->count = packet_count;
	cmd->state = st;

	return 0;
}

/* ---- VR mode ------------------------------------------------------------ */

static int dsi_panel_set_vr_locked(struct dsi_panel *panel)
{
	int rc;

	if (dsi_backlight_get_dpms(&panel->bl_config) != SDE_MODE_DPMS_ON) {
		pr_err("[%s] DSI_CMD_SET_VR wasn't allowed\n", panel->name);
		return -EINVAL;
	}

	rc = dsi_panel_update_hbm_locked(panel, HBM_MODE_OFF);
	if (rc) {
		pr_err("[%s] couldn't disable HBM mode before VR entry, aborting VR entry\n",
			panel->name);
		return -EINVAL;
	}
	dsi_backlight_hbm_dimming_stop(&panel->bl_config);

	rc = dsi_panel_cmd_set_transfer(panel, &panel->vr_cmd);
	if (rc)
		pr_err("[%s] failed to send DSI_CMD_SET_VR cmd, rc=%d\n",
			panel->name, rc);
	else
		panel->vr_mode = true;

	return rc;
}

int dsi_panel_clear_vr_locked(struct dsi_panel *panel)
{
	int rc;

	if (!panel->vr_mode) {
		pr_err("[%s] tried to exit, but not in VR mode\n", panel->name);
		return -EINVAL;
	}

	rc = dsi_panel_cmd_set_transfer(panel, &panel->novr_cmd);
	if (rc)
		pr_err("[%s] failed to send DSI_CMD_SET_NOVR cmd, rc=%d\n",
		       panel->name, rc);
	else
		panel->vr_mode = false;

	return rc;
}

int dsi_panel_set_vr(struct dsi_panel *panel)
{
	int rc;

	if (!panel)
		return -EINVAL;

	mutex_lock(&panel->panel_lock);
	rc = dsi_panel_set_vr_locked(panel);
	mutex_unlock(&panel->panel_lock);

	return rc;
}

int dsi_panel_clear_vr(struct dsi_panel *panel)
{
	int rc;

	if (!panel)
		return -EINVAL;

	mutex_lock(&panel->panel_lock);
	rc = dsi_panel_clear_vr_locked(panel);
	mutex_unlock(&panel->panel_lock);

	return rc;
}

int dsi_panel_update_vr_mode(struct dsi_panel *panel, bool enable)
{
	if (enable)
		return dsi_panel_set_vr(panel);
	else
		return dsi_panel_clear_vr(panel);
}

bool dsi_panel_get_vr_mode(struct dsi_panel *panel)
{
	return panel ? panel->vr_mode : false;
}

/* ---- HBM ---------------------------------------------------------------- */

int dsi_panel_update_hbm_locked(struct dsi_panel *panel,
				enum hbm_mode_type hbm_mode)
{
	struct dsi_backlight_config *bl = &panel->bl_config;
	struct hbm_data *hbm = bl->hbm;

	if (!hbm)
		return 0;

	if (hbm_mode < 0 || hbm_mode >= HBM_MODE_MAX)
		return -EINVAL;
	if (hbm_mode == panel->hbm_mode)
		return 0;

	if (hbm_mode == HBM_MODE_SV && !panel->hbm_sv_enabled) {
		pr_warn("hbmsv is disabled\n");
		return -EINVAL;
	}

	if ((dsi_backlight_get_dpms(bl) != SDE_MODE_DPMS_ON) ||
		panel->vr_mode) {
		pr_err("[%s] Backlight in incompatible state, HBM changes not allowed\n",
			panel->name);
		return -EINVAL;
	}

	if (hbm_mode == HBM_MODE_SV)
		mod_delayed_work(system_wq, &panel->hanghandler_work,
				 msecs_to_jiffies(HBM_SV_MAX_MS));
	else
		cancel_delayed_work(&panel->hanghandler_work);

	panel->hbm_pending_irc_on =
		(panel->hbm_mode == HBM_MODE_SV && hbm_mode == HBM_MODE_OFF);

	hbm->cur_range = HBM_RANGE_MAX;

	if (hbm_mode == HBM_MODE_SV) {
		int rc = dsi_panel_bl_update_irc(bl, false);

		if (rc != 0 && rc != -EOPNOTSUPP)
			pr_err("[%s] failed to disable IRC, rc=%d\n",
				panel->name, rc);
	} else if (hbm_mode == HBM_MODE_ON && panel->hbm_mode == HBM_MODE_SV) {
		int rc = dsi_panel_bl_update_irc(bl, true);

		if (rc != 0 && rc != -EOPNOTSUPP)
			pr_err("[%s] failed to enable IRC, rc=%d\n",
				panel->name, rc);
	}

	panel->hbm_mode = hbm_mode;

	/*
	 * When HBM exit is requested, send HBM exit commands immediately to
	 * avoid conflict with subsequent backlight ops.
	 */
	if (hbm_mode == HBM_MODE_OFF) {
		int rc;

		dsi_backlight_hbm_dimming_start(bl,
			hbm->exit_num_dimming_frames,
			&hbm->exit_dimming_stop_cmd);

		rc = dsi_panel_cmd_set_transfer(panel, &hbm->exit_cmd);
		if (rc)
			pr_err("[%s] failed to send HBM exit cmd, rc=%d\n",
				panel->name, rc);
	}

	if (bl->bl_device)
		sysfs_notify(&bl->bl_device->dev.kobj, NULL, "state");

	return 0;
}

int dsi_panel_update_hbm(struct dsi_panel *panel, enum hbm_mode_type hbm_mode)
{
	int rc;

	if (!panel)
		return -EINVAL;

	if (!panel->bl_config.hbm)
		return 0;

	mutex_lock(&panel->panel_lock);
	rc = dsi_panel_update_hbm_locked(panel, hbm_mode);
	mutex_unlock(&panel->panel_lock);
	if (rc)
		return rc;

	return backlight_update_status(panel->bl_config.bl_device);
}

enum hbm_mode_type dsi_panel_get_hbm(struct dsi_panel *panel)
{
	return panel ? panel->hbm_mode : HBM_MODE_OFF;
}

static void dsi_panel_hbmsv_hanghandler_work(struct work_struct *work)
{
	struct dsi_panel *panel =
		container_of(work, struct dsi_panel, hanghandler_work.work);

	pr_warn("hbmsv hang handler\n");
	panel->hbm_sv_enabled = false;
	dsi_panel_update_hbm(panel, HBM_MODE_OFF);
}

/* ---- Vendor info: serial number / extinfo -------------------------------- */

static int dsi_panel_create_sn_buf(struct dsi_panel *panel)
{
	struct dsi_panel_vendor_info *const vendor_info = &panel->vendor_info;
	struct dsi_panel_sn_location *const location = &vendor_info->location;
	u8 *tmp_sn_buf;

	if (!location->addr || !location->sn_length)
		return -EINVAL;

	/* bin2hex(): buf[0] = 0x01 -> sn[0] = '0', sn[1] = '1' */
	tmp_sn_buf = kmalloc(location->sn_length * 2 + 1, GFP_KERNEL);
	if (!tmp_sn_buf)
		return -ENOMEM;

	mutex_lock(&panel->panel_lock);
	if (!vendor_info->sn) {
		vendor_info->is_sn = false;
		vendor_info->sn = tmp_sn_buf;
	} else {
		kfree(tmp_sn_buf);
	}
	mutex_unlock(&panel->panel_lock);

	return 0;
}

int dsi_panel_get_sn(struct dsi_panel *panel)
{
	struct dsi_panel_vendor_info *const vendor_info = &panel->vendor_info;
	struct dsi_panel_sn_location *const location = &vendor_info->location;
	ssize_t rc = 0;
	u32 read_size;
	ssize_t read_back_size;
	u8 *buf;

	if (!panel || !panel->panel_initialized)
		return -EINVAL;

	if (!vendor_info->sn)
		return 0;

	read_size = location->start_byte + location->sn_length;
	buf = kmalloc(read_size, GFP_KERNEL);
	if (!buf)
		return -ENOMEM;

	mutex_lock(&panel->panel_lock);
	read_back_size = mipi_dsi_dcs_read(&panel->mipi_device, location->addr,
					   buf, read_size);
	if (read_back_size == read_size) {
		bin2hex(vendor_info->sn, &buf[location->start_byte],
			location->sn_length);
		vendor_info->sn[location->sn_length * 2] = '\0';
		vendor_info->is_sn = true;
	} else {
		rc = -EINVAL;
		pr_err("failed to read: addr=0x%X, read_back_size=%zd, read_size=%u\n",
		       location->addr, read_back_size, read_size);
	}
	mutex_unlock(&panel->panel_lock);

	kfree(buf);
	return rc;
}

static int dsi_panel_parse_sn_location(struct dsi_panel *panel,
				       struct device_node *of_node)
{
	struct dsi_panel_vendor_info *const vendor_info = &panel->vendor_info;
	u32 array[3] = {0};
	int rc, len;

	len = of_property_count_u32_elems(of_node,
			"google,mdss-dsi-panel-sn-location");
	if (len != 3)
		return -EINVAL;

	rc = of_property_read_u32_array(of_node,
			"google,mdss-dsi-panel-sn-location", array, len);
	if (rc || !array[0] || !array[2])
		return -EINVAL;

	vendor_info->location.addr = array[0];
	vendor_info->location.start_byte = array[1];
	vendor_info->location.sn_length = array[2];

	return 0;
}

static void dsi_panel_release_vendor_info(struct dsi_panel *panel)
{
	struct dsi_panel_vendor_info *const vendor_info = &panel->vendor_info;

	mutex_lock(&panel->panel_lock);
	kfree(vendor_info->sn);
	vendor_info->sn = NULL;
	vendor_info->is_sn = false;

	vendor_info->extinfo_loc_length = 0;
	vendor_info->extinfo_length = 0;
	vendor_info->extinfo_read = 0;
	kfree(vendor_info->extinfo_loc);
	vendor_info->extinfo_loc = NULL;
	kfree(vendor_info->extinfo);
	vendor_info->extinfo = NULL;
	mutex_unlock(&panel->panel_lock);
}

int dsi_panel_get_vendor_extinfo(struct dsi_panel *panel)
{
	struct dsi_panel_vendor_info *const vendor_info = &panel->vendor_info;
	char buffer[128];
	size_t bytes = 0;
	u32 read_addr, read_start, read_len, dsi_read_len;
	int i, rc = 0;

	mutex_lock(&panel->panel_lock);

	for (i = 0; i < vendor_info->extinfo_loc_length; i += 3) {
		read_addr  = vendor_info->extinfo_loc[i];
		read_start = vendor_info->extinfo_loc[i + 1];
		read_len   = vendor_info->extinfo_loc[i + 2];

		/* size of the entire DSI read, starting from byte zero */
		dsi_read_len = read_start + read_len;

		if (dsi_read_len > sizeof(buffer)) {
			pr_err("Read is too large for buffer.\n");
			rc = -EINVAL;
			goto error;
		} else if (read_len > vendor_info->extinfo_length - bytes) {
			pr_err("Ran out of space reading extinfo data.\n");
			rc = -EINVAL;
			goto error;
		}

		rc = mipi_dsi_dcs_read(&panel->mipi_device, read_addr,
				       buffer, dsi_read_len);
		if (rc < 0) {
			pr_err("mipi_dsi_dcs_read failed with rc=%d.\n", rc);
			goto error;
		}

		memcpy(&vendor_info->extinfo[bytes], &buffer[read_start],
		       read_len);
		bytes += read_len;
	}

	vendor_info->extinfo_read = bytes;
	rc = 0;

error:
	if (rc < 0) {
		pr_err("Failed to read vendor extinfo. Freeing extinfo memory.\n");
		vendor_info->extinfo_loc_length = 0;
		vendor_info->extinfo_length = 0;
		vendor_info->extinfo_read = 0;
		kfree(vendor_info->extinfo_loc);
		vendor_info->extinfo_loc = NULL;
		kfree(vendor_info->extinfo);
		vendor_info->extinfo = NULL;
	}

	mutex_unlock(&panel->panel_lock);
	return rc;
}

static int dsi_panel_parse_vendor_extinfo_location(struct dsi_panel *panel,
						   struct device_node *of_node)
{
	u32 extinfo_location[24];
	int size_bytes = 0, loc_length;
	int extinfo_length = 0;
	int i, rc;

	if (!of_get_property(of_node, "google,mdss-dsi-panel-vendor-extinfo-loc",
			     &size_bytes))
		return 0;	/* optional */

	loc_length = size_bytes / 4;
	if (size_bytes > sizeof(extinfo_location)) {
		pr_err("Length (%d) is larger than allocated (%zu).\n",
		       size_bytes, sizeof(extinfo_location));
		return -EINVAL;
	} else if (size_bytes % 4 != 0 || loc_length % 3 != 0) {
		pr_err("Size (%d) is not 32-bit aligned and/or the length (%d) is not divisible by 3.\n",
		       size_bytes, loc_length);
		return -EINVAL;
	}

	rc = of_property_read_u32_array(of_node,
			"google,mdss-dsi-panel-vendor-extinfo-loc",
			extinfo_location, loc_length);
	if (rc)
		return rc;

	/* address, start byte, length */
	for (i = 0; i < loc_length; i += 3)
		extinfo_length += extinfo_location[i + 2];

	panel->vendor_info.extinfo_loc = kmemdup(extinfo_location, size_bytes,
						 GFP_KERNEL);
	panel->vendor_info.extinfo = kzalloc(extinfo_length, GFP_KERNEL);
	if (!panel->vendor_info.extinfo_loc || !panel->vendor_info.extinfo) {
		kfree(panel->vendor_info.extinfo_loc);
		panel->vendor_info.extinfo_loc = NULL;
		kfree(panel->vendor_info.extinfo);
		panel->vendor_info.extinfo = NULL;
		return -ENOMEM;
	}
	panel->vendor_info.extinfo_loc_length = loc_length;
	panel->vendor_info.extinfo_length = extinfo_length;

	return 0;
}

static void dsi_panel_parse_vendor_info(struct dsi_panel *panel,
					struct device_node *of_node)
{
	struct dsi_panel_vendor_info *const vendor_info = &panel->vendor_info;
	int rc;

	vendor_info->name = of_get_property(of_node,
				"google,mdss-dsi-panel-vendor", NULL);
	if (!vendor_info->name) {
		vendor_info->name = DSI_PANEL_VENDOR_DEFAULT_LABEL;
		return;
	}

	rc = dsi_panel_parse_sn_location(panel, of_node);
	if (rc)
		pr_err("[%s] failed to parse the parameter for SN, rc=%d\n",
			panel->name, rc);
	else
		dsi_panel_create_sn_buf(panel);

	rc = dsi_panel_parse_vendor_extinfo_location(panel, of_node);
	if (rc)
		pr_err("[%s] failed to parse the extended panel info, rc=%d\n",
			panel->name, rc);
}

/* ---- panel_info sysfs (as msm-4.14 sde_kms.c) ---------------------------- */

static struct class *panel_info_class;

static ssize_t panel_vendor_name_show(struct device *dev,
				      struct device_attribute *attr, char *buf)
{
	struct dsi_panel *panel = dev_get_drvdata(dev);

	if (!panel || !panel->vendor_info.name)
		return 0;

	return scnprintf(buf, PAGE_SIZE, "%s\n", panel->vendor_info.name);
}

static ssize_t serial_number_show(struct device *dev,
				  struct device_attribute *attr, char *buf)
{
	struct dsi_panel *panel = dev_get_drvdata(dev);

	if (!panel || !panel->vendor_info.is_sn)
		return 0;

	return scnprintf(buf, PAGE_SIZE, "%s\n", panel->vendor_info.sn);
}

static ssize_t panel_extinfo_show(struct device *dev,
				  struct device_attribute *attr, char *buf)
{
	struct dsi_panel *panel = dev_get_drvdata(dev);
	const struct dsi_panel_vendor_info *vendor_info;
	int i, written = 0;

	if (unlikely(!panel))
		return -EINVAL;

	vendor_info = &panel->vendor_info;
	if (!vendor_info->extinfo_read)
		return 0;

	mutex_lock(&panel->panel_lock);
	for (i = 0; i < vendor_info->extinfo_read && written < PAGE_SIZE; i++)
		written += scnprintf(buf + written, PAGE_SIZE - written,
				     "0x%02X ", vendor_info->extinfo[i]);
	mutex_unlock(&panel->panel_lock);
	if (!written)
		return -EFAULT;
	/* replace last space with a line return */
	buf[written - 1] = '\n';

	return written;
}

static struct device_attribute dev_attr_panel_vendor_name =
			__ATTR_RO_MODE(panel_vendor_name, 0400);
static struct device_attribute dev_attr_serial_number =
			__ATTR_RO_MODE(serial_number, 0400);
static struct device_attribute dev_attr_panel_ext_info =
			__ATTR_RO_MODE(panel_extinfo, 0400);

static struct attribute *panel_info_dev_attrs[] = {
	&dev_attr_panel_vendor_name.attr,
	&dev_attr_serial_number.attr,
	&dev_attr_panel_ext_info.attr,
	NULL
};

static const struct attribute_group panel_info_dev_group = {
	.attrs = panel_info_dev_attrs,
};

static const struct attribute_group *panel_info_dev_groups[] = {
	&panel_info_dev_group,
	NULL
};

int dsi_panel_info_dev_create(struct dsi_panel *panel, struct device *parent)
{
	static int panel_count;

	if (panel->panel_info_dev)
		return 0;

	if (!panel_info_class) {
		panel_info_class = class_create(THIS_MODULE,
						PANEL_INFO_CLASS_NAME);
		if (IS_ERR(panel_info_class)) {
			panel_info_class = NULL;
			return -EINVAL;
		}
	}

	panel->panel_info_dev = device_create_with_groups(panel_info_class,
			parent, 0, panel, panel_info_dev_groups,
			"panel%d", panel_count);
	if (IS_ERR(panel->panel_info_dev)) {
		panel->panel_info_dev = NULL;
		return -EINVAL;
	}
	panel_count++;

	return 0;
}

void dsi_panel_info_dev_destroy(struct dsi_panel *panel)
{
	if (panel->panel_info_dev) {
		device_unregister(panel->panel_info_dev);
		panel->panel_info_dev = NULL;
	}
}

/* ---- panel get/put hooks ------------------------------------------------ */

static void dsi_panel_parse_vr_cmds(struct dsi_panel *panel,
				    struct device_node *of_node)
{
	struct device_node *timings, *timing;

	/* the VR commands live in the (single) timing node on b1c1 */
	timings = of_get_child_by_name(of_node, "qcom,mdss-dsi-display-timings");
	if (!timings)
		return;

	timing = of_get_next_child(timings, NULL);
	if (timing) {
		dsi_panel_parse_dt_cmd_set(timing, "qcom,mdss-dsi-vr-command",
			"qcom,mdss-dsi-vr-command-state", &panel->vr_cmd);
		dsi_panel_parse_dt_cmd_set(timing, "qcom,mdss-dsi-novr-command",
			"qcom,mdss-dsi-novr-command-state", &panel->novr_cmd);
		of_node_put(timing);
	}
	of_node_put(timings);
}

int dsi_panel_google_get(struct dsi_panel *panel, struct device_node *of_node)
{
	int rc;

	panel->hbm_mode = HBM_MODE_OFF;
	INIT_DELAYED_WORK(&panel->hanghandler_work,
			  dsi_panel_hbmsv_hanghandler_work);

	dsi_panel_parse_vendor_info(panel, of_node);
	dsi_panel_parse_vr_cmds(panel, of_node);

	rc = dsi_panel_bl_parse_config(panel->parent, &panel->bl_config);
	if (rc)
		pr_err("[%s] failed to parse backlight config, rc=%d\n",
		       panel->name, rc);

	return rc;
}

void dsi_panel_google_put(struct dsi_panel *panel)
{
	cancel_delayed_work_sync(&panel->hanghandler_work);
	dsi_panel_info_dev_destroy(panel);
	dsi_panel_free_cmd_set(&panel->vr_cmd);
	dsi_panel_free_cmd_set(&panel->novr_cmd);
	dsi_panel_release_vendor_info(panel);
}

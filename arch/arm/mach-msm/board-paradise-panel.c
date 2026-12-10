/*
 * Copyright (C) 2008 HTC Corporation.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/leds.h>
#include <linux/clk.h>
#include <linux/err.h>
#include <asm/io.h>
#include <asm/gpio.h>
#include <asm/mach-types.h>
#include <mach/msm_fb.h>
#include <mach/vreg.h>
#include <mach/msm_panel.h>
#ifdef CONFIG_HTC_PWRSINK
#include <mach/htc_pwrsink.h>
#endif
#include "proc_comm.h"
#include "devices.h"
#include "board-paradise.h"

#if 0
#define B(s...) printk("[panel]"s)
#else
#define B(s...) do {} while(0)
#endif

static struct vreg *vreg_lcm_2v85, *vreg_lcm_2v6;

struct lcm_va_cmd lcm_init_seq[] = {
	CMD_VECT(0xf0,  0, 0x5a, 0x00, 0x00, 0x00),
	CMD_VECT(0xf3,  0, 0x00, 0x00, 0x00, 0x00),
	CMD_VECT(0xf1,  0, 0x5a, 0x00, 0x00, 0x00),
	CMD_VECT(0xff,  0, 0x00, 0x00, 0x00, 0x40),
	CMD_VECT(0x11, 10, 0x00, 0x00, 0x00, 0x00),

	CMD_VECT(0xf3,  0, 0x01, 0x00, 0x00, 0x0a, 0x33, 0x7f, 0x66, 0x2c),
	CMD_VECT(0xf4,  0, 0x71, 0x71, 0x6a, 0x6a, 0x44, 0x00, 0x00, 0x00),
	CMD_VECT(0xf5, 10, 0x00, 0x00, 0x00, 0x03),
	CMD_VECT(0xf3,  5, 0x03, 0x00, 0x00, 0x0a, 0x33, 0x7f, 0x66, 0x2c),
	CMD_VECT(0xff,  5, 0x00, 0x00, 0x00, 0x60),

	CMD_VECT(0xf3, 10, 0x07, 0x00, 0x00, 0x0a, 0x33, 0x7f, 0x66, 0x2c),
	CMD_VECT(0xff, 10, 0x00, 0x00, 0x00, 0x70),
	CMD_VECT(0xf3, 10, 0x0f, 0x00, 0x00, 0x0a, 0x33, 0x7f, 0x66, 0x2c),
	CMD_VECT(0xff, 10, 0x00, 0x00, 0x00, 0x78),
	CMD_VECT(0xf3, 20, 0x1f, 0x00, 0x00, 0x0a, 0x33, 0x7f, 0x66, 0x2c),

	CMD_VECT(0xf3, 30, 0x3f, 0x00, 0x00, 0x0a, 0x33, 0x7f, 0x66, 0x2c),
	CMD_VECT(0xf6,  0, 0x00, 0x08, 0x00, 0x00),
	CMD_VECT(0xf5, 10, 0x02, 0x00, 0x05, 0x00, 0x00, 0x1f, 0x00, 0x00),
	CMD_VECT(0x2a,  0, 0x00, 0x00, 0x00, 0xef),
	CMD_VECT(0x2b,  0, 0x00, 0x00, 0x01, 0x8f),

	CMD_VECT(0xf7, 0, 0x00, 0x27, 0x06, 0x16, 0x1d, 0x1b, 0x1b, 0x1e,
			0x25, 0x28, 0x2c, 0x07, 0x00, 0x22, 0x23, 0x00),
	CMD_VECT(0xf8, 30, 0x27, 0x00, 0x06, 0x16, 0x1d, 0x1b, 0x1b, 0x1e,
			0x25, 0x28, 0x2c, 0x07, 0x00, 0x22, 0x20, 0x00),

	CMD_VECT(0xf1,  0, 0x00, 0x00, 0x00, 0x00),
	CMD_VECT(0xf3, 30, 0x7f, 0x00, 0x00, 0x0a, 0x22, 0x7f, 0x66, 0x2c),
	CMD_VECT(0x3a,  0, 0x06, 0x00, 0x00, 0x00),
	CMD_VECT(0x36,  0, 0x48, 0x00, 0x00, 0x00),
	CMD_VECT(0x29,  0, 0x00, 0x00, 0x00, 0x00),
	CMD_VECT(0x35,  0, 0x00, 0x00, 0x00, 0x00),
	CMD_VECT(0xf2, 0, 0x16, 0x16, 0x03, 0x14, 0x14, 0x14, 0x14, 0x10,
			0x00, 0x16, 0x16, 0x00),
};

struct lcm_va_cmd bl_on_seq[] = {
	CMD_VECT(0x53, 0, 0x2c, 0x00, 0x00, 0x00),
	CMD_VECT(0xcd, 0, 0x63, 0x14, 0x00, 0x00),
	CMD_VECT(0x51, 0, 0xff, 0x00, 0x00, 0x00),
};

struct lcm_va_cmd lcm_off_seq[] = {
	CMD_VECT(0x53,  0, 0x53, 0x00, 0x00, 0x00),
	CMD_VECT(0xd9,  0, 0x04, 0x00, 0x00, 0x00),
	CMD_VECT(0x10, 120, 0x00, 0x00, 0x00, 0x00),
};

u8 pwm_wintek[] = {30, 34, 45, 61, 81, 108, 145, 182, 219, 255};

static void process_mddi_table(struct msm_mddi_client_data *client_data,
		struct lcm_va_cmd *table, ssize_t count)
{
	struct lcm_va_cmd *pcmd = NULL;

	BUG_ON(!client_data);
	BUG_ON(!table);
	BUG_ON(!count);

	for (pcmd = table; pcmd < table + count; pcmd++) {
		client_data->remote_write_vals(client_data, pcmd->value,
				pcmd->reg, pcmd->size);
		if (pcmd->delay)
			hr_msleep(pcmd->delay);
	}
}

static void paradise_mddi_power_client(struct msm_mddi_client_data *cdata,
		int on)
{
	B("%s(%d): enter.\n", __func__, on);

        if(on) {
                gpio_set_value(PARADISE_MDDI_RSTz, 0);
                vreg_enable(vreg_lcm_2v85);
                vreg_enable(vreg_lcm_2v6);
                hr_msleep(23);
                gpio_set_value(PARADISE_MDDI_RSTz, 1);
                hr_msleep(2);
        } else {
                gpio_set_value(PARADISE_MDDI_RSTz, 0);
                hr_msleep(120);
                vreg_disable(vreg_lcm_2v85);
                vreg_disable(vreg_lcm_2v6);
        }
}

static int paradise_mddi_client_init(
		struct msm_mddi_bridge_platform_data *bridge_data,
		struct msm_mddi_client_data *client_data)
{
	B("%s: enter.\n", __func__);

	client_data->auto_hibernate(client_data, 0);
	process_mddi_table(client_data, lcm_init_seq, ARRAY_SIZE(lcm_init_seq));
	client_data->auto_hibernate(client_data, 1);

	return 0;
}

static int paradise_mddi_client_uninit(
		struct msm_mddi_bridge_platform_data *bridge_data,
		struct msm_mddi_client_data *client_data)
{
	B("%s: enter.\n", __func__);

	client_data->auto_hibernate(client_data, 0);
	process_mddi_table(client_data, lcm_off_seq, ARRAY_SIZE(lcm_off_seq));
	client_data->auto_hibernate(client_data, 1);

	return 0;
}

static int paradise_panel_unblank(
		struct msm_mddi_bridge_platform_data *bridge_data,
		struct msm_mddi_client_data *client_data)
{
	return 0;
}

static int paradise_panel_blank(
		struct msm_mddi_bridge_platform_data *bridge_data,
		struct msm_mddi_client_data *client_data)
{
	B("%s\n", __func__);
	return 0;
}

static int
paradise_panel_shrink(int brightness)
{
	if (brightness <= 143) {
		if (brightness <= 30)
			brightness = 8;
		else
			brightness = 120 * (brightness - 30) / 113 + 8;
	} else
		brightness = 121 * (brightness - 143) / 112 + 134;

        return brightness;
}

static int paradise_panel_shutdown(
		struct msm_mddi_bridge_platform_data *bridge_data,
		struct msm_mddi_client_data *client_data)
{
	B("%s\n", __func__);
	paradise_mddi_client_uninit(bridge_data, client_data);
	paradise_mddi_power_client(client_data, 0);
	return 0;
}


static struct lcm_va_cmd lcm_adjust_seq[] = {
       CMD_VECT(0x2a, 0, 0x00, 0x00, 0x00, 0xef),
       CMD_VECT(0x2b, 0, 0x00, 0x00, 0x01, 0x8f),
};

static void
paradise_panel_adjust(struct msm_mddi_client_data *client_data)
{
	B("%s\n", __func__);
	client_data->auto_hibernate(client_data, 0);
	process_mddi_table(client_data, lcm_adjust_seq,
		ARRAY_SIZE(lcm_adjust_seq));
	client_data->auto_hibernate(client_data, 1);
}

struct lcm_va_cmd lcm_cabc_seq[] = {
	CMD_VECT(0xcb, 0, 0x03, 0x00, 0x00, 0x00),
	CMD_VECT(0xcd, 0, 0x63, 0x14, 0x00, 0x00),
	CMD_VECT(0xca, 0, 0x80, 0x00, 0x20, 0x00),
	CMD_VECT(0xcc, 0, 0x3c, 0x01, 0xaf, 0x00, 0xef, 0x00, 0x00, 0x00),
	CMD_VECT(0x53, 0, 0x2c, 0x00, 0x00, 0x00),
};

static int paradise_change_cabcmode(
       struct msm_mddi_client_data *client_data, int mode, u8 dimming)
{
	uint8_t cabc[4] = {0x00, 0x00, 0x00, 0x00};

	B("%s, mode=%d, dimming=%d\n", __func__, mode, dimming);

	if(mode == 3) cabc[0] = 0x03;

	client_data->auto_hibernate(client_data, 0);
	client_data->remote_write_vals(client_data, cabc, 0x55, 4);
	process_mddi_table(client_data, lcm_cabc_seq, ARRAY_SIZE(lcm_cabc_seq));
	client_data->auto_hibernate(client_data, 1);
	return 0;
}

static void paradise_fixup(uint16_t *mfr_name, uint16_t *product_code)
{
	*mfr_name = 0x0101;
	*product_code = 0x04d1;
}

static struct resource resources_msm_fb[] = {
	{
		.start = MSM_FB_BASE,
		.end = MSM_FB_BASE + MSM_FB_SIZE - 1,
		.flags = IORESOURCE_MEM,
	},
};

static struct msm_mddi_bridge_platform_data samsung_client_data = {
	.init = paradise_mddi_client_init,
	.uninit = paradise_mddi_client_uninit,
	.blank = paradise_panel_blank,
	.unblank = paradise_panel_unblank,
	.adjust = paradise_panel_adjust,
	.shutdown = paradise_panel_shutdown,
	.fb_data = {
		.xres = 240,
		.yres = 400,
		.width = 39,
		.height = 65,
		.output_format = 0,
	},
};

static struct msm_mddi_platform_data paradise_pdata = {
	.clk_rate = 85000000,
	.power_client = paradise_mddi_power_client,
	.fixup = paradise_fixup,
	.fb_resource = resources_msm_fb,
	.num_clients = 1,
	.client_platform_data = {
		{
			.product_id = (0x0101 << 16 | 0x04d1),
			.name = "mddi_c_0101_04d1",
			.id = 0,
			.client_data = &samsung_client_data,
			.clk_rate = 0,
		},
	},
};

int __init paradise_panel_init(void)
{
	int rc;
	struct panel_data *config = &samsung_client_data.panel_conf;

	if (!machine_is_paradise())
		return -1;

	B("paradise_panel_init");

	vreg_lcm_2v85 = vreg_get(0, "gp4");
	if (IS_ERR(vreg_lcm_2v85))
		return PTR_ERR(vreg_lcm_2v85);
	vreg_lcm_2v6 = vreg_get(0, "rfrx2");
	if (IS_ERR(vreg_lcm_2v6))
		return PTR_ERR(vreg_lcm_2v6);

	rc = platform_device_register(&msm_device_mdp);
	if (rc)
		return rc;

	config->caps = MSMFB_CAP_CABC;
	config->pwm = pwm_wintek;
	config->min_level = 0;
	config->shrink = 1;
	config->shrink_br = paradise_panel_shrink;
	config->change_cabcmode = paradise_change_cabcmode;

	msm_device_mddi0.dev.platform_data = &paradise_pdata;
	rc = platform_device_register(&msm_device_mddi0);
	if (rc)
		return rc;

	return 0;
}

device_initcall(paradise_panel_init);

/* arch/arm/mach-msm/board-liberty-paradise.c
 * Copyright (C) 2009 HTC Corporation.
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

#include <linux/platform_device.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/gpio_event.h>
#include <linux/keyreset.h>
#include <asm/mach-types.h>

#include <mach/board_htc.h>

#include "board-paradise.h"
#include "proc_comm.h"

static char *keycaps = "--qwerty";
#undef MODULE_PARAM_PREFIX
#define MODULE_PARAM_PREFIX "board_paradise."

module_param_named(keycaps, keycaps, charp, 0);

static unsigned int paradise_col_gpios[] = {
	PARADISE_GPIO_Q_KP_MKOUT0,
	PARADISE_GPIO_Q_KP_MKOUT1,
	PARADISE_GPIO_Q_KP_MKOUT2,
	PARADISE_GPIO_Q_KP_MKOUT3,
	PARADISE_GPIO_Q_KP_MKOUT4,
	PARADISE_GPIO_Q_KP_MKOUT5,
	PARADISE_GPIO_Q_KP_MKOUT6,
};

static unsigned int paradise_row_gpios[] = {
	PARADISE_GPIO_Q_KP_MKIN0_1,
	PARADISE_GPIO_Q_KP_MKIN1_1,
	PARADISE_GPIO_Q_KP_MKIN2_1,
	PARADISE_GPIO_Q_KP_MKIN3_1,
	PARADISE_GPIO_Q_KP_MKIN4_1,
	PARADISE_GPIO_Q_KP_MKIN5_1,
	PARADISE_GPIO_Q_KP_MKIN6_1,
};

#define KEYMAP_INDEX(col, row) ((col)*ARRAY_SIZE(paradise_row_gpios) + (row))

/* Anthony_Chang, if Key Value is KEY_F13 ~ KEY_F24, the mean is steal key */
static unsigned short paradise_keymap[ARRAY_SIZE(paradise_col_gpios) *
					ARRAY_SIZE(paradise_row_gpios)] = {
	[KEYMAP_INDEX(0, 0)] = KEY_W,
	[KEYMAP_INDEX(0, 1)] = KEY_O,
	[KEYMAP_INDEX(0, 2)] = KEY_H,
	[KEYMAP_INDEX(0, 3)] = KEY_Z,
	[KEYMAP_INDEX(0, 4)] = KEY_RIGHT,
	[KEYMAP_INDEX(0, 5)] = KEY_UP,
	[KEYMAP_INDEX(0, 6)] = KEY_Q,

	[KEYMAP_INDEX(1, 0)] = KEY_E,
	[KEYMAP_INDEX(1, 1)] = KEY_P,
	[KEYMAP_INDEX(1, 2)] = KEY_J,
	[KEYMAP_INDEX(1, 3)] = KEY_X,
	[KEYMAP_INDEX(1, 4)] = KEY_ENTER,
	[KEYMAP_INDEX(1, 5)] = KEY_LEFT,
	[KEYMAP_INDEX(1, 6)] = KEY_QUESTION,

	[KEYMAP_INDEX(2, 0)] = KEY_R,
	[KEYMAP_INDEX(2, 1)] = KEY_EMAIL, 	/* @ */
	[KEYMAP_INDEX(2, 2)] = KEY_K,
	[KEYMAP_INDEX(2, 3)] = KEY_C,
	[KEYMAP_INDEX(2, 4)] = KEY_LEFTALT,
	[KEYMAP_INDEX(2, 5)] = KEY_DOWN,
	[KEYMAP_INDEX(2, 6)] = KEY_HOME,

	[KEYMAP_INDEX(3, 0)] = KEY_T,
	[KEYMAP_INDEX(3, 1)] = KEY_S,
	[KEYMAP_INDEX(3, 2)] = KEY_L,
	[KEYMAP_INDEX(3, 3)] = KEY_V,
	[KEYMAP_INDEX(3, 4)] = KEY_A,
	[KEYMAP_INDEX(3, 5)] = KEY_DOT,
	[KEYMAP_INDEX(3, 6)] = KEY_VOLUMEUP,

	[KEYMAP_INDEX(4, 0)] = KEY_Y,
	[KEYMAP_INDEX(4, 1)] = KEY_D,
	[KEYMAP_INDEX(4, 2)] = KEY_APOSTROPHE,
	[KEYMAP_INDEX(4, 3)] = KEY_B,
	[KEYMAP_INDEX(4, 4)] = KEY_COMMA, 	/* , */
	[KEYMAP_INDEX(4, 5)] = KEY_F14,		/* SEARCH + SYM */
	[KEYMAP_INDEX(4, 6)] = KEY_VOLUMEDOWN,

	[KEYMAP_INDEX(5, 0)] = KEY_U,
	[KEYMAP_INDEX(5, 1)] = KEY_F,
	[KEYMAP_INDEX(5, 2)] = KEY_BACKSPACE,
	[KEYMAP_INDEX(5, 3)] = KEY_N,
	[KEYMAP_INDEX(5, 4)] = KEY_MENU,
	/* [KEYMAP_INDEX(5, 5)] = KEY_, */
	[KEYMAP_INDEX(5, 6)] = BTN_MOUSE, 	/* for OJ_ACTION key */

	[KEYMAP_INDEX(6, 0)] = KEY_I,
	[KEYMAP_INDEX(6, 1)] = KEY_G,
	[KEYMAP_INDEX(6, 2)] = KEY_LEFTSHIFT,
	[KEYMAP_INDEX(6, 3)] = KEY_M,
	[KEYMAP_INDEX(6, 4)] = KEY_SPACE,
	/* [KEYMAP_INDEX(6, 5)] = KEY_, */
	/* [KEYMAP_INDEX(6, 6)] = KEY_, */
};

static struct gpio_event_matrix_info paradise_keypad_matrix_info = {
	.info.func = gpio_event_matrix_func,
	.keymap = paradise_keymap,
	.output_gpios = paradise_col_gpios,
	.input_gpios = paradise_row_gpios,
	.noutputs = ARRAY_SIZE(paradise_col_gpios),
	.ninputs = ARRAY_SIZE(paradise_row_gpios),
	.settle_time.tv.nsec = 40 * NSEC_PER_USEC,
	.poll_time.tv.nsec = 20 * NSEC_PER_MSEC,
	.debounce_delay.tv.nsec = 5 * NSEC_PER_MSEC,
	.flags = (GPIOKPF_LEVEL_TRIGGERED_IRQ |
		GPIOKPF_REMOVE_PHANTOM_KEYS |
		GPIOKPF_PRINT_UNMAPPED_KEYS /* |
		GPIOKPF_PRINT_MAPPED_KEYS */),
};

static struct gpio_event_direct_entry paradise_keypad_nav_map[] = {
	{ PARADISE_GPIO_POWER_KEY,               KEY_POWER    },
};

static struct gpio_event_input_info paradise_keypad_nav_info = {
	.info.func = gpio_event_input_func,
	.flags = GPIOEDF_PRINT_KEYS,
	.type = EV_KEY,
	.debounce_time.tv.nsec = 5 * NSEC_PER_MSEC,
	.keymap = paradise_keypad_nav_map,
	.keymap_size = ARRAY_SIZE(paradise_keypad_nav_map)
};

static struct gpio_event_direct_entry paradise_keypad_switch_map[] = {
	{ PARADISE_GPIO_SLIDING_DET,       SW_LID       }
};

static struct gpio_event_input_info paradise_keypad_switch_info = {
	.info.func = gpio_event_input_func,
#if 1
	.flags = 0 /* GPIOEDF_PRINT_KEYS */,
#else
	.flags = GPIOKPF_ACTIVE_HIGH,
	/* FIXME: since sliding is opened on Paradise barebone system,
	* set the active direction inverse on purpose
	* just for our convenience in current stage.
	*/
#endif
	.type = EV_SW,
	.keymap = paradise_keypad_switch_map,
	.keymap_size = ARRAY_SIZE(paradise_keypad_switch_map)
};

static struct gpio_event_info *paradise_keypad_info[] = {
	&paradise_keypad_matrix_info.info,
	&paradise_keypad_nav_info.info,
	&paradise_keypad_switch_info.info,
};

static struct gpio_event_platform_data paradise_keypad_data = {
	.name = "paradise-keypad-v1",
	.info = paradise_keypad_info,
	.info_count = ARRAY_SIZE(paradise_keypad_info)
};

static struct platform_device paradise_keypad_device = {
	.name = GPIO_EVENT_DEV_NAME,
	.id = 0,
	.dev		= {
		.platform_data	= &paradise_keypad_data,
	},
};

static int paradise_reset_keys_up[] = {
	KEY_VOLUMEUP,
	0
};

static struct keyreset_platform_data paradise_reset_keys_pdata = {
	.keys_up = paradise_reset_keys_up,
	.keys_down = {
		KEY_POWER,
		KEY_VOLUMEDOWN,
		BTN_MOUSE,
		0
	},
};

struct platform_device paradise_reset_keys_device = {
	.name = KEYRESET_NAME,
	.dev.platform_data = &paradise_reset_keys_pdata,
};

int __init paradise_init_keypad(void)
{
	char *get_cid, *get_carrier, *get_keycaps;
	uint8_t cid_len;
	board_get_cid_tag(&get_cid);
	board_get_carrier_tag(&get_carrier);
	board_get_keycaps_tag(&get_keycaps);
	printk(KERN_DEBUG "%s: get CID: %s\n\tCarrier: %s, Keycaps: %s\n",
		__func__, get_cid, get_carrier, get_keycaps);

	if (!system_rev)
		paradise_keymap[KEYMAP_INDEX(5, 5)] = KEY_END;

	cid_len = strlen(get_cid);
	if (cid_len && !strncmp(get_cid, "CWS__001", cid_len)) {
		paradise_keymap[KEYMAP_INDEX(2, 1)] = KEY_F14;		/* SEARCH + EMAIL */
		paradise_keymap[KEYMAP_INDEX(4, 2)] = KEY_EMAIL;	/* @ */
		paradise_keymap[KEYMAP_INDEX(5, 4)] = KEY_HOME;
		paradise_keymap[KEYMAP_INDEX(2, 6)] = KEY_MENU;
		paradise_keymap[KEYMAP_INDEX(1, 6)] = KEY_SLASH;
		paradise_keymap[KEYMAP_INDEX(4, 5)] = KEY_QUESTION;
		paradise_keymap[KEYMAP_INDEX(2, 4)] = KEY_LEFTSHIFT;
		paradise_keymap[KEYMAP_INDEX(6, 2)] = KEY_LEFTALT;
		paradise_keypad_data.name = "paradise-keypad-att-v1";
	}

	if (platform_device_register(&paradise_reset_keys_device))
		printk(KERN_WARNING "%s: register reset key fail\n", __func__);

	return platform_device_register(&paradise_keypad_device);
}


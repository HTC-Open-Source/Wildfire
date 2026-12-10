/* linux/arch/arm/mach-msm/board-paradise.h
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

#ifndef __ARCH_ARM_MACH_MSM_BOARD_PARADISE_H
#define __ARCH_ARM_MACH_MSM_BOARD_PARADISE_H

#include <mach/board.h>

#define MSM_LINUX_BASE1                 0x02E00000
#define MSM_LINUX_SIZE1                 0x0D200000
#define MSM_LINUX_BASE2                 0x20000000
#define MSM_LINUX_SIZE2                 0x07000000

#define MSM_PMEM_MDP_BASE               0x00000000
#define MSM_PMEM_MDP_SIZE               0x00800000

#define MSM_FB_BASE                     0x02D00000
#define MSM_FB_SIZE                     0x9b000

#define MSM_RAM_CONSOLE_BASE            MSM_FB_BASE + MSM_FB_SIZE
#define MSM_RAM_CONSOLE_SIZE            128 * SZ_1K

#define MSM_PMEM_ADSP_BASE              0x27000000
#define MSM_PMEM_ADSP_SIZE              0x00800000

#define MSM_PMEM_CAMERA_BASE            0x27800000
#define MSM_PMEM_CAMERA_SIZE            0x00800000

#define PARADISE_GPIO_USB_ID_PIN          (19)

/* key */
#define PARADISE_GPIO_POWER_KEY         (20)
#define PARADISE_GPIO_Q_KP_MKOUT0       (33)
#define PARADISE_GPIO_Q_KP_MKOUT1       (34)
#define PARADISE_GPIO_Q_KP_MKOUT2       (35)
#define PARADISE_GPIO_Q_KP_MKOUT3       (90)
#define PARADISE_GPIO_Q_KP_MKOUT4       (91)
#define PARADISE_GPIO_Q_KP_MKOUT5       (93)
#define PARADISE_GPIO_Q_KP_MKOUT6       (108)
#define PARADISE_GPIO_Q_KP_MKIN0_1      (21)
#define PARADISE_GPIO_Q_KP_MKIN1_1      (37)
#define PARADISE_GPIO_Q_KP_MKIN2_1      (83)
#define PARADISE_GPIO_Q_KP_MKIN3_1      (92)
#define PARADISE_GPIO_Q_KP_MKIN4_1      (94)
#define PARADISE_GPIO_Q_KP_MKIN5_1      (112)
#define PARADISE_GPIO_Q_KP_MKIN6_1      (114)

/* QWERTY led */
#define PARADISE_GPIO_LED_FN_LED_EN	(111)
#define PARADISE_GPIO_LED_CAP_LED_EN	(121)

#define PARADISE_GPIO_WIFI_IRQ1         (29)
#define PARADISE_GPIO_WIFI_EN           (116)
#define PARADISE_GPIO_SDMC_CD_N         (38)
#define PARADISE_GPIO_SLIDING_DET       (39)

#define PARADISE_MT9T013_CAM_PWDN       (91)
#define PARADISE_GPIO_CABLE_IN1         (18)
#define PARADISE_GPIO_UP_INT            (36)
#define PARADISE_GPIO_CABLE_IN2         (31)
#define PARADISE_GPIO_UART3_RX          (86)
#define PARADISE_GPIO_UART3_TX          (87)
#define PARADISE_GPIO_VCM_PWDN          (1)
#define PARADISE_GPIO_UP_RESET_N        (76)
#define PARADISE_GPIO_PS_HOLD           (25)
#define PARADISE_GPIO_WB_SHUT_DOWN_N    (101)

/* 35mm headset */
#define PARADISE_GPIO_35MM_HEADSET_DET  (41)

#define PARADISE_GPIO_COMPASS_RST_N     (84)
#define PARADISE_GPIO_COMPASS_INT_N     (27)
#define PARADISE_GPIO_GSENSOR_INT_N     (18)
#define PARADISE_PROJECT_NAME           "paradise"
#define PARADISE_LAYOUTS		{ \
		{ {  1,  0, 0}, {  0,  1, 0}, {0, 0,  1} },  \
		{ {  0, -1, 0}, { -1,  0, 0}, {0, 0,  1} },  \
		{ {  0,  1, 0}, { -1,  0, 0}, {0, 0,  1} },  \
		{ {  1,  0, 0}, {  0,  0, 1}, {0, 1,  0} }   \
					}

/* Proximity  */
#define PARADISE_GPIO_PROXIMITY_INT     42
#define PARADISE_GPIO_PROXIMITY_EN      119

#define PARADISE_GPIO_LS_EN             120

/* BT */
#define PARADISE_GPIO_BT_UART1_RTS      (43)
#define PARADISE_GPIO_BT_UART1_CTS      (44)
#define PARADISE_GPIO_BT_UART1_RX       (45)
#define PARADISE_GPIO_BT_UART1_TX       (46)
#define PARADISE_GPIO_BT_RESET_N        (31)
#define PARADISE_GPIO_BT_HOST_WAKE      (17)
#define PARADISE_GPIO_BT_CHIP_WAKE      (0)
#define PARADISE_GPIO_BT_SHUTDOWN_N     (113)

#define PARADISE_MDDI_RSTz              (82)
#define PARADISE_V_VDDE2E_VDD2_GPIO     (0)
//int paradise_init_panel(unsigned int sys_rev);
int paradise_init_mmc(unsigned int);
int __init paradise_init_keypad(void);

//struct sys_device;
unsigned int paradise_get_hwid(void);
unsigned int paradise_get_skuid(void);
unsigned paradise_engineerid(void);
int paradise_is_3M_camera(void);

#endif /* GUARD */

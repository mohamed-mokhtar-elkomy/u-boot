/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * IKR RISC-V board configuration
 */

#ifndef __CONFIG_IKR_H
#define __CONFIG_IKR_H

#include <linux/sizes.h>

#define CFG_SYS_SDRAM_BASE		0x40000000

#define RISCV_SMODE_TIMER_FREQ		10000000

#define BOOT_TARGET_DEVICES(func) \
	func(DHCP, dhcp, na)

#include <config_distro_bootcmd.h>

#define CFG_EXTRA_ENV_SETTINGS \
	"bootcmd=setenv bootargs earlycon=sbi console=ttyIKR0 rdinit=/init; booti ${kernel_addr_r} - ${fdtcontroladdr}\0" \
	"initrd_high=0xffffffffffffffff\0" \
	"kernel_addr_r=0x42000000\0" \
	"kernel_comp_addr_r=0x44000000\0" \
	"kernel_comp_size=0x4000000\0" \
	"fdt_addr_r=0x47000000\0" \
	"scriptaddr=0x47100000\0" \
	"pxefile_addr_r=0x47200000\0" \
	"ramdisk_addr_r=0x47300000\0" \
	"bootargs=earlycon=sbi console=ttyIKR0 rdinit=/init\0" \
	BOOTENV

#endif /* __CONFIG_IKR_H */

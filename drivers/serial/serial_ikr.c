// SPDX-License-Identifier: GPL-2.0+
/*
 * IKR MMIO UART driver
 */

#include <dm.h>
#include <errno.h>
#include <asm/io.h>
#include <serial.h>

#define IKR_UART_DATA_OFFSET	0x0
#define IKR_UART_RXSTS_OFFSET	0x1
#define IKR_UART_TXSTS_OFFSET	0x2
#define IKR_UART_RX_AVAIL	0x1

struct ikr_serial_plat {
	void __iomem *base;
};

static int ikr_serial_putc(struct udevice *dev, const char ch)
{
	struct ikr_serial_plat *plat = dev_get_plat(dev);

	if (readb(plat->base + IKR_UART_TXSTS_OFFSET) != 0)
		return -EAGAIN;

	writeb((u8)ch, plat->base + IKR_UART_DATA_OFFSET);

	return 0;
}

static int ikr_serial_getc(struct udevice *dev)
{
	struct ikr_serial_plat *plat = dev_get_plat(dev);

	if (!(readb(plat->base + IKR_UART_RXSTS_OFFSET) & IKR_UART_RX_AVAIL))
		return -EAGAIN;

	/* Read character and acknowledge RX status. */
	u8 ch = readb(plat->base + IKR_UART_DATA_OFFSET);
	writeb(0, plat->base + IKR_UART_RXSTS_OFFSET);

	return ch;
}

static int ikr_serial_pending(struct udevice *dev, bool input)
{
	struct ikr_serial_plat *plat = dev_get_plat(dev);

	if (input)
		return !!(readb(plat->base + IKR_UART_RXSTS_OFFSET) & IKR_UART_RX_AVAIL);

	return readb(plat->base + IKR_UART_TXSTS_OFFSET) != 0;
}

static int ikr_serial_setbrg(struct udevice *dev, int baudrate)
{
	return 0;
}

static int ikr_serial_of_to_plat(struct udevice *dev)
{
	struct ikr_serial_plat *plat = dev_get_plat(dev);
	fdt_addr_t addr;

	addr = dev_read_addr(dev);
	if (addr == FDT_ADDR_T_NONE)
		return -EINVAL;

	plat->base = (void __iomem *)(uintptr_t)addr;

	return 0;
}

static const struct dm_serial_ops ikr_serial_ops = {
	.putc = ikr_serial_putc,
	.getc = ikr_serial_getc,
	.pending = ikr_serial_pending,
	.setbrg = ikr_serial_setbrg,
};

static const struct udevice_id ikr_serial_ids[] = {
	{ .compatible = "ikr,uart" },
	{ }
};

U_BOOT_DRIVER(serial_ikr) = {
	.name = "serial_ikr",
	.id = UCLASS_SERIAL,
	.of_match = ikr_serial_ids,
	.of_to_plat = ikr_serial_of_to_plat,
	.plat_auto = sizeof(struct ikr_serial_plat),
	.ops = &ikr_serial_ops,
};

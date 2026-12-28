/* detect.c
 *
 * Tells the Japanese phones, which have Sony's CXD224x FeliCa/NFC chip, from the
 * others, which have an NXP one on the same pins. The bootloader sees the same
 * board on both, so one device tree has to list both chips.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2, as
 * published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 */
#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/kernel.h>
#include <linux/mutex.h>
#include <linux/nfc_carillon.h>

#define BD7602_ADDR	0x1e
#define DETECT_TRIES	3

/*
 * The CXD224x always comes with a BD7602 power chip, which answers whenever the
 * phone is on. Reading a register doesn't change anything, and no other tama
 * phone has something at that address.
 */
bool nfc_carillon_present(struct i2c_adapter *adap)
{
	static DEFINE_MUTEX(lock);
	static int present = -1;
	u8 reg = 0, val = 0;
	struct i2c_msg msgs[] = {
		{ .addr = BD7602_ADDR, .len = 1, .buf = &reg },
		{ .addr = BD7602_ADDR, .flags = I2C_M_RD, .len = 1, .buf = &val },
	};
	int i, ret = 0;

	mutex_lock(&lock);
	if (present < 0) {
		for (i = 0; i < DETECT_TRIES; i++) {
			ret = i2c_transfer(adap, msgs, ARRAY_SIZE(msgs));
			if (ret == ARRAY_SIZE(msgs))
				break;
			usleep_range(1000, 2000);
		}
		present = ret == ARRAY_SIZE(msgs);
		pr_info("nfc_carillon: BD7602 %s (%d), NFC chip is %s\n",
			present ? "found" : "not found", ret,
			present ? "CXD224x" : "PN553");
	}
	mutex_unlock(&lock);

	return present;
}

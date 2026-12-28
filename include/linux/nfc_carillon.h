#ifndef _LINUX_NFC_CARILLON_H
#define _LINUX_NFC_CARILLON_H

#include <linux/types.h>

struct i2c_adapter;

#ifdef CONFIG_NFC_CARILLON
/* True on the Japanese phones with Sony's CXD224x instead of the NXP NFC chip */
bool nfc_carillon_present(struct i2c_adapter *adap);
#else
static inline bool nfc_carillon_present(struct i2c_adapter *adap)
{
	return false;
}
#endif

#endif /* _LINUX_NFC_CARILLON_H */

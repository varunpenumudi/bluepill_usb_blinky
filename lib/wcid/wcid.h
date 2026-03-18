#ifndef _INC_WCID_H_
#define _INC_WCID_H_

#include <libopencm3/usb/usbd.h>

void register_wcid_desc(usbd_device *usb_dev);

#endif /* _INC_WCID_H_ */

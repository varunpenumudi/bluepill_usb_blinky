#include "usb_descriptor.h"
#include "libopencm3/stm32/desig.h"

static void put_hex(uint32_t value, char *buf, int len);

#define USB_VID 0xcafe        // Vendor ID
#define USB_PID 0xcafe        // Product ID
#define USB_DEVICE_REL 0x0051 // release 0.5.1

static char serial_num[13];

const char *const usb_desc_strings[4] = {
    "Tutorial",         //  USB Manufacturer
    "Blinky",           //  USB Product
    serial_num,         //  Serial number
    "Blinky Interface", //  Data interface
};

enum usb_strings_index
{ //  Index of USB strings.  Must sync with above, starts from 1.
    USB_STRINGS_MANUFACTURER_ID = 1,
    USB_STRINGS_PRODUCT_ID,
    USB_STRINGS_SERIAL_NUMBER_ID,
    USB_STRINGS_DATA_IF_ID,
};

static const struct usb_interface_descriptor usb_intrfs_descs[]  = {
    {
        .bLength = USB_DT_INTERFACE_SIZE,
        .bDescriptorType = USB_DT_INTERFACE,
        .bInterfaceNumber = INTF_COMM,
        .bAlternateSetting = 0,
        .bNumEndpoints = 0,
        .bInterfaceClass = USB_CLASS_VENDOR,
        .bInterfaceSubClass = 0,
        .bInterfaceProtocol = 0,
        .iInterface = USB_STRINGS_DATA_IF_ID,
        .endpoint = nullptr,
        .extra = nullptr,
        .extralen = 0,
    },
};

static const struct usb_interface usb_intrfs_arr[] = {
    {
        .cur_altsetting = nullptr,
        .num_altsetting = sizeof(usb_intrfs_descs) / sizeof(usb_intrfs_descs[0]),
        .iface_assoc = nullptr,
        .altsetting = usb_intrfs_descs,
    },
};

const struct usb_config_descriptor usb_config_descs[]  = {
    {
        .bLength = USB_DT_CONFIGURATION_SIZE,
        .bDescriptorType = USB_DT_CONFIGURATION ,
        .wTotalLength = 0,
        .bNumInterfaces = sizeof(usb_intrfs_arr) / sizeof(usb_intrfs_arr[0]),
        .bConfigurationValue = 1,
        .iConfiguration = 0,
        .bmAttributes = 0x80,
        .bMaxPower = 0xfa,
        .interface = usb_intrfs_arr,
    },
};

const struct usb_device_descriptor usb_device_desc = {
    .bLength = USB_DT_DEVICE_SIZE,
	.bDescriptorType = USB_DT_DEVICE,
	.bcdUSB = 0x0200,
	.bDeviceClass = USB_CLASS_VENDOR,
	.bDeviceSubClass = 0,
	.bDeviceProtocol = 0,
	.bMaxPacketSize0 = MAX_PACKET_SIZE,
	.idVendor = USB_VID,
	.idProduct = USB_PID,
	.bcdDevice = USB_DEVICE_REL,
	.iManufacturer = USB_STRINGS_MANUFACTURER_ID,
	.iProduct = USB_STRINGS_PRODUCT_ID,
	.iSerialNumber = USB_STRINGS_SERIAL_NUMBER_ID,
	.bNumConfigurations = sizeof(usb_config_descs) / sizeof(usb_config_descs[0]),
};


void usb_init_serial_num()
{
    uint32_t id0 = DESIG_UNIQUE_ID0;
    uint32_t id1 = DESIG_UNIQUE_ID1;
    uint32_t id2 = DESIG_UNIQUE_ID2;

    id0 += id2;

    put_hex(id0, serial_num, 8);
    put_hex(id1, serial_num + 8, 4);
    serial_num[12] = 0;
}

const static char HEX_DIGITS[] = "0123456789ABCDEF";

void put_hex(uint32_t value, char *buf, int len)
{
    for (int idx = 0; idx < len; idx++)
    {
        buf[idx] = HEX_DIGITS[value >> 28];
        value = value << 4;
    }
}
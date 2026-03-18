#include <stdlib.h>
#include <stdio.h>

#include "hal_systick.h"
#include "hal_gpio.h"
#include "usb_descriptor.h"
#include "wcid.h"
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/usb/usbd.h>

usbd_device *usb_device;
uint8_t usbd_control_buffer[256]; 

enum usbd_request_return_codes led_control(
		__unused usbd_device *usbd_dev,
		struct usb_setup_data *req, uint8_t **buf, uint16_t *len,
		__unused usbd_control_complete_callback *complete) 
{

    if (req->bRequest == LED_CONTROL_ID && req->wIndex == 0)
    {
        if (req->wValue == 0)
            gpio_clear(GPIOC, GPIO13);
        else
            gpio_set(GPIOC, GPIO13);

        // no data in response
        *buf = nullptr;
        *len = 0;

        return USBD_REQ_HANDLED;
    }

    return USBD_REQ_NEXT_CALLBACK;
}

void usb_set_config(usbd_device *usbd_dev, __unused uint16_t wValue) 
{
    register_wcid_desc(usbd_dev);
    usbd_register_control_callback(usbd_dev,
                                   USB_REQ_TYPE_VENDOR | USB_REQ_TYPE_INTERFACE,
                                   USB_REQ_TYPE_TYPE | USB_REQ_TYPE_RECIPIENT,
                                   led_control);
}

static void hal_init(void) {
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);
    hal_gpio_init();
    hal_systick_init();

    rcc_periph_clock_enable(RCC_USB); 
    rcc_periph_reset_pulse(RST_USB); 
    
    // Pull USB D+ (A12) low for 80ms to trigger device reenumeration
    gpio_set_mode(GPIOA, GPIO_MODE_OUTPUT_10_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO12);
    gpio_clear(GPIOA, GPIO12);
    hal_delay(80);
    usb_init_serial_num();

    usb_device = usbd_init(
        &st_usbfs_v1_usb_driver,
        &usb_device_desc,
        usb_config_descs,
        usb_desc_strings,
        sizeof(usb_desc_strings) / sizeof(usb_desc_strings[0]),
        usbd_control_buffer,
        sizeof(usbd_control_buffer)
    );
    usbd_register_set_config_callback(usb_device, usb_set_config);
    register_wcid_desc(usb_device);
    nvic_set_priority(NVIC_USB_LP_CAN_RX0_IRQ, 2 << 6);
    nvic_enable_irq(NVIC_USB_LP_CAN_RX0_IRQ);
}

int main(void) {
    hal_init();
    
    while (true);
}


// USB interrupt handler
extern "C" void usb_lp_can_rx0_isr()
{
    usbd_poll(usb_device);
}
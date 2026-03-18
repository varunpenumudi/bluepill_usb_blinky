#ifndef _INC_HAL_GPIO_H_
#define _INC_HAL_GPIO_H_

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>

#define LED_PORT   GPIOC
#define LED_PIN    GPIO13

void hal_gpio_init(void);

#endif /* _INC_HAL_GPIO_H_ */

#ifndef _MY_SYSTICK_H_
#define _MY_SYSTICK_H_

#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>

#define CLOCK_FREQ    (72000000U)
#define SYSTICK_FREQ  (1000U)

extern volatile uint64_t _ms_ticks;

void hal_systick_init(void);
void hal_delay(uint64_t ms);

#endif
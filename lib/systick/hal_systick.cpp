#include "hal_systick.h"

volatile uint64_t _ms_ticks = 0;
void sys_tick_handler(void) {
    _ms_ticks++;
}

void hal_delay(uint64_t ms) {
    uint64_t until = _ms_ticks + ms;
    while (_ms_ticks <= until);
}

void hal_systick_init(void) {
    systick_set_frequency(SYSTICK_FREQ, CLOCK_FREQ);
    systick_counter_enable();
    systick_interrupt_enable();
}
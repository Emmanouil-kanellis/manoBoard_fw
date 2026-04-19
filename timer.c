#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/rcc.h>

#include "timer.h"

static volatile uint32_t ms_ticks = 0;

/* SysTick ISR name must match the libopencm3 vector */
void sys_tick_handler(void)
{
    ms_ticks++;
}

void systick_setup_1ms(void)
{
    /* SysTick clock = AHB (core clock) */
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);

    /* 1ms tick */
    systick_set_reload(rcc_ahb_frequency / 1000 - 1);

    systick_clear();
    systick_interrupt_enable();
    systick_counter_enable();
}

void delay_ms(uint32_t ms)
{
    uint32_t start = ms_ticks;
    while ((ms_ticks - start) < ms) {
        __asm__("wfi"); /* sleep until next tick interrupt */
    }
}

uint32_t timer_read_fast(void){
    return ms_ticks;
}
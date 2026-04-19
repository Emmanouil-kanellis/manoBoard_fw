#ifndef __TIMER_H
#define __TIMER_H

#include <stdint.h>

#define TIMER_DIFF(a, b) (uint32_t)((a) - (b))



void systick_setup_1ms(void);
void delay_ms(uint32_t);
uint32_t timer_read_fast(void);


#endif
#ifndef __GPIO_EXT_H
#define __GPIO_EXT_H

#include <stdint.h>
#include <libopencm3/stm32/gpio.h>

static inline void gpio_port_set_reset(uint32_t gpioport, uint32_t gpios)
{
    GPIO_BSRR(gpioport) = gpios;
}

#endif
#include "matrix.h"
#include "gpio_ext.h" 


#define ROW0 (1U << 13)
#define ROW1 (1U << 14)
#define ROW2 (1U << 15)

#define ROW_MASK (ROW0 | ROW1 | ROW2)

#define COL_MASK    0x07U
#define COL_SHIFT   3U

static inline void short_delay(void)
{
    for (volatile uint32_t i = 0; i < 10U; i++) {
        __asm__("nop");
    }
}

void matrix_scan(matrix_row_t raw[MATRIX_ROWS])
{
    const uint16_t rows[MATRIX_ROWS] = { ROW0, ROW1, ROW2 };

    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        gpio_port_set_reset(GPIOB, (ROW_MASK << 16) | rows[r]);
        short_delay();
        raw[r] = (gpio_port_read(GPIOB) >> COL_SHIFT) & COL_MASK;
        gpio_port_set_reset(GPIOB, ROW_MASK << 16);
    }
}
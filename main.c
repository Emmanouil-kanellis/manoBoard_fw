#include <string.h>

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

#include "timer.h"
#include "matrix.h"
#include "debounce.h"
#include "uart.h"


static matrix_row_t raw[MATRIX_ROWS];
static matrix_row_t previous[MATRIX_ROWS];
static matrix_row_t cooked[MATRIX_ROWS];


static const char keymap[MATRIX_ROWS][MATRIX_COLS] = {
    { 'A', 'B', 'C' },
    { 'D', 'E', 'F' },
    { 'G', 'H', 'I' }
};


static void gpio_setup(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOC);
    /* Enable GPIOB clock */
    rcc_periph_clock_enable(RCC_GPIOB);

    /* NUCLEO-F446RE LD2 is PA5 */
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO5);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO5);

    // gpio_mode_setup(GPIOC, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, GPIO13);


    /* cols output */
    gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO13);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO13);
    gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO14);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO14);
    gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO15);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO15);

    /* PB3 as input with pull-down */
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLDOWN, GPIO3);
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLDOWN, GPIO4);
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLDOWN, GPIO5);

    /*Outputs for debug*/
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO1);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO1);

    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO2);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO2);

    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO3);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO3);

    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO4);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO4);
}


void process_keys(matrix_row_t cooked[])
{
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {

        matrix_row_t changed =
            cooked[row] ^ previous[row];

        while (changed) {

            uint8_t col =
                __builtin_ctz((unsigned int)changed);

            matrix_row_t mask =
                (matrix_row_t)1U << col;

            if (cooked[row] & mask) {
                uart_write("P ");
            } else {
                uart_write("R ");
            }

            uart_write_byte(keymap[row][col]);
            uart_write("\n");

            changed &= (matrix_row_t)(changed - 1U);
        }

        previous[row] = cooked[row];
    }
}

int main(void)
{
    uint32_t last_scan = 0;

    /* Set system clock.
       This is a common, safe choice for F446 (84 MHz core).
       (You can change to 180MHz later, but keep SysTick reload correct.) */
    rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_3V3_84MHZ]);

    gpio_setup();
    systick_setup_1ms();
    uart_init();
    
    memset(cooked, 0, sizeof(cooked));
    
    debounce_init();
    last_scan = timer_read_ms();
    while (1) {

        uint32_t now = timer_read_ms();

        if (now == last_scan) {
            continue;
        }

        last_scan = now;

        matrix_scan(raw);

        if (debounce(raw, cooked)) {
            process_keys(cooked);
        }
    }
}
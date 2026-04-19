#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/cm3/nvic.h>

#include "uart.h"

#define UART_TX_MAX_SZ (128U)

typedef struct {
    volatile uint16_t head;
    volatile uint16_t tail;
    uint8_t data[UART_TX_MAX_SZ];
} uart_ring_t;

static uart_ring_t tx_rb;

static inline uint16_t rb_next(uint16_t v) {
    return (uint16_t)((v + 1U) % UART_TX_MAX_SZ);
}

static inline int rb_empty(const uart_ring_t *rb) {
    return rb->head == rb->tail;
}

static inline int rb_full(const uart_ring_t *rb) {
    return rb_next(rb->head) == rb->tail;
}

void uart_init(void) {
    tx_rb.head = 0;
    tx_rb.tail = 0;

    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_USART2);


    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO2 | GPIO3);

    usart_set_baudrate(USART2, 115200);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_mode(USART2, USART_MODE_TX);   /* TX only for debug */
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);

    nvic_enable_irq(NVIC_USART2_IRQ);

    usart_enable(USART2);

}

void uart_write_byte(uint8_t c)
{
    uint16_t next;

    do {
        next = rb_next(tx_rb.head);
    } while (next == tx_rb.tail);   /* wait if full */

    tx_rb.data[tx_rb.head] = c;
    tx_rb.head = next;

    usart_enable_tx_interrupt(USART2);
}

void uart_write(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            uart_write_byte('\r');
        }
        uart_write_byte((uint8_t)*s++);
    }
}

void uart_write_buf(const uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        uart_write_byte(buf[i]);
    }
}

void usart2_isr(void)
{
    if (usart_get_flag(USART2, USART_SR_TXE)) {
        if (rb_empty(&tx_rb)) {
            usart_disable_tx_interrupt(USART2);
        } else {
            usart_send(USART2, tx_rb.data[tx_rb.tail]);
            tx_rb.tail = rb_next(tx_rb.tail);
        }
    }
}
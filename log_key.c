#include "uart.h"

static void uart_write_u8(uint8_t v)
{
    uart_write_byte((uint8_t)('0' + v));
}

void log_key_event(char type, uint8_t row, uint8_t col)
{
    uart_write_byte((uint8_t)type);
    uart_write(" r=");
    uart_write_u8(row);
    uart_write(" c=");
    uart_write_u8(col);
    uart_write("\n");
}
#ifndef __UART_H
#define __UART_H

#include <stdint.h>
#include <stddef.h>

void uart_init(void);
void uart_write_byte(uint8_t c);
void uart_write(const char *s);
void uart_write_buff(const uint8_t *buff, size_t len);


void log_key_event(char type, uint8_t row, uint8_t col);

#endif
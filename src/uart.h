#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baudrate);
int uart_read_byte(void);
void uart_write(uint8_t data);

#endif

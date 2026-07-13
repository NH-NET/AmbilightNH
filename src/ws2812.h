#ifndef WS2812_H
#define WS2812_H

#include <stdint.h>

void ws2812_init(void);
void ws2812_set_pixel(uint16_t index, uint8_t r, uint8_t g, uint8_t b);
void ws2812_update(uint16_t num_leds);
uint8_t ws2812_is_busy(void);

#endif

#ifndef HYPERION_H
#define HYPERION_H

#include <stdint.h>

void hyperion_init(void);
uint8_t hyperion_process_byte(uint8_t byte);
uint8_t hyperion_frame_ready(void);
void hyperion_clear_frame(void);
uint16_t hyperion_get_led_count(void);
const uint8_t *hyperion_get_data(void);

#endif

#include "hyperion.h"
#include "config.h"

typedef enum {
    STATE_WAIT_A,
    STATE_WAIT_D,
    STATE_WAIT_A2,
    STATE_WAIT_HI,
    STATE_WAIT_LO,
    STATE_WAIT_CHK,
    STATE_RECV_DATA
} parser_state_t;

static parser_state_t state;
static uint8_t count_hi;
static uint8_t count_lo;
static uint16_t led_count;
static uint16_t data_index;
static uint8_t led_data[MAX_LEDS * 3];
static volatile uint8_t frame_ready;

void hyperion_init(void) {
    state = STATE_WAIT_A;
    frame_ready = 0;
    data_index = 0;
    led_count = 0;
}

uint8_t hyperion_process_byte(uint8_t byte) {
    switch (state) {
        case STATE_WAIT_A:
            if (byte == 'A') state = STATE_WAIT_D;
            break;

        case STATE_WAIT_D:
            if (byte == 'd') state = STATE_WAIT_A2;
            else state = STATE_WAIT_A;
            break;

        case STATE_WAIT_A2:
            if (byte == 'a') state = STATE_WAIT_HI;
            else state = STATE_WAIT_A;
            break;

        case STATE_WAIT_HI:
            count_hi = byte;
            state = STATE_WAIT_LO;
            break;

        case STATE_WAIT_LO:
            count_lo = byte;
            state = STATE_WAIT_CHK;
            break;

        case STATE_WAIT_CHK:
            if (byte == (count_hi ^ count_lo ^ 0x55)) {
                led_count = ((uint16_t)count_hi << 8 | count_lo) + 1;
                if (led_count > MAX_LEDS) led_count = MAX_LEDS;
                data_index = 0;
                state = STATE_RECV_DATA;
            } else {
                state = STATE_WAIT_A;
            }
            break;

        case STATE_RECV_DATA:
            if (data_index < led_count * 3) {
                led_data[data_index++] = byte;
            }
            if (data_index >= led_count * 3) {
                frame_ready = 1;
                state = STATE_WAIT_A;
                return 1;
            }
            break;
    }
    return 0;
}

uint8_t hyperion_frame_ready(void) {
    return frame_ready;
}

void hyperion_clear_frame(void) {
    frame_ready = 0;
}

uint16_t hyperion_get_led_count(void) {
    return led_count;
}

const uint8_t *hyperion_get_data(void) {
    return led_data;
}

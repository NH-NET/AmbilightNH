#include "stm32f103.h"
#include "config.h"
#include "system.h"
#include "uart.h"
#include "ws2812.h"
#include "hyperion.h"

static void gpio_init_led(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    uint32_t crh = GPIOC->CRH;
    crh &= ~(0xFUL << 20);
    crh |= (0x02UL << 20);
    GPIOC->CRH = crh;

    GPIOC->BSRR = (1UL << 13);
}

int main(void) {
    system_init();
    gpio_init_led();
    uart_init(UART_BAUDRATE);
    ws2812_init();
    hyperion_init();

    delay_ms(50);

    for (uint16_t i = 0; i < MAX_LEDS; i++) {
        ws2812_set_pixel(i, 0, 0, 0);
    }
    ws2812_update(MAX_LEDS);
    while (ws2812_is_busy());

    while (1) {
        int byte = uart_read_byte();
        if (byte >= 0) {
            if (hyperion_process_byte((uint8_t)byte)) {
                if (!ws2812_is_busy()) {
                    uint16_t count = hyperion_get_led_count();
                    const uint8_t *data = hyperion_get_data();

                    for (uint16_t i = 0; i < count; i++) {
                        ws2812_set_pixel(i, data[i * 3], data[i * 3 + 1], data[i * 3 + 2]);
                    }

                    ws2812_update(count);
                    GPIOC->ODR ^= (1UL << 13);
                }
                hyperion_clear_frame();
            }
        }
    }

    return 0;
}

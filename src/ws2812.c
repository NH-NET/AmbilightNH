#include "ws2812.h"
#include "stm32f103.h"
#include "config.h"

#define WS2812_T0H     29
#define WS2812_T1H     58
#define WS2812_PERIOD  89
#define WS2812_RESET   48

static uint16_t dma_buffer[MAX_LEDS * 24 + WS2812_RESET];
static volatile uint8_t transfer_complete = 1;

void ws2812_init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN | RCC_APB2ENR_IOPAEN;
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    uint32_t crh = GPIOA->CRH;
    crh &= ~(0xFUL << 0);
    crh |= (0x0BUL << 0);
    GPIOA->CRH = crh;

    TIM1->PSC = 0;
    TIM1->ARR = WS2812_PERIOD;
    TIM1->CCR1 = 0;
    TIM1->CCMR1 = TIM_CCMR1_OC1M_PWM1 | TIM_CCMR1_OC1PE;
    TIM1->CCER = TIM_CCER_CC1E;
    TIM1->BDTR = TIM_BDTR_MOE;
    TIM1->CR1 = TIM_CR1_ARPE;
    TIM1->DIER = TIM_DIER_UDE;
    TIM1->EGR = TIM_EGR_UG;

    NVIC->ISER[0] = (1UL << 15);

    for (uint32_t i = 0; i < MAX_LEDS * 24 + WS2812_RESET; i++) {
        dma_buffer[i] = 0;
    }
}

void ws2812_set_pixel(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
    if (index >= MAX_LEDS) return;

    uint16_t offset = index * 24;
    uint8_t colors[3] = {g, r, b};

    for (uint8_t c = 0; c < 3; c++) {
        uint8_t byte_val = colors[c];
        for (int8_t bit = 7; bit >= 0; bit--) {
            dma_buffer[offset++] = (byte_val & (1 << bit)) ? WS2812_T1H : WS2812_T0H;
        }
    }
}

void ws2812_update(uint16_t num_leds) {
    if (!transfer_complete) return;
    if (num_leds > MAX_LEDS) num_leds = MAX_LEDS;

    uint16_t total = num_leds * 24 + WS2812_RESET;

    for (uint16_t i = num_leds * 24; i < total; i++) {
        dma_buffer[i] = 0;
    }

    transfer_complete = 0;

    DMA1_CH5->CCR = 0;
    DMA1->IFCR = DMA_IFCR_CGIF5;
    DMA1_CH5->CPAR = (uint32_t)&TIM1->CCR1;
    DMA1_CH5->CMAR = (uint32_t)dma_buffer;
    DMA1_CH5->CNDTR = total;
    DMA1_CH5->CCR = DMA_CCR_DIR | DMA_CCR_MINC |
                     DMA_CCR_PSIZE_16 | DMA_CCR_MSIZE_16 |
                     DMA_CCR_PL_HIGH | DMA_CCR_TCIE;
    DMA1_CH5->CCR |= DMA_CCR_EN;

    TIM1->CR1 |= TIM_CR1_CEN;
}

uint8_t ws2812_is_busy(void) {
    return !transfer_complete;
}

void DMA1_Channel5_IRQHandler(void) {
    if (DMA1->ISR & DMA_ISR_TCIF5) {
        DMA1->IFCR = DMA_IFCR_CGIF5;
        DMA1_CH5->CCR &= ~DMA_CCR_EN;
        TIM1->CR1 &= ~TIM_CR1_CEN;
        TIM1->CCR1 = 0;
        transfer_complete = 1;
    }
}

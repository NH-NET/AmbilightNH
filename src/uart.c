#include "uart.h"
#include "stm32f103.h"

#define UART_BUFFER_SIZE 1024

static volatile uint8_t rx_buffer[UART_BUFFER_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;

void uart_init(uint32_t baudrate) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;

    uint32_t crh = GPIOA->CRH;
    crh &= ~(0xFFUL << 4);
    crh |= (0x0BUL << 4);
    crh |= (0x04UL << 8);
    GPIOA->CRH = crh;

    USART1->BRR = 72000000UL / baudrate;
    USART1->CR1 = USART_CR1_UE | USART_CR1_RE | USART_CR1_TE | USART_CR1_RXNEIE;

    NVIC->ISER[1] = (1UL << (37 - 32));
}

int uart_read_byte(void) {
    if (rx_head == rx_tail) return -1;
    uint8_t data = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) & (UART_BUFFER_SIZE - 1);
    return data;
}

void uart_write(uint8_t data) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = data;
}

void USART1_IRQHandler(void) {
    uint32_t sr = USART1->SR;
    if (sr & (USART_SR_RXNE | USART_SR_ORE)) {
        uint8_t data = (uint8_t)USART1->DR;
        if (sr & USART_SR_RXNE) {
            uint16_t next = (rx_head + 1) & (UART_BUFFER_SIZE - 1);
            if (next != rx_tail) {
                rx_buffer[rx_head] = data;
                rx_head = next;
            }
        }
    }
}

#ifndef STM32F103_H
#define STM32F103_H

#include <stdint.h>

typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t AR;
    volatile uint32_t RESERVED;
    volatile uint32_t OBR;
    volatile uint32_t WRPR;
} FLASH_TypeDef;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t BDTR;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
} TIM_TypeDef;

typedef struct {
    volatile uint32_t CCR;
    volatile uint32_t CNDTR;
    volatile uint32_t CPAR;
    volatile uint32_t CMAR;
} DMA_Channel_TypeDef;

typedef struct {
    volatile uint32_t ISR;
    volatile uint32_t IFCR;
} DMA_TypeDef;

typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef;

typedef struct {
    volatile uint32_t ISER[8];
    uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];
    uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];
    uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];
    uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];
    uint32_t RESERVED4[56];
    volatile uint8_t IP[240];
} NVIC_TypeDef;

#define FLASH_IF    ((FLASH_TypeDef *)0x40022000UL)
#define RCC         ((RCC_TypeDef *)0x40021000UL)
#define GPIOA       ((GPIO_TypeDef *)0x40010800UL)
#define GPIOB       ((GPIO_TypeDef *)0x40010C00UL)
#define GPIOC       ((GPIO_TypeDef *)0x40011000UL)
#define USART1      ((USART_TypeDef *)0x40013800UL)
#define TIM1        ((TIM_TypeDef *)0x40012C00UL)
#define DMA1        ((DMA_TypeDef *)0x40020000UL)
#define DMA1_CH5    ((DMA_Channel_TypeDef *)0x40020058UL)
#define SYSTICK     ((SysTick_TypeDef *)0xE000E010UL)
#define NVIC        ((NVIC_TypeDef *)0xE000E100UL)

#define RCC_CR_HSEON            (1UL << 16)
#define RCC_CR_HSERDY           (1UL << 17)
#define RCC_CR_PLLON            (1UL << 24)
#define RCC_CR_PLLRDY           (1UL << 25)

#define RCC_CFGR_SW_PLL         (2UL << 0)
#define RCC_CFGR_SW_MASK        (3UL << 0)
#define RCC_CFGR_SWS_PLL       (2UL << 2)
#define RCC_CFGR_SWS_MASK      (3UL << 2)
#define RCC_CFGR_HPRE_DIV1     (0UL << 4)
#define RCC_CFGR_PPRE1_DIV2    (4UL << 8)
#define RCC_CFGR_PPRE2_DIV1    (0UL << 11)
#define RCC_CFGR_PLLSRC_HSE    (1UL << 16)
#define RCC_CFGR_PLLMUL9       (7UL << 18)

#define RCC_APB2ENR_AFIOEN      (1UL << 0)
#define RCC_APB2ENR_IOPAEN      (1UL << 2)
#define RCC_APB2ENR_IOPCEN      (1UL << 4)
#define RCC_APB2ENR_TIM1EN      (1UL << 11)
#define RCC_APB2ENR_USART1EN    (1UL << 14)

#define RCC_AHBENR_DMA1EN       (1UL << 0)

#define FLASH_ACR_LATENCY_2     (2UL << 0)
#define FLASH_ACR_PRFTBE        (1UL << 4)

#define USART_SR_ORE            (1UL << 3)
#define USART_SR_RXNE           (1UL << 5)
#define USART_SR_TC             (1UL << 6)
#define USART_SR_TXE            (1UL << 7)

#define USART_CR1_RE            (1UL << 2)
#define USART_CR1_TE            (1UL << 3)
#define USART_CR1_RXNEIE        (1UL << 5)
#define USART_CR1_UE            (1UL << 13)

#define TIM_CR1_CEN             (1UL << 0)
#define TIM_CR1_ARPE            (1UL << 7)

#define TIM_DIER_UDE            (1UL << 8)

#define TIM_EGR_UG              (1UL << 0)

#define TIM_CCMR1_OC1PE         (1UL << 3)
#define TIM_CCMR1_OC1M_PWM1    (6UL << 4)

#define TIM_CCER_CC1E           (1UL << 0)

#define TIM_BDTR_MOE            (1UL << 15)

#define DMA_CCR_EN              (1UL << 0)
#define DMA_CCR_TCIE            (1UL << 1)
#define DMA_CCR_DIR             (1UL << 4)
#define DMA_CCR_MINC            (1UL << 7)
#define DMA_CCR_PSIZE_16        (1UL << 8)
#define DMA_CCR_MSIZE_16        (1UL << 10)
#define DMA_CCR_PL_HIGH         (2UL << 12)

#define DMA_ISR_TCIF5           (1UL << 17)
#define DMA_IFCR_CGIF5          (1UL << 16)

#define SYSTICK_CTRL_ENABLE     (1UL << 0)
#define SYSTICK_CTRL_TICKINT    (1UL << 1)
#define SYSTICK_CTRL_CLKSOURCE  (1UL << 2)

#endif

#include "button.h"

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRL   (*(volatile uint32_t *)0x40010800)
#define GPIOA_ODR   (*(volatile uint32_t *)0x4001080C)
#define EXTI_IMR    (*(volatile uint32_t *)0x40010400)
#define EXTI_FTSR   (*(volatile uint32_t *)0x4001040C)
#define EXTI_PR     (*(volatile uint32_t *)0x40010414)
#define NVIC_ISER0  (*(volatile uint32_t *)0xE000E100)

static volatile uint32_t press_count;

void button_init(void)
{
    RCC_APB2ENR |= (1u << 2);       /* GPIOA clock */
    GPIOA_CRL &= ~0xFu;             /* clear PA0 config */
    GPIOA_CRL |= 0x8u;              /* PA0: input with pull-up/down */
    GPIOA_ODR |= 1u;                /* choose pull-up */
    EXTI_FTSR |= 1u;                /* falling edge on line 0 */
    EXTI_IMR  |= 1u;                /* unmask line 0 */
    NVIC_ISER0 = (1u << 6);         /* enable IRQ 6 (EXTI0) in NVIC */
}

void EXTI0_IRQHandler(void)
{
    if (EXTI_PR & 1u) {
        EXTI_PR = 1u;               /* write 1 to clear pending flag */
        press_count++;
    }
}

uint32_t button_count(void)
{
    return press_count;
}
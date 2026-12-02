#include "uart.h"

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRH   (*(volatile uint32_t *)0x40010804)
#define USART1_SR   (*(volatile uint32_t *)0x40013800)
#define USART1_DR   (*(volatile uint32_t *)0x40013804)
#define USART1_BRR  (*(volatile uint32_t *)0x40013808)
#define USART1_CR1  (*(volatile uint32_t *)0x4001380C)

#define F_PCLK2 8000000u   /* HSI after reset */

void uart_init(uint32_t baud)
{
    RCC_APB2ENR |= (1u << 2) | (1u << 14);          /* GPIOA + USART1 clocks */
    GPIOA_CRH &= ~((0xFu << 4) | (0xFu << 8));      /* clear PA9, PA10 */
    GPIOA_CRH |=  (0xBu << 4) | (0x4u << 8);        /* PA9 AF push-pull, PA10 input */
    USART1_BRR = (F_PCLK2 + baud / 2) / baud;       /* rounded divisor */
    USART1_CR1 = (1u << 13) | (1u << 3) | (1u << 2); /* UE, TE, RE */
}

void uart_putc(char c)
{
    while (!(USART1_SR & (1u << 7))) { }            /* wait TXE */
    USART1_DR = (uint32_t)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') uart_putc('\r');            /* CRLF for terminals */
        uart_putc(*s++);
    }
}

int uart_getc_nonblock(void)
{
    if (USART1_SR & (1u << 5))                      /* RXNE */
        return (int)(USART1_DR & 0xFF);
    return -1;
}
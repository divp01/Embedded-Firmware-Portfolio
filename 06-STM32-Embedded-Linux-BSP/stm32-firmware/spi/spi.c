#include "spi.h"

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRL   (*(volatile uint32_t *)0x40010800)
#define SPI1_CR1    (*(volatile uint32_t *)0x40013000)
#define SPI1_SR     (*(volatile uint32_t *)0x40013008)
#define SPI1_DR     (*(volatile uint32_t *)0x4001300C)

void spi_slave_init(void)
{
    RCC_APB2ENR |= (1u << 2) | (1u << 12);        /* GPIOA + SPI1 clocks */
    GPIOA_CRL &= ~(0xFFFFu << 16);                /* clear PA4..PA7 */
    GPIOA_CRL |= (0x4u << 16)                     /* PA4 NSS  input */
               | (0x4u << 20)                     /* PA5 SCK  input */
               | (0xBu << 24)                     /* PA6 MISO AF push-pull */
               | (0x4u << 28);                    /* PA7 MOSI input */
    SPI1_CR1 = 0;                                 /* slave, mode 0, 8-bit, MSB first */
    SPI1_CR1 |= (1u << 6);                        /* SPE: enable SPI */
}

void spi_slave_write(uint8_t b)
{
    while (!(SPI1_SR & (1u << 1))) { }            /* wait TXE */
    SPI1_DR = b;
}

int spi_slave_read_nonblock(void)
{
    if (SPI1_SR & 1u)                             /* RXNE */
        return (int)(SPI1_DR & 0xFF);
    return -1;
}
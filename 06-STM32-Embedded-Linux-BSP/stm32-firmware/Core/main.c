#include <stdint.h>
#include "uart.h"
#include "button.h"
#include "spi.h"

/* Comment out a line to turn that demo off */
#define DEMO_BUTTON
//#define DEMO_SPI

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOC_CRH   (*(volatile uint32_t *)0x40011004)
#define GPIOC_ODR   (*(volatile uint32_t *)0x4001100C)

#ifdef DEMO_BUTTON
static void put_dec(uint32_t v)
{
    char buf[11];
    int i = 0;
    if (v == 0) { uart_putc('0'); return; }
    while (v) { buf[i++] = (char)('0' + v % 10); v /= 10; }
    while (i--) uart_putc(buf[i]);
}
#endif

#ifdef DEMO_SPI
static char hex_digit(uint8_t n)
{
    return (n < 10) ? (char)('0' + n) : (char)('A' + n - 10);
}

static void put_hex8(uint8_t v)
{
    uart_putc(hex_digit(v >> 4));
    uart_putc(hex_digit(v & 0xF));
}
#endif

int main(void)
{
    RCC_APB2ENR |= (1u << 4);      /* enable GPIOC clock */
    GPIOC_CRH &= ~(0xFu << 20);
    GPIOC_CRH |=  (0x2u << 20);    /* PC13 output */

    uart_init(115200);
    uart_puts("Demo start\n");

#ifdef DEMO_BUTTON
    button_init();
    uint32_t last = 0;
#endif

#ifdef DEMO_SPI
    spi_slave_init();
    spi_slave_write(0xA5);         /* first reply, sent in the first transfer */
#endif

    while (1) {
#ifdef DEMO_BUTTON
        uint32_t now = button_count();
        if (now != last) {
            last = now;
            GPIOC_ODR ^= (1u << 13);          /* toggle LED */
            uart_puts("Button presses: ");
            put_dec(now);
            uart_puts("\n");
        }
#endif

#ifdef DEMO_SPI
        int b = spi_slave_read_nonblock();
        if (b >= 0) {
            GPIOC_ODR ^= (1u << 13);          /* toggle LED */
            uart_puts("SPI rx: 0x");
            put_hex8((uint8_t)b);
            uart_puts("\n");
            spi_slave_write((uint8_t)b ^ 0xFF); /* reply for the next transfer */
        }
#endif
    }
}
#ifndef SPI_H
#define SPI_H

#include <stdint.h>

void spi_slave_init(void);
void spi_slave_write(uint8_t b);       /* load next reply byte */
int  spi_slave_read_nonblock(void);    /* returns -1 if no data */

#endif
#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

void     button_init(void);
uint32_t button_count(void);   /* number of presses seen by the ISR */

#endif
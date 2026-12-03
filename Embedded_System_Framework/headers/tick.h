/*
 * tick.h
 *
 *  Created on: Nov 27, 2026
 *      Author: ultim
 */

#ifndef TICK_H_
#define TICK_H_
#include "base.h"
#include "gpio.h"
#include <stdint.h>

struct systick {
	volatile uint32_t CSR, RVR, CVR, CALIB;
};
#define SYSTICK ((struct systick*)(0xE000E010))
void tick_init(uint32_t ticks);
//void tick_Handler(void);

void tick_Handler(void);
void delay_ms(uint32_t ms);
#endif /* TICK_H_ */

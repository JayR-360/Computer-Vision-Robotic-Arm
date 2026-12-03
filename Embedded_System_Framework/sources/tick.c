/*
 * tick.c
 *
 *  Created on: Nov 27, 2026
 *      Author: ultim
 */


#include "tick.h"

void tick_init(uint32_t ticks){
	SYSTICK->RVR = ticks - 1; //set reload reg
	SYSTICK->CVR = 0; //clear current value reg
	SYSTICK->CSR |= (1 << 2) /*uses the processors clock  */ | (1 << 1) /*interrrupt*/ |(1 << 0) /*enable counter*/;
	RCC_APB2 |= (1 << 24); //enable  System configuration controller clock
}

static volatile uint32_t s_ticks = 0;
void tick_Handler(void){
	++s_ticks;
}

void delay_ms(uint32_t ms){
	uint32_t start = s_ticks;
	while (s_ticks - start < ms){
		//busy wait
	}
}

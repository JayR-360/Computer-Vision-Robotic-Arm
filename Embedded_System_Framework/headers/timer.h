/*
 * timer.h
 *
 *  Created on: Nov 26, 2026
 *      Author: ultim
 */
#include "base.h"
#include "gpio.h"
#include <stdint.h>


#ifndef TIMER_H_
#define TIMER_H_


//for controlling the timer and initla setup
#define TIMER2_CR1_OFFSET (0x00)
#define TIMER2_CR1 (*(volatile unsigned int*)(TIMER2 + TIMER2_CR1_OFFSET))

//for the capture and compare modes
#define TIMER2_CCMR1_OFFSET (0x18)
#define TIMER2_CCMR1 (*(volatile unsigned int*)(TIMER2 + TIMER2_CCMR1_OFFSET))

#define TIMER2_CCMR2_OFFSET (0x1C)
#define TIMER2_CCMR2 (*(volatile unsigned int*)(TIMER2 + TIMER2_CCMR2_OFFSET))


//TIMER CAPTURE/COMPARE ENABLE
//this does this for all for channels
#define TIMER2_CCER_OFFSET (0x20)
#define TIMER2_CCER (*(volatile unsigned int *)(TIMER2 + TIMER2_CCER_OFFSET))
//work with CC1
//BIT0 - CC1enable
//BIT1 - CC1 postive polarity
//BIT2 - reservered
//BIT3 - CC1 negative poliaty
//read page 562 in reference manual


//outputing the cappture and compare channels
//this is channel 1
#define TIMER2_CCR1_OFFSET (0x34)
#define TIMER2_CCR1 (*(volatile unsigned int*)(TIMER2 + TIMER2_CCR1_OFFSET))
//this is channel 2
#define TIMER2_CCR2_OFFSET (0x38)
#define TIMER2_CCR2 (*(volatile unsigned int*)(TIMER2 + TIMER2_CCR2_OFFSET))
//this is channel 3
#define TIMER2_CCR3_OFFSET (0x3C)
#define TIMER2_CCR3 (*(volatile unsigned int*)(TIMER2 + TIMER2_CCR3_OFFSET))
//this is channel 4
#define TIMER2_CCR4_OFFSET (0x40)
#define TIMER2_CCR4 (*(volatile unsigned int*)(TIMER2 + TIMER2_CCR4_OFFSET))


//timer2 counter
#define TIMER2_CNT_OFFSET (0x24)
#define TIMER2_CNT (*(volatile unsigned int*)(TIMER2 + TIMER2_CNT_OFFSET))

//timer 2 prescalar
#define TIMER2_PSC_OFFSET  (0x28)
#define TIMER2_PSC (*(volatile unsigned int*)(TIMER2 + TIMER2_PSC_OFFSET))

//timer 2 auto reload reg
#define TIMER2_ARR_OFFSET (0x2C)
#define TIMER2_ARR (*(volatile unsigned int*)(TIMER2 + TIMER2_ARR_OFFSET))

//timer 2 event generator
#define TIMER2_EGR_OFFSET (0x14)
#define TIMER2_EGR (*(volatile unsigned int*)(TIMER2 + TIMER2_EGR_OFFSET))

//for timer 5
//offset are the same which is cool!!

//for controlling the timer and initla setup
#define TIMER5_CR1_OFFSET (0x00)
#define TIMER5_CR1 (*(volatile unsigned int*)(TIMER5 + TIMER5_CR1_OFFSET))

//for the capture and compare modes
#define TIMER5_CCMR1_OFFSET (0x18)
#define TIMER5_CCMR1 (*(volatile unsigned int*)(TIMER5 + TIMER5_CCMR1_OFFSET))
//only need ccmr2
#define TIMER5_CCMR2_OFFSET (0x1C)
#define TIMER5_CCMR2 (*(volatile unsigned int*)(TIMER5 + TIMER5_CCMR2_OFFSET))


//TIMER CAPTURE/COMPARE ENABLE
//this does this for all for channels
#define TIMER5_CCER_OFFSET (0x20)
#define TIMER5_CCER (*(volatile unsigned int *)(TIMER5 + TIMER5_CCER_OFFSET))

//this is channel 1
#define TIMER5_CCR1_OFFSET (0x34)
#define TIMER5_CCR1 (*(volatile unsigned int*)(TIMER5 + TIMER5_CCR1_OFFSET))
//this is channel 2
#define TIMER5_CCR2_OFFSET (0x38)
#define TIMER5_CCR2 (*(volatile unsigned int*)(TIMER5 + TIMER5_CCR2_OFFSET))
//this is channel 3
#define TIMER5_CCR3_OFFSET (0x3C)
#define TIMER5_CCR3 (*(volatile unsigned int*)(TIMER5 + TIMER5_CCR3_OFFSET))
//this is channel 4
#define TIMER5_CCR4_OFFSET (0x40)
#define TIMER5_CCR4 (*(volatile unsigned int*)(TIMER5 + TIMER5_CCR4_OFFSET))


//timer2 counter
#define TIMER5_CNT_OFFSET (0x24)
#define TIMER5_CNT (*(volatile unsigned int*)(TIMER5 + TIMER5_CNT_OFFSET))

//timer 2 prescalar
#define TIMER5_PSC_OFFSET  (0x28)
#define TIMER5_PSC (*(volatile unsigned int*)(TIMER5 + TIMER5_PSC_OFFSET))

//timer 2 auto reload reg
#define TIMER5_ARR_OFFSET (0x2C)
#define TIMER5_ARR (*(volatile unsigned int*)(TIMER5 + TIMER5_ARR_OFFSET))

//timer 2 event generator
#define TIMER5_EGR_OFFSET (0x14)
#define TIMER5_EGR (*(volatile unsigned int*)(TIMER5 + TIMER5_EGR_OFFSET))


void timer_setup(void);
void timer2_setup(void);
void timer5_setup(void);

//asign the pulse us to the timer
void claw_pulse_us(uint32_t us); //TMR2 CH1
void wristfb_pulse_us(uint32_t us); //TM2 CH2
void wristlr_pulse_us(uint32_t us); //TM2 CH3

//set the direction and angle
void claw_rotate(int direction, uint32_t degrees);
void wristfb_rotate(int direction, uint32_t degrees);
void wristlr_rotate(int direction, uint32_t degrees);
void claw_grip(int direction, uint32_t degrees);
//black servos
void forearm_pwm(uint32_t duty_cycle); //TM2 CH4
void shoulder_pwm(uint32_t duty_cycle); //TM5 CH3
void base_pwm(uint32_t duty_cycle); //TM5 CH4

static uint32_t base_clamp_us(uint32_t us);
static uint32_t shoulder_clamp_us(uint32_t us);
static uint32_t forearm_clamp_us(uint32_t us);

#endif /* TIMER_H_ */

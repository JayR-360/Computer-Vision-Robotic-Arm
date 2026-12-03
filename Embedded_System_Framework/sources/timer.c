/*
 * timer.c
 *
 *  Created on: Nov 26, 2026
 *      Author: ultim
 */

#include "timer.h"
#include "tick.h"
#include "gpio.h"
#include <stdint.h>
//16_000_000
//freq = system_freq / ((prescaler-1) * (auto reload reg-1))

#define PRESCALER (16-1)
#define ARR_VALUE (20000-1)
#define TIM2EN (1U<<0)
#define TIM5EN (1U<<3)
#define BASE_MIN_US 500
#define BASE_MAX_US 1500
#define SHOULDER_MIN_US 200
#define SHOULDER_MAX_US 750
#define FOREARM_MIN_US 750
#define FOREARM_MAX_US 1350


#define SERVO_MIN_US 800
#define SERVO_MAX_US 1600
#define SERVO_MID_US 1300

#define SERVO_NEUTRAL_US 1500
#define SERVO_SPEED_DELTA 200
#define MS_PER_DEGREE 3


void timer_setup(void){
	timer2_setup();
	timer5_setup();
}

void timer2_setup(void){
	//	//share rcc apb1 perhical clock with timer 2 and 5
	RCC_APB1 |= TIM2EN;

	//control reg setup
	//no clock division for right now 00
	TIMER2_CR1 &= ~(1 << 0); //stop the timer as a safety
	TIMER2_CR1 &= ~(1 << 9);
	TIMER2_CR1 &= ~(1 << 8);
	TIMER2_CR1 |= (1 << 7); //auto reload enable active
	//center aligned mode selection
	//00: Edge-aligned mode. The counter counts up or down depending on the direction bit
	//(DIR).
	TIMER2_CR1 &= ~(1 << 6);
	TIMER2_CR1 &= ~(1 << 5);
	//DIR bit 4 what to count up for the pwm
	TIMER2_CR1 &= ~(1 << 4);
	//enable updates?
	TIMER2_CR1 &= ~(1 << 2);
	//CEN BIT0 need more research i assume i want this active
	//want to output pwm signal

	//bits 1:0
	//this for two channels
	//CC1S is for channel 1
	TIMER2_CCMR1 &= ~(1 << 0);
	TIMER2_CCMR1 &= ~(1 << 1);
	//set pwm1 mode bits 6-4
	TIMER2_CCMR1 |=  (1 << 6); //6 1
	TIMER2_CCMR1 |=  (1 << 5); //5 1
	TIMER2_CCMR1 &= ~(1 << 4); //4 0
	TIMER2_CCMR1 |= (1 << 3); //set bit 3 because updates register at each event
	//behave normal
	TIMER2_CCMR1 &= ~(1 << 2);
	TIMER2_CCMR1 &= ~(1 << 7); //clear enable going to leave normal

	//CCIS for channel 2
	TIMER2_CCMR1 &= ~(1 << 15);
	TIMER2_CCMR1 &= ~((1 << 14) | (1 << 13) | (1<<12)); //clear bits
	TIMER2_CCMR1 |= (1 << 14) | (1 << 13);
	TIMER2_CCMR1 |= (1 << 11);
	TIMER2_CCMR1 &= ~(1 << 10);
	TIMER2_CCMR1 &= ~((1 << 9)|(1 << 8));

	//CCIS for channel 3
	TIMER2_CCMR2 &= ~(1 << 0);
	TIMER2_CCMR2 &= ~(1 << 1);
	//set pwm1 mode bits 6-4
	TIMER2_CCMR2 |=  (1 << 6); //6 1
	TIMER2_CCMR2 |=  (1 << 5); //5 1
	TIMER2_CCMR2 &= ~(1 << 4); //4 0
	TIMER2_CCMR2 |= (1 << 3); //set bit 3 because updates register at each event
	//behave normal
	TIMER2_CCMR2 &= ~(1 << 2);
	TIMER2_CCMR2 &= ~(1 << 7); //clear enable going to leave normal

	//CCIS for channel 4
	TIMER2_CCMR2 &= ~(1 << 15);
	TIMER2_CCMR2 &= ~((1 << 14) | (1 << 13) | (1<<12)); //clear bits
	TIMER2_CCMR2 |= (1 << 14) | (1 << 13);
	TIMER2_CCMR2 |= (1 << 11);
	TIMER2_CCMR2 &= ~(1 << 10);
	TIMER2_CCMR2 &= ~((1 << 9)|(1 << 8));


	//Channel enable 1
	TIMER2_CCER |= (1 << 0); //setting cause i want pwm output
	//active high
	TIMER2_CCER &= ~(1 << 1);
	TIMER2_CCER &= ~(1 << 3); //must be cleared according to dataset
	//channel 1 stuff related to preload value

	//channel2 enable
	TIMER2_CCER |= (1 << 4); //setting cause i want pwm output
	TIMER2_CCER &= ~(1 << 5); //active high
	TIMER2_CCER &= ~(1 << 7); //must be cleared according to dataset

	//channel3 enable
	TIMER2_CCER |= (1 << 8); //setting cause i want pwm output
	TIMER2_CCER &= ~(1 << 9); //active high
	TIMER2_CCER &= ~(1 << 11); //must be cleared according to dataset

	//channel4 enable
	TIMER2_CCER |= (1 << 12); //setting cause i want pwm output
	TIMER2_CCER &= ~(1 << 13); //active high
	TIMER2_CCER &= ~(1 << 15); //must be cleared according to dataset

	//timer 2  uses 32 bits
	//TIMER2_CCR1 I dont think this has to be written to by me
	//meant for comparison

	//keep in mind this is for all four timer 2 channels
	TIMER2_PSC = (PRESCALER); //we dont need 16 mhz
	TIMER2_ARR = (ARR_VALUE); //want to count up to 1k

	TIMER2_CCR1 = SERVO_NEUTRAL_US; // Safe center position at startup for channel 1
	TIMER2_CCR2 = SERVO_NEUTRAL_US; //fpr channel 2
	TIMER2_CCR3 = SERVO_NEUTRAL_US; //for channel 3
	TIMER2_CCR4 = 1000; //for channel 4

	TIMER2_EGR |= (1 << 0); //make sure to to enable updates
	TIMER2_CR1 |= (1 << 0); //start the timer
}

void timer5_setup(void){
	//same as timer 2 but only two channels
	//using channel 3 and channel 4
	RCC_APB1 |= TIM5EN;
	//TIMER5_CR1 &= ~(1 << 0); //stop the timer as a safety
	//no clock divions
	TIMER5_CR1 &= ~((1 << 9)|(1 << 8));
	TIMER5_CR1 |= (1 << 7); //auto reload preload enable
	TIMER5_CR1 &= ~((1 << 6)|(1 << 5));//edge aligned mode
	TIMER5_CR1 &= ~((1 << 4)); //we going up
	TIMER5_CR1 &= ~(1 << 2); //update request source (not sure if this is needed)


	//for channel 1
	TIMER5_CCMR1 &= ~((1 << 1)|(1<<0)); //output
	TIMER5_CCMR1 &= ~(1 << 2); //no need for fast enable
	TIMER5_CCMR1 |= (1 << 3);
	TIMER5_CCMR1 &= ~((1 << 6) | (1<<5) | (1 <<4)); //clear all bits 4 = 0
	TIMER5_CCMR1 |= ((1 << 6)|(1 << 5)); //set 6 and 5 110 pwm mode 1
	TIMER5_CCMR1 &= ~(1 << 7); //no need
	//for channel 2
	TIMER5_CCMR1 &= ~((1 << 9)|(1<<8)); //output
	TIMER5_CCMR1 &= ~(1 << 10); //no need for fast enable
	TIMER5_CCMR1 |= (1 << 11);
	TIMER5_CCMR1 &= ~((1 << 14) | (1<<13) | (1 <<12)); //clear all bits 4 = 0
	TIMER5_CCMR1 |= ((1 << 14)|(1 << 13)); //set 6 and 5 110 pwm mode 1
	TIMER5_CCMR1 &= ~(1 << 15); //no need



	//channel1 enable
	TIMER5_CCER |= (1 << 0); //setting cause i want pwm output
	TIMER5_CCER &= ~(1 << 1); //active high
	TIMER5_CCER &= ~(1 << 3); //must be cleared according to dataset

	//channel2 enable
	TIMER5_CCER |= (1 << 4); //setting cause i want pwm output
	TIMER5_CCER &= ~(1 << 5); //active high
	TIMER5_CCER &= ~(1 << 7); //must be cleared according to dataset

	//prescalar auto reg and counter
	TIMER5_PSC = PRESCALER;
	TIMER5_ARR = ARR_VALUE;

	TIMER5_CCR1 = 1000;//base // Safe center position at startup for channel 3
	TIMER5_CCR2 = 525;//shoulder //fpr channel 4
	//event reg stuff
	TIMER5_EGR |= (1 << 0); //enable update generation


	TIMER5_CR1 |= (1 << 0); //start the counter should be at the end of the function


}

//meant for mini blue servo because of 360 degrees
void claw_pulse_us(uint32_t us){
	if (us < 1000) us = 1000;
	if (us > 2000) us = 2000;
	TIMER2_CCR1 = us;
}

void wristfb_pulse_us(uint32_t us){
	if (us < 1000) us = 1000;
	if (us > 2000) us = 2000;
	TIMER2_CCR2 = us;
}

void wristlr_pulse_us(uint32_t us){
	if (us < 1000) us = 1000;
	if (us > 2000) us = 2000;
	TIMER2_CCR3 = us;
}

#define CLAW_HOLD_DELTA 40   // small push to keep squeezing; tune this

void claw_rotate(int direction, uint32_t degrees){
	int32_t pulse = SERVO_NEUTRAL_US + (direction * SERVO_SPEED_DELTA);
	claw_pulse_us((uint32_t)pulse);
	delay_ms(degrees * MS_PER_DEGREE);
	claw_pulse_us(SERVO_NEUTRAL_US);          // stop (no hold)
}

// Move, then keep a light push in the same direction to hold
void claw_grip(int direction, uint32_t degrees){
	int32_t pulse = SERVO_NEUTRAL_US + (direction * SERVO_SPEED_DELTA);
	claw_pulse_us((uint32_t)pulse);
	delay_ms(degrees * MS_PER_DEGREE);

	int32_t hold = SERVO_NEUTRAL_US + (direction * CLAW_HOLD_DELTA);
	claw_pulse_us((uint32_t)hold);            // stays active until changed
}

void claw_release(void){
	claw_pulse_us(SERVO_NEUTRAL_US);          // stop pushing
}

void wristfb_rotate(int direction, uint32_t degrees){
	uint32_t pulse = SERVO_NEUTRAL_US + (direction * SERVO_SPEED_DELTA);
	wristfb_pulse_us(pulse);
	delay_ms(degrees*MS_PER_DEGREE);
	wristfb_pulse_us(SERVO_NEUTRAL_US);
}

void wristlr_rotate(int direction, uint32_t degrees){
	uint32_t pulse = SERVO_NEUTRAL_US + (direction * SERVO_SPEED_DELTA);
	wristlr_pulse_us(pulse);
	delay_ms(degrees*MS_PER_DEGREE);
	wristlr_pulse_us(SERVO_NEUTRAL_US);
}

//black servos
static uint32_t base_clamp_us(uint32_t us){
	if (us < BASE_MIN_US) return BASE_MIN_US;
	if (us > BASE_MAX_US) return BASE_MAX_US;
	return us;
}
static uint32_t shoulder_clamp_us(uint32_t us){
	if (us < SHOULDER_MIN_US) return SHOULDER_MIN_US;
	if (us > SHOULDER_MAX_US) return SHOULDER_MAX_US;
	return us;
}
static uint32_t forearm_clamp_us(uint32_t us){
	if (us < FOREARM_MIN_US) return FOREARM_MIN_US;
	if (us > FOREARM_MAX_US) return FOREARM_MAX_US;
	return us;
}


static uint32_t shoulder_current_us = 525;
void shoulder_pwm(uint32_t target_us) {
	target_us = shoulder_clamp_us(target_us);
	while (shoulder_current_us != target_us){
		if (shoulder_current_us < target_us){
			shoulder_current_us++;
		} else {
			shoulder_current_us--;
		}
		TIMER5_CCR2 = shoulder_current_us;   // CCR4 if you stayed on PA3
		delay_ms(2);
	}
}

static uint32_t base_current_us = 1000;
void base_pwm(uint32_t target_us) {
	target_us = base_clamp_us(target_us);
	while (base_current_us != target_us){
		if (base_current_us < target_us){
			base_current_us++;
		} else {
			base_current_us--;
		}
		TIMER5_CCR1 = base_current_us;   // CCR4 if you stayed on PA3
		delay_ms(2);
	}
}


static uint32_t forearm_current_us = 1000;
void forearm_pwm(uint32_t target_us) {
	target_us = forearm_clamp_us(target_us);
	while (forearm_current_us != target_us){
		if (forearm_current_us < target_us){
			forearm_current_us++;
		} else {
			forearm_current_us--;
		}
		TIMER2_CCR4 = forearm_current_us;   // CCR4 if you stayed on PA3
		delay_ms(2);
	}
}


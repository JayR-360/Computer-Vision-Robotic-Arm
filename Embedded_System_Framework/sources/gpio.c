#include "gpio.h"
#define GPIOAEN (1U<<0)
#define GPIOBEN (1U<<1)
#define GPIOCEN (1U<<2)

void gpio_init(void){
	/*enable clock access to gpio ports*/
	//enable clock to gpio a b and c
	RCC_AHB1 |= GPIOAEN;
	RCC_AHB1 |= GPIOBEN;
	RCC_AHB1 |= GPIOCEN;

	/*set alternative functions AFH for PA9 tx */
	GPIOA_AFRH |= (1U << 4);
	GPIOA_AFRH |= (1U << 5);
	GPIOA_AFRH |= (1U << 6);
	GPIOA_AFRH &= ~(1U << 7);

	//set the mode to output
	GPIOA_MODER |= (1U<<19);
	GPIOA_MODER &= ~(1U<<18);

	/*set alternative functions AFH for PA10 rx */
	GPIOA_AFRH |= (1U << 8);
	GPIOA_AFRH |= (1U << 9);
	GPIOA_AFRH |= (1U << 10);
	GPIOA_AFRH &= ~(1U << 11);
	GPIOA_MODER |= (1U<<21);
	GPIOA_MODER &= ~(1U<<20);


	//set PB8 to alt mode TMR2CH1 //claw d15
	GPIOB_MODER |= (1U << 17);
	GPIOB_MODER &= ~(1U << 16);
	GPIOB_AFRH |=  (1U << 0);
	GPIOB_AFRH &= ~(1U << 1);
	GPIOB_AFRH &= ~(1U << 2);
	GPIOB_AFRH &= ~(1U << 3);


	//set PB9 to alt mode TMR2CH2 /wristforwardback d14
	GPIOB_MODER |= (1U << 19);
	GPIOB_MODER &= ~(1U << 18);
	GPIOB_AFRH |=  (1U << 4);
	GPIOB_AFRH &= ~(1U << 5);
	GPIOB_AFRH &= ~(1U << 6);
	GPIOB_AFRH &= ~(1U << 7);

	//set PB10 to alt mode TMR2CH3 //wristleftright d6
	GPIOB_MODER |= (1U << 21);
	GPIOB_MODER &= ~(1U << 20);
	GPIOB_AFRH |=  (1U << 8);
	GPIOB_AFRH &= ~(1U << 9);
	GPIOB_AFRH &= ~(1U << 10);
	GPIOB_AFRH &= ~(1U << 11);

	//set PB2 to alt mode TMR2CH4 //forearm //22 down eeven side cn10
	GPIOB_MODER |= (1U << 5);
	GPIOB_MODER &= ~(1U << 4);
	GPIOB_AFRL |=  (1U << 8); //1
	GPIOB_AFRL &= ~(1U << 9); //0
	GPIOB_AFRL &= ~(1U << 10); //0
	GPIOB_AFRL &= ~(1U << 11); //0

	//set PA0 to alt mode TMR5CH1 A0
	GPIOA_MODER |= (1U << 1);
	GPIOA_MODER &= ~(1U << 0);
	GPIOA_AFRL &=  ~(1U << 0); //0
	GPIOA_AFRL |= (1U << 1); //1
	GPIOA_AFRL &= ~(1U << 2); //0
	GPIOA_AFRL &= ~(1U << 3); //1

	//set PA1 to alt mode TMR5CH2 A1
	GPIOA_MODER |= (1U << 3);
	GPIOA_MODER &= ~(1U << 2);
	GPIOA_AFRL &=  ~(1U << 4);
	GPIOA_AFRL |= (1U << 5);
	GPIOA_AFRL &= ~(1U << 6);
	GPIOA_AFRL &= ~(1U << 7);
}

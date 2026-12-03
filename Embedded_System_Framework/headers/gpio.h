#ifndef GPIO_H_
#define GPIO_H_

#include "base.h"

#define GPIOA_MODER_OFFSET (0x00)
#define GPIOA_MODER (*(volatile unsigned int *)(GPIOA_PERIPHERAL + GPIOA_MODER_OFFSET))

#define GPIOA_ODR_OFFSET (0x14) //output data reg
#define GPIOA_ODR (*(volatile unsigned int *)(GPIOA_PERIPHERAL + GPIOA_ODR_OFFSET))

#define GPIOB_MODER_OFFSET (0x00)
#define GPIOB_MODER (*(volatile unsigned int *)(GPIOB_PERIPHERAL + GPIOB_MODER_OFFSET))

#define GPIOB_ODR_OFFSET (0x14) //output data reg
#define GPIOB_ODR (*(volatile unsigned int *)(GPIOB_PERIPHERAL + GPIOB_ODR_OFFSET))


#define GPIOC_MODER_OFFSET (0x10)
#define GPIOC_MODER (*(volatile unsigned int *)(GPIOC_PERIPHERAL + GPIOC_MODER_OFFSET))

#define GPIOB_IDR_OFFSET (0x14) //output data reg
#define GPIOB_IDR (*(volatile unsigned int *)(GPIOC_PERIPHERAL + GPIOC_ODR_OFFSET))

#define RCC_AHB1_OFFSET (0x30)
#define RCC_AHB1 (*(volatile unsigned int *)(RCC_PERIPHERAL + RCC_AHB1_OFFSET))

#define RCC_APB1_OFFSET (0x40)
#define RCC_APB1 (*(volatile unsigned int *)(RCC_PERIPHERAL + RCC_APB1_OFFSET))

#define RCC_APB2_OFFSET (0x44)
#define RCC_APB2 (*(volatile unsigned int*)(RCC_PERIPHERAL + RCC_APB2_OFFSET))

#define GPIOA_AFRL_OFFSET (0x20)
#define GPIOA_AFRL (*(volatile unsigned int *)(GPIOA_PERIPHERAL+GPIOA_AFRL_OFFSET))
#define GPIOA_AFRH_OFFSET (0x24)
#define GPIOA_AFRH (*(volatile unsigned int *)(GPIOA_PERIPHERAL + GPIOA_AFRH_OFFSET))

#define GPIOB_AFRL_OFFSET (0x20)
#define GPIOB_AFRL (*(volatile unsigned int *)(GPIOB_PERIPHERAL+GPIOB_AFRL_OFFSET))
#define GPIOB_AFRH_OFFSET (0x24)
#define GPIOB_AFRH (*(volatile unsigned int *)(GPIOB_PERIPHERAL + GPIOB_AFRH_OFFSET))

#define GPIOC_AFRL_OFFSET (0x20)
#define GPIOC_AFRL (*(volatile unsigned int *)(GPIOC_PERIPHERAL+GPIOC_AFRL_OFFSET))
#define GPIOC_AFRH_OFFSET (0x24)
#define GPIOC_AFRH (*(volatile unsigned int *)(GPIOC_PERIPHERAL + GPIOC_AFRH_OFFSET))



void gpio_init(void);
//void red_led_on(void);
//void red_led_off(void);
//void blue_led_off(void);
//void blue_led_on(void);
//
//void_led_toggle(void);
//void prgrm_state_set(int *prgrm_state);
//void prgrm_state_dspy(int *prgrm_state);


#endif /*GPIO_H_*/

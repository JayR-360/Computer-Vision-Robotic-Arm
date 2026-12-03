#ifndef USART_H_
#define USART_H_
#include <stdint.h>
#include "base.h"
#include "gpio.h"

#define USART1_CR1_OFFSET (0x0C)
#define USART1_CR1 (*(volatile unsigned int *)(USART1_PERIPHERAL+USART1_CR1_OFFSET))

#define USART1_BRR_OFFSET (0x08)
#define USART1_BRR (*(volatile unsigned int *)(USART1_PERIPHERAL+USART1_BRR_OFFSET))

#define USART1_ISR_OFFSET (0x00)
#define USART1_ISR (*(volatile unsigned int*)(USART1_PERIPHERAL+USART1_ISR_OFFSET))



//register for both transmit and receive
#define USART1_DR_OFFSET (0x04)
#define USART1_DR (*(volatile unsigned int*)(USART1_PERIPHERAL+USART1_DR_OFFSET))

//#define RCC_APB2_OFFSET (0x44)
//#define RCC_APB2 (*(volatile unsigned int*)(RCC_PERIPHERAL+RCC_APB2_OFFSET))

/*functions!!!*/
void usart1_init(void);
void usart1_write(char ch);
unsigned char usart1_read(void);
void usart1_set_baudrate(uint32_t clock, uint32_t br);
void usart1_write_word(char *str);
void usart_write_uint32_t(uint32_t val);


#endif /*USART_H_*/

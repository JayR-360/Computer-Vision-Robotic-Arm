

#include "usart.h"
#include "string.h"
/*enable bits*/
#define ISR_RXNE (1U<<5)
#define ISR_TXNE (1U<<7)
#define CR1_UE (1U<<13)
#define CR1_RE (1U<<2)
#define CR1_TE (1U<<3)
#define RCC_USART1_EN (1<<4)


#define SYS_FREQ 16000000
#define PERIPHERAL_CLOCK SYS_FREQ
#define BAUDRATE 115200

/*functions!!!*/
void usart1_init(void){
	//allow clock access to the usart peripheral
	RCC_APB2 |= RCC_USART1_EN;
	//set usart2 alternate functions in gpio.c
	//AF7 usart1 tx = PA9 usart1 rx = PA10

	//config  baudrate
	usart1_set_baudrate(PERIPHERAL_CLOCK,BAUDRATE);
	//enable tx and rx transfer function in cr1
	USART1_CR1 |= CR1_RE;
	USART1_CR1 |= CR1_TE;

	//enable usart1 module
	USART1_CR1 |= CR1_UE;

}

void usart1_write(char ch){
	//make sure the transmit data register is not empty
	while (!(USART1_ISR & ISR_TXNE))
		;
	USART1_DR = (ch & 0xFF);

}

unsigned char usart1_read(void){
	while (!(USART1_ISR & ISR_RXNE))
		;
	return USART1_DR;
}

//unsigned char* usart_read_word(void){ //12
//	char temp[256];
//	while (*temp != '\0'){
//		*temp++ = usart1_read();
//	}
//	return temp;
//}

void usart1_write_word(char *str){ //['a','h','\0']
	while (*str != '\0'){ //while the char array is not equal to the null terminator
		usart1_write(*str++); //does two things writes current char and moves to next char in the array
	}
}

void usart_write_uint32_t(uint32_t val){//360
	uint32_t mod = val%10; //0
	uint32_t temp_val = val; //360
	int counter = 0;
	while (temp_val > 0){
		temp_val = temp_val / 10;
		counter = counter + 1;
	}
	char buffer[counter+1];
	buffer[counter] = '\0';
	temp_val = val;
	for (int i = counter-1; i >= 0; i--){
		buffer[i] = mod + 48; //ascii
		temp_val = temp_val/10;
		mod = temp_val % 10;
	}
	usart1_write_word(buffer);
}

void usart1_set_baudrate(uint32_t clock, uint32_t br){
	USART1_BRR = ((clock+(br/2U))/br);
}


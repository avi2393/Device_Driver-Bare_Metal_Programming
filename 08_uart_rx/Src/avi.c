/*
 * avi.c
 *
 *  Created on: Jun 10, 2026
 *      Author: Avishkar
 */
#include <uart.h>

#define GPIOAEN   		(1U<<0)
#define UART2EN			(1U<<17)

#define CR1_TE			(1U<<3)
#define CR1_RE			(1U<<2)

#define CR1_UE			(1U<<13)

#define SR_TXE			(1U<<7)
#define SR_RXNE			(1U<<5)


#define sysclk			16000000
#define baudrate  		115200

void usart2_write(int ch);

static uint16_t calculate(uint32_t peripclk, uint32_t BaudRate);
static void uart_set_baudrate(uint32_t peripclk, uint32_t BaudRate);

int __io_putchar(int ch){
	usart2_write(ch);
	return ch;
}

void uart2_init_rxtx(void){
	RCC->AHB1ENR|=GPIOAEN ;

	GPIOA->MODER &=~(3<<4);
	GPIOA->MODER |= (2<<4);

	GPIOA->AFR[0] &=~(0xf<<8);
	GPIOA->AFR[0] |= (0x7<<8);

	GPIOA->MODER &=~(3<<6);
	GPIOA->MODER |= (2<<6);

	GPIOA->AFR[0] &=~(0xf<<12);
	GPIOA->AFR[0] |= (0x7<<12);


	RCC->APB1ENR|=UART2EN;

	uart_set_baudrate(sysclk,baudrate);

	USART2->CR1|=CR1_TE | CR1_RE;

	USART2->CR1|=CR1_UE;

}


void usart2_write(int ch){
	while(!(USART2->SR &SR_TXE));
	USART2->DR =(ch &0xff);
}

char usrat2_read(){
	while(!(USART2->SR &SR_RXNE));
	return USART2->DR;
}

static void uart_set_baudrate(uint32_t peripclk, uint32_t BaudRate){
		USART2->BRR = calculate(peripclk,BaudRate);
}

static uint16_t calculate(uint32_t peripclk, uint32_t BaudRate){
		return ((peripclk + ( BaudRate/2U))/ BaudRate);
}



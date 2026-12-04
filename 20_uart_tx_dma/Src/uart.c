/*
 * uart.c
 *
 *  Created on: Jun 10, 2026
 *      Author: Avishkar
 */

#include <uart.h>

#define GPIOAEN 		(1U<<0)
#define UART2EN			(1U<<17)

#define CR1_RE			(1U<<2)
#define CR1_TE			(1U<<3)
#define CR1_UE			(1U<<13)

#define SR_TXE			(1U<<7)

#define CR1_RXNEIE		(1U<<5)
#define TXNEIE			(1U<<7)



#define SYS_FREQ		16000000U
#define APB1_CLK		SYS_FREQ

#define UART_BAUDRATE	115200


#define DMA1EN					(1U<<21)

#define CHSEL4					(1U<<27)
#define DMA_MEM_INC				(1U<<10)
#define DMA_DIR_MEM_TO_PERIPH	(2U<<6)
#define DMA_TCIE				(1U<<4)
#define DMA_CR_EN				(1U<<0)
#define UART_CR3_DMAT			(1U<<7)

void uart2_write(int ch);

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate);
static uint16_t compute_uart_bd(uint32_t periphClk, uint32_t BaudRate);


int __io_putchar(int ch){
		uart2_write(ch);
		return ch;
	}


void dma1_stream6_init(uint32_t src, uint32_t dst, uint32_t len){
	/*Enable clock access to dma*/
	RCC->AHB1ENR |=DMA1EN;

	/*Disable dma1 steram6*/
	DMA1_Stream6->CR &=~DMA_CR_EN;

	/*wait untile DMA1 stream 6 is disable*/
	while(DMA1_Stream6->CR |=DMA_CR_EN){}

	/*clear all interrupt flag of stream 6*/
	DMA1->HIFCR |= (1U<<21);
	DMA1->HIFCR |= (1U<<20);
	DMA1->HIFCR |= (1U<<19);
	DMA1->HIFCR |= (1U<<18);
	DMA1->HIFCR |= (1U<<16);

	/*set destination buffer*/
	DMA1_Stream6->PAR =dst;

	/*set the source buffer*/
	DMA1_Stream6->M0AR =src;

	/*set length*/
	DMA1_Stream6->NDTR=len;

	/*select stream6 and ch4*/
	DMA1_Stream6->CR = CHSEL4;

	/*enable memory increment */
	DMA1_Stream6->CR |= DMA_MEM_INC;

	/*configure transfer direction*/
	DMA1_Stream6->CR |= DMA_DIR_MEM_TO_PERIPH;

	/*enable DMA transfer complete interrupt*/
	DMA1_Stream6->CR |= DMA_TCIE;

	/*enable direct mode and disable FIFO*/
	DMA1_Stream6->FCR =0;

	/*enable dma1 stream 6 */
	DMA1_Stream6->CR |=DMA_CR_EN;

	/*enable uart2 tx*/
	USART2->CR3 |= UART_CR3_DMAT;

	/*DMA interrupt enable in NVIC*/
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);

}

void uart2_rxtx_init(void)
  {
	/**********Configure uart gpio pin***********/
	/*1.Enable clock access to gpioa*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.set PA2 mode alternate function mode*/
	GPIOA->MODER &=~(3U<<4);
	GPIOA->MODER |= (2U<<4);

	/*3.set PA2 alternate function type to UART_TX (AF7)*/
	GPIOA->AFR[0] &=~(0xF<<8);
	GPIOA->AFR[0] |= (0x7<<8);

	/*4.set PA3 mode alternate function mode*/
	GPIOA->MODER &=~(3<<6);
	GPIOA->MODER |= (2<<6);

	/*5.set PA3 alternate function type to UART_TX (AF7)*/
	GPIOA->AFR[0] &=~(0XF<<12);
	GPIOA->AFR[0] |= (0X7<<12);

	/**********Configure uart module***********/
	/*1.Enable clock access to uart2*/
	 RCC->APB1ENR|=UART2EN;

	/*2.configure baundrate*/
	 uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

	/*3.configure the transfer direction*/
	 USART2->CR1 |= CR1_TE | CR1_RE;

	 /*4.Enable uart module*/
	 USART2->CR1 |= CR1_UE;

}

void uart2_rx_interrupt_init(void)
  {
	/**********Configure uart gpio pin***********/
	/*1.Enable clock access to gpioa*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.set PA2 mode alternate function mode*/
	GPIOA->MODER &=~(3U<<4);
	GPIOA->MODER |= (2U<<4);

	/*3.set PA2 alternate function type to UART_TX (AF7)*/
	GPIOA->AFR[0] &=~(0xF<<8);
	GPIOA->AFR[0] |= (0x7<<8);

	/*4.set PA3 mode alternate function mode*/
	GPIOA->MODER &=~(3<<6);
	GPIOA->MODER |= (2<<6);

	/*5.set PA3 alternate function type to UART_TX (AF7)*/
	GPIOA->AFR[0] &=~(0XF<<12);
	GPIOA->AFR[0] |= (0X7<<12);


	/**********Configure uart module***********/
	/*1.Enable clock access to uart2*/
	 RCC->APB1ENR|=UART2EN;

	/*2.configure baundrate*/
	 uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

	/*3.configure the transfer direction*/
	 USART2->CR1|= CR1_TE | CR1_RE;

	 /*Enable RXNE interrupt*/
	 USART2->CR1 |= CR1_RXNEIE;

	 /*Enable UART2 interrupt in NVIC*/
	 NVIC_EnableIRQ(USART2_IRQn);

	 /*4.Enable uart module*/
	 USART2->CR1|= CR1_UE;

}

void uart2_tx_init(void)
  {
	/**********Configure uart gpio pin***********/
	/*1.Enable clock access to gpioa*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.set PA2 mode alternate function mode*/
	GPIOA->MODER &=~(3U<<4);
	GPIOA->MODER |= (2U<<4);

	/*3.set PA2 alternate function type to UART_TX (AF7)*/
	GPIOA->AFR[0] &=~(0xF<<8);
	GPIOA->AFR[0] |= (0x7<<8);

	/**********Configure uart module***********/
	/*4.Enable clock access to uart2*/
	 RCC->APB1ENR|=UART2EN;

	/*5.configure baundrate*/
	 uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

	/*6.configure the transfer direction*/
	 USART2->CR1|= CR1_TE | CR1_RE;

	 /*7.Enable uart module*/
	 USART2->CR1|= CR1_UE;

}

char uart2_read(void){
	/* Make sure the receiver data register is not empty*/
	while(!(USART2->SR & SR_RXE)){}

	/* read data */
	return USART2->DR;
}



void uart2_write(int ch){
	/* make sure the transmit data register is empty*/
	while(!(USART2->SR & SR_TXE)){}

	/* write to transmit data register*/
	USART2->DR = (ch & 0xFF);
}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate){
		USARTx->BRR = compute_uart_bd(PeriphClk,BaudRate);
}

static uint16_t compute_uart_bd(uint32_t periphClk, uint32_t BaudRate){

		return ((periphClk + (BaudRate/2U))/BaudRate);
}

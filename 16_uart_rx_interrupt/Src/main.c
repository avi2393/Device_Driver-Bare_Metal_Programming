#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>

#define GPIOAEN					(1U<<0)

#define PIN_A_5					(1U<<5)
#define LED_PIN					PIN_A_5

char key;
static void uart_callback(void);

int main(void)
{
	/*1. Enable clock access to GPIOD*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.Set PA12 as output pin*/
	GPIOA->MODER &=~(3U<<10);
	GPIOA->MODER |= (1U<<10);


	uart2_rxtx_interrupt_init();

	while(1){

	}
}

static void uart_callback(void){
	/*Do Something*/
	key= USART2->DR;

	if(key=='A'){
		GPIOA->ODR |= LED_PIN;
		printf("LED ON...\r\n");
	}
	else{
		GPIOA->ODR &=~LED_PIN;
		printf("LED OFF...\r\n");
	}
}

void USART2_IRQHandler(void){

	/*Check IF RXNE is set*/
	if(USART2->SR & SR_RXE){
		uart_callback();
	}
}



#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>

#define GPIOAEN					(1U<<0)

#define PIN_A_5					(1U<<5)
#define LED_PIN					PIN_A_5

char key;

int main(void)
{
	/*1. Enable clcok access to GPIOD*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.Set PA12 as output pin*/
	GPIOA->MODER &=~(3U<<10);
	GPIOA->MODER |= (1U<<10);


	uart2_rxtx_init();

	while(1){

		key= uart2_read();
		if(key=='A'){
			GPIOA->ODR |= LED_PIN;
		}
		else{
			GPIOA->ODR &=~LED_PIN;
		}
	}
}



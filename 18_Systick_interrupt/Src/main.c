#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>
#include <systick.h>



#define GPIOAEN					(1U<<0)

#define PIN_A_5					(1U<<5)
#define LED_PIN					PIN_A_5

static void systick_callback(void);
int main(void){

	/*1. Enable clock access to GPIOD*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.Set PA12 as output pin*/
	GPIOA->MODER &=~(3U<<10);
	GPIOA->MODER |= (1U<<10);

	uart2_tx_init();
	systick_1hz_interrupt();


	while(1){

	}
}

static void systick_callback(void){
	printf("A second passed !! \r \n");
	GPIOD->ODR ^= LED_PIN;
}

void SysTick_Handler(void){

	/*Do something */
	systick_callback();
}



#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>
#include <systick.h>
#include <tim.h>

#define GPIODEN					(1<<3)

#define PIN_D_12				(1<<12)
#define LED_PIN					PIN_D_12

static void tim2_callback(void);

int main(void)
{
	/*1.Enable clcok access to GPIOD*/
	RCC->AHB1ENR |=GPIODEN;

	/*2.Set PA12 as output pin*/
	GPIOD->MODER &=~(3<<24);
	GPIOD->MODER |= (1<<24);

	uart2_tx_init();
	tim2_1hz_interrupt_init();


	while(1){

	}
}


static void tim2_callback(void){
	printf("A second passed...\r\n");
	GPIOD->ODR ^=LED_PIN;
}

void TIM2_IRQHandler(void){

	/*Clear update interrupt flag*/
	TIM2->SR &=~SR_UIF;

	/*Do something...*/
	tim2_callback();
}



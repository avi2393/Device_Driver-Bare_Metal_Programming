#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>
#include <systick.h>

#define GPIODEN					(1<<3)

#define PIN_D_12				(1<<12)
#define LED_PIN					PIN_D_12


int main(void)
{
	/*1.Enable clcok access to GPIOD*/
	RCC->AHB1ENR|=GPIODEN;

	/*2.Set PA12 as output pin*/
	GPIOD->MODER&=~(3<<24);
	GPIOD->MODER|= (1<<24);

	uart2_tx_init();


	while(1){
		printf("A second passed !! \n \r");
		GPIOD->ODR ^= LED_PIN;
		systickDelayMS(1000);
	}
}



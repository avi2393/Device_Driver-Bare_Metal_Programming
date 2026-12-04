#include <stdint.h>
#include <stm32f4xx.h>

#define GPIOAEN 				(1<<0)
#define GPIODEN					(1<<3)

#define PIN_A_0					(1<<0)
#define User_button				PIN_A_0

#define PIN_D_12				(1<<12)
#define LED_PIN					PIN_D_12


int main(void)
{

	RCC->AHB1ENR|= GPIOAEN | GPIODEN;

	GPIOA->MODER&=~(3<<0);

	GPIOD->MODER&=~(3<<24);
	GPIOD->MODER|=(1<<24);

	while(1){
//		GPIOD->ODR^=LED_PIN;
//		for(volatile int i=0;i<1000000;i++);

		if(GPIOA->IDR & User_button){
			GPIOD->BSRR=(1<<12);
			for(volatile int i=0;i<100000;i++);
		}

		else{
			GPIOD->BSRR=(1<<28);
			for(volatile int i=0;i<100000;i++);
		}

	}
}

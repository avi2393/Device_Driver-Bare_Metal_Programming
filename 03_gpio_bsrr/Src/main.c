#include <stdint.h>
#include <stm32f4xx.h>

#define GPIODEN					(1<<3)

#define PIN_D_12				(1<<12)
#define LED_PIN					PIN_D_12


int main(void)
{

	RCC->AHB1ENR|=GPIODEN;

	GPIOD->MODER&=~(3<<24);
	GPIOD->MODER|=(1<<24);

	while(1){
//		GPIOD->ODR^=LED_PIN;
//		for(volatile int i=0;i<1000000;i++);


		GPIOD->BSRR=(1<<28);
		for(volatile int i=0;i<100000;i++);

		GPIOD->BSRR=(1<<12);
		for(volatile int i=0;i<100000;i++);
	}
}

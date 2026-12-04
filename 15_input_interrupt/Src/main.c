#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>
#include <systick.h>
#include <tim.h>
#include <exti.h>




#define GPIODEN					(1U<<3)

#define PIN_D_12				(1U<<12)
#define LED						PIN_D_12

static void exti_callback(void);

int main(void)
{

	RCC->AHB1ENR|=GPIODEN;

	//	GPIOA_MODER &=~(3<<0);
	GPIOD->MODER&=~(3<<24);
	GPIOD->MODER|= (1<<24);


	PA0_exti_init();
	uart2_tx_init();

	while(1){

	}
}

static void exti_callback(void){
	printf("Button Pressed...  \r\n");
	GPIOD->ODR ^= LED;
}

void EXTI0_IRQHandler(void){
	if((EXTI->PR &LINE0)!=0){
		/*Clear PR flag*/
		EXTI->PR |=LINE0;
		/*DO Something*/
		exti_callback();
	}

}

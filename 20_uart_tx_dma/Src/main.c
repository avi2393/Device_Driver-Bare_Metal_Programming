#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>

#define GPIOAEN					(1U<<0)

#define PIN_A_5					(1U<<5)
#define LED_PIN					PIN_A_5

char key;
static void dma_callback(void);

int main(void)
{
	char message[40]= "Hello from stm32 DMA transfer...\r \n";
	/*1. Enable clock access to GPIOD*/
	RCC->AHB1ENR|=GPIOAEN;

	/*2.Set PA12 as output pin*/
	GPIOA->MODER &=~(3U<<10);
	GPIOA->MODER |= (1U<<10);


	uart2_tx_init();
	dma1_stream6_init((uint32_t) message, (uint32_t) &USART2->DR, 40);



	while(1){

	}
}

static void dma_callback(void){

		GPIOA->ODR ^= LED_PIN;


}

void DMA1_Stream6_IRQHandler(void){

	/*check for transfer complete interrupt*/
	if(DMA1->HISR & HISR_TCIF6){
		/*clear flag*/
		DMA1->HIFCR |=HIFCR_CTCIF6;

		/*Do something*/
		dma_callback();
	}

}



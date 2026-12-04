/*
 * tim.c
 *
 *  Created on: Jun 12, 2026
 *      Author: Avishkar
 */


#include <stm32f4xx.h>
#include <tim.h>

#define	TIM2EN 	(1U<<0)
#define CR1_CEN	(1U<<0)


#define DIER_UIE (1U<<0)

void tim2_1hz_interrupt_init(void){
	/*Enable clock access tim2*/
	RCC->APB1ENR |=TIM2EN;

	/*Set the prescaler value*/
	TIM2->PSC =1600-1;

	/*Set auto reload value*/
	TIM2->ARR = 10000-1;

	/*clear counter*/
	TIM2->CNT =0;

	/*Enable timer*/
	TIM2->CR1 |=CR1_CEN;

	/*Enable TIM interrupt*/
	TIM2->DIER |=DIER_UIE;

	/*Enable TIM interrupt in NVIC */
	NVIC_EnableIRQ(TIM2_IRQn);


}

void tim2_1hz_init(void){
	/*Enable clock access tim2*/
	RCC->APB1ENR |=TIM2EN;

	/*Set the prescaler value*/
	TIM2->PSC =1600-1;

	/*Set auto reload value*/
	TIM2->ARR = 10000-1;

	/*clear counter*/
	TIM2->CNT =0;

	/*Enable timer*/
	TIM2->CR1 |=CR1_CEN;

}


void tim2_sec(int n){

	RCC->APB1ENR |= TIM2EN;

	TIM2->PSC = 16000-1;
	TIM2->ARR = n*1000;


	TIM2->CNT =0;

	TIM2->SR &= ~SR_UIF;
	TIM2->CR1 |= CR1_CEN;

	while(!(TIM2->SR & SR_UIF)){}

	TIM2->SR &=~SR_UIF;
	TIM2->CR1 &= ~CR1_CEN;

}











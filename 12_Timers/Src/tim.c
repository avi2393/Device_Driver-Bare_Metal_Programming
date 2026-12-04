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

#define SR_UIF	(1U<<0)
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

	/*Enable clock access tim2*/
	RCC->APB1ENR |= TIM2EN;

	/*Set the prescaler value*/
	TIM2->PSC = 16000-1;

	/*Set auto reload value*/
	TIM2->ARR = n*1000;

	/*clear counter*/
	TIM2->CNT =0;

	/*clear flag*/
	TIM2->SR &= ~SR_UIF;

	/*Enable timer*/
	TIM2->CR1 |= CR1_CEN;

	/*wait*/
	while(!(TIM2->SR & SR_UIF)){}


	TIM2->SR &=~SR_UIF;
	TIM2->CR1 &= ~CR1_CEN;

}











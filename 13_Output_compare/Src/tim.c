/*
 * tim.c
 *
 *  Created on: Jun 12, 2026
 *      Author: Avishkar
 */


#include <stm32f4xx.h>
#include <tim.h>

#define GPIODEN		(1U<<3)
#define	AFR12_TIM	(0x02<<16)
#define TIM4EN		(1U<<2)
#define CR1_CEN		(1U<<0)
#define OC_TOGGLE	(1U<<4)|(1U<<5)|(0U<<6)
#define CCER_CC1E	(1U<<0)

void tim4__PD12_output_compare(){

	RCC->AHB1ENR |= GPIODEN;

	GPIOD->MODER &=~(3U<<24);
	GPIOD->MODER |= (2U<<24);

	GPIOD->AFR[1]|= AFR12_TIM;

	/*Enable clcok access to tim4*/
	RCC->APB1ENR |= TIM4EN;

	/*Set prescaler value*/
	TIM4->PSC = 16000-1;

	/*Set auto reload value*/
	TIM4->ARR = 1000-1;

	/*set output compare toggle mode*/
	TIM4->CCMR1 = OC_TOGGLE;

	/*Enable tim4 ch1 compare mode*/
	TIM4->CCER |=CCER_CC1E;

	/*Clear counter*/
	TIM4->CNT = 0;

	/*Enable timer*/
	TIM4->CR1 = CR1_CEN	;

}








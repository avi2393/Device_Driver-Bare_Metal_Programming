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


#define GPIOAEN		(1U<<0)
#define AFRL6_TIM	(0x2<<24)
#define TIM3EN		(1U<<1)
#define CCER_CC1S	(1U<<0)

void tim4__PD12_output_compare(){

	/*EnableClock access to GPIOD*/
	RCC->AHB1ENR |= GPIODEN;

	/*Set PD12 mode to alternate function mode */
	GPIOD->MODER &=~(3U<<24);
	GPIOD->MODER |= (2U<<24);

	/*Set PD12 alternate function type to TIM3_CH1 (AF02)*/
	GPIOD->AFR[1]|= AFR12_TIM;

	/*Enable clock access to tim4*/
	RCC->APB1ENR |= TIM4EN;

	/*Set Prescaler  value*/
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


void tim3__PA6_input_compture(){

	/*EnableClock access to GPIOA*/
	RCC->AHB1ENR |=GPIOAEN;

	/*Set PA6 mode to alternate function mode */
	GPIOA->MODER &=~(3U<<12);
	GPIOA->MODER |= (2U<<12);

	/*Set PA6 alternate function type to TIM3_CH1 (AF02)*/
	GPIOA->AFR[0]|=AFRL6_TIM;

	/*Enable clock access to tim3*/
	RCC->APB1ENR |=TIM3EN;

	/*Set Prescaler  value*/
	TIM3->PSC =16000-1;

	/*set CH1 to input capture*/
	TIM3->CCMR1 = CCER_CC1S;

	/*set CH1 to capture at rising edge*/
	TIM3->CCER  = CCER_CC1E;

	/*Enable timer*/
	TIM3->CR1 = CR1_CEN;

}







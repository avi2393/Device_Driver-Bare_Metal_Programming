/*
 * exti.c
 *
 *  Created on: Jun 20, 2026
 *      Author: Avishkar
 */

#include<exti.h>

#define GPIOAEN		(1U<<0)
#define SYSCFGEN	(1U<<14)


void PA0_exti_init(void){
	/*Disable Global interrupt*/
	__disable_irq();

	/*Enable Clock Access for GPIOA*/
	RCC->AHB1ENR |=GPIOAEN;

	/*Set PA0 as a input */
	GPIOA->MODER &=~(3U<<0);	//clear bit 1&0;

	/*Enable Clock Access to SYSCFG*/
	RCC->APB2ENR |=SYSCFGEN;

	/*Select PORTA for EXTI0*/
	SYSCFG->EXTICR[0] &=~(3U<<0);  //index CFGCR=1	& Port A;

	/*Unmask EXTI0*/
	EXTI->IMR  |=(1U<<0);

	/*Select falling edge trigger*/
	EXTI->FTSR |= (1U<<0);

	/*Enable EXTI0 line in NVIC*/
	NVIC_EnableIRQ(EXTI0_IRQn);

	/*Enable Global Interrupt */
	__enable_irq();

}

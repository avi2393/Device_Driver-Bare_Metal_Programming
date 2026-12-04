/*
 * systick.c
 *
 *  Created on: Jun 12, 2026
 *      Author: Avishkar
 */

#include "stm32f4xx.h"
#include <systick.h>

#define SYSTICK_LOAD_VAL		16000
#define	CTRL_ENABLE			    (1U<<0)
#define CTRL_CLKSOURCE			(1U<<2)
#define CTRL_COUNTFLAG			(1U<<16)

#define CTRL_TICKINIT    		(1U<<1)
#define ONE_SEC_LOAD			16000000

void systick_1hz_interrupt(void){
	/*Loaad with no of clock per milisec*/
	SysTick->LOAD = ONE_SEC_LOAD-1;

	/*Clear sysTick current value register*/
	SysTick->VAL=0;

	/*Enable systick and select internal clk src*/
	SysTick->CTRL |= CTRL_ENABLE|CTRL_CLKSOURCE;

	/*Enable systick interrupt*/
	SysTick->CTRL |= CTRL_TICKINIT;


}

void systickDelayMS(int delay){
	/*Configure systick*/
	/*Loaad with no of clock per milisec*/
	SysTick->LOAD = SYSTICK_LOAD_VAL;

	/*Clear sysTick current value register*/
	SysTick->VAL=0;

	/*Enable systick and select internal clk src*/
	SysTick->CTRL = CTRL_ENABLE|CTRL_CLKSOURCE;


	for(int i=0; i<delay; i++){
		/*Wait until the COUNTERFLAG is set*/
		while((SysTick->CTRL & CTRL_COUNTFLAG)==0){}
	}
	SysTick->CTRL=0;
}


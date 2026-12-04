#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>
#include <systick.h>
#include <tim.h>

int timestamp =0;

/*Set up: connect a jumper wire PA6 to PD12 */
int main(void)
{

	tim4__PD12_output_compare();
	tim3__PA6_input_compture();

	while(1){

		/*Wait until edge is capture*/
		while(!(TIM3->SR & SR_CC1IF)){}

		/*Read Capture Value*/
		timestamp = TIM3->CCR1;
	}
}

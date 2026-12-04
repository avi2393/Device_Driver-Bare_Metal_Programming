#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>

#define GPIOAEN					(1U<<0)

#define PIN_A_5					(1U<<5)
#define LED_PIN					PIN_A_5

static void adc_callback(void);
uint32_t sensor_value;

int main(void)
{

	uart2_tx_init();
	PA1_adc_interrupt_init();
	start_Conversion();

	while(1){

	}
}

static void adc_callback(void){
	sensor_value=ADC1->DR;
	printf("Sensor value : %lu  \n \r",sensor_value);
	for(volatile int i=0;i<1000000;i++);
}

void ADC_IRQHandler(void){
	/*Check for eoc in SR*/
	while((ADC1->SR & SR_EOC)!=0){

		/*Clear SR*/
		ADC1->SR &=~SR_EOC;

		/*DO something */
		adc_callback();
	}

}



#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>
#include <adc.h>

#define GPIOAEN					(1U<<0)

#define PIN_A_5					(1U<<5)
#define LED_PIN					PIN_A_5

uint32_t sensor_value;

int main(void)
{

	uart2_tx_init();
	PA1_adc_init();
	start_Conversion();

	while(1){
		start_Conversion();
		sensor_value = adc_read();
		printf("Sensor value : %lu  \n \r",sensor_value);
		for(volatile int i=0;i<1000000;i++);
	}
}



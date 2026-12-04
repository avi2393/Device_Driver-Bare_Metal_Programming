#include <stdint.h>
#include <stdio.h>
#include <stm32f4xx.h>
#include <uart.h>


int main(void)
{
	uart2_tx_init();

	while(1){
//		uart2_write('A');
//		for(uint32_t i=0;i<100000;i++);
		printf("Hello from STM32F4....\n\r");
		for(uint32_t i=0;i<100000;i++);
	}
}



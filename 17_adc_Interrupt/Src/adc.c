
#include <adc.h>

#define GPIOAEN			(1U<<0)
#define ADC1EN			(1U<<8)

#define ADC_CH1			(1U<<0)
#define ADC_SEQ_LEN_1	 0x00
#define ADC_ADON		(1U<<0)
#define CR2_SWSTART		(1U<<30)
#define ADC_CONT		(1U<<1)
#define ADC_RES			(2U<<24)


#define CR1_EOCIE		(1U<<5)

void PA1_adc_interrupt_init(void){
	/*Enable clock access to GPIOA*/
	 RCC->AHB1ENR |=GPIOAEN;

	/***Configure the ADC GPIO pin***/
	/* Set PA1 mode to analog mode*/
	 GPIOA->MODER |=(3U<<2);

	/*Configure the ADC module */
	/*Enable clock access to ADC*/
	 RCC->APB2ENR |=ADC1EN;

	 /*Enable ADC END of Conversion interrupt*/
	 ADC1->CR1 |=  CR1_EOCIE|ADC_RES;

	 /*Enable Interrupt in NVIC*/
	 NVIC_EnableIRQ(ADC_IRQn);

	/*Configure ADC parameter*/
	/*Conversion Sequence start*/
	 ADC1->SQR3 |=ADC_CH1;

	/*Conversion sequence length*/
	 ADC1->SQR1 |=ADC_SEQ_LEN_1;

	 /*Enable

	/*Enable ADC module*/
	 ADC1->CR2 |=ADC_ADON| ADC_CONT;
}


void PA1_adc_init(void){
	/*Enable clock access to GPIOA*/
	 RCC->AHB1ENR |=GPIOAEN;

	/***Configure the ADC GPIO pin***/
	/* Set PA1 mode to analog mode*/
	 GPIOA->MODER |=(3U<<2);


	/*Configure the ADC module */
	/*Enable clock access to ADC*/
	 RCC->APB2ENR |=ADC1EN;

	/*Configure ADC parameter*/
	/*Conversion Sequence start*/
	 ADC1->SQR3 |=ADC_CH1;

	/*Conversion sequence length*/
	 ADC1->SQR1 |=ADC_SEQ_LEN_1;

	/*Enable ADC module*/
	 ADC1->CR2 |=ADC_ADON| ADC_CONT;
}

void start_Conversion(){
	ADC1->CR2|=CR2_SWSTART;
}

uint32_t adc_read(void){
    /*Wait for conversion to complete*/
	while(!(ADC1->SR & SR_EOC)){}

	/*read converted result*/
	return (ADC1->DR);
}

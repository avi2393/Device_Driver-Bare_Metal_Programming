/*
 * adc.h
 *
 *  Created on: Jun 11, 2026
 *      Author: Avishkar
 */

#ifndef ADC_H_
#define ADC_H_
#include <stdint.h>
#include <stm32f4xx.h>


void PA1_adc_init(void);
uint32_t adc_read(void);
void start_Conversion();
void PA1_adc_interrupt_init(void);

#define SR_EOC			(1U<<1)

#endif /* ADC_H_ */

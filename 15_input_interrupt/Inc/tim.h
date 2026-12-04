/*
 * tim.h
 *
 *  Created on: Jun 12, 2026
 *      Author: Avishkar
 */

#ifndef TIM_H_
#define TIM_H_

void tim4__PD12_output_compare();
void tim3__PA6_input_compture();

#define SR_UIF  	(1U<<0)
#define SR_CC1IF	(1U<<1)

#endif /* TIM_H_ */

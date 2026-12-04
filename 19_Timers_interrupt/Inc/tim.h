/*
 * tim.h
 *
 *  Created on: Jun 12, 2026
 *      Author: Avishkar
 */

#ifndef TIM_H_
#define TIM_H_

void tim2_1hz_init(void);
void tim2_sec(int n);
#define SR_UIF	(1U<<0)

void tim2_1hz_interrupt_init(void);



#endif /* TIM_H_ */

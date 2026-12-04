/*
 * uart.h
 *
 *  Created on: Jun 10, 2026
 *      Author: Avishkar
 */

#ifndef UART_H_
#define UART_H_
#include <stdio.h>
#include <stm32f4xx.h>

void uart2_rxtx_init(void);
void uart2_tx_init(void);
char uart2_read(void);
void uart2_rxtx_interrupt_init(void);
#define SR_RXE	(1U<<5)

#endif /* UART_H_ */

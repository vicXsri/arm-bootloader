/*
 * uart.h
 *
 *  Created on: Apr 1, 2025
 *      Author: Vichu
 */

#ifndef UART_MIN_H_
#define UART_MIN_H_

#include "main.h"

//#define uart_baudrate 		115200
//#define apb1_clock			16000000
#define status				(1U<<7)

//void debug_uart_init(void);
static void debug(int ch);
//static uint16_t compute_uart_baud(uint32_t perip_clk, uint32_t baud);
#endif /* UART_MIN_H_ */

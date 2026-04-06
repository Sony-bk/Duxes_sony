/* 
 * File:   UART.h
 * Author: LENOVO
 *
 * Created on January 19, 2026, 11:04 AM
 */

#ifndef UART_H
#define	UART_H

#include <xc.h>
#include "interfaceselector.h"

// Initialize UART
void UART_Init(void);

// Read a single character from UART 
char UART_Read(void);

// Send a single character via UART
void UART_Write(char data);


#endif	/* UART_H */




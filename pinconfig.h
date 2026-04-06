/* 
 * File:   pinconfig.h
 * Author: sony gowda
 *
 * Created on 5 December, 2025, 3:10 PM
 */

#ifndef PINCONFIG_H
#define	PINCONFIG_H

// this is for all led button programs

#define KEYPRESS_KEY_DIR TRISBbits.TRISB0
#define KEYPRESS_LED_DIR TRISDbits.TRISD0

#define KEYPRESS_KEY PORTBbits.RB0
#define KEYPRESS_LED LATDbits.LATD0

#define LED RB0
#define LED_TRIS TRISB0

#define CS LATCbits.LATC0

#endif	/* PINCONFIG_H */


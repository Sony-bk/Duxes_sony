/* 
 * File:   IR.h
 * Author: sony gowda
 *
 * Created on December 17, 2025, 4:10 PM
 */


#ifndef IR_H
#define	IR_H

#define IR_SENSOR_DIR       TRISAbits.TRISA0
#define LED_BULB_DIR        TRISBbits.TRISB0

#define IR_SENSOR           PORTAbits.RA0
#define LED_BULB            LATBbits.LATB0

void IR_Init(void);


#endif	/* IR_H */


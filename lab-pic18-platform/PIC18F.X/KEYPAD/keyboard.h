/**********************************************************************
* File name: keyboard.h
* 
* REVISION HISTORY:
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Author            Date      		 Comments on this revision
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Amritpal Parihar  29 March 2018  8 bit LCD lib for LAB-X1 board
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*
* ADDITIONAL NOTES:
*
**********************************************************************/
#ifndef keyboard_H
#define keyboard_H

/*Inputs*/
#define INB0 PORTBbits.RB0
#define INB1 PORTBbits.RB1
#define INB2 PORTBbits.RB2
#define INB3 PORTBbits.RB3

/*Outputs*/
#define OUTB4 LATBbits.LATB4
#define OUTB5 LATBbits.LATB5
#define OUTB6 LATBbits.LATB6
#define OUTB7 LATBbits.LATB7

/******	KEYBOARD FUNCTION PROTOYPES ******/
void init_keyb();
char keyScan();
char keyDebounce();

#endif

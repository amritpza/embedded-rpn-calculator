/**********************************************************************
* File name: rpn.h
* 
* REVISION HISTORY:
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Author            Date      		 Comments on this revision
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Amritpal Parihar  29 March 2018		8 bit LCD lib for LAB-X1 board
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*
* ADDITIONAL NOTES:
*
**********************************************************************/
#ifndef RPN_H
#define RPN_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/******	RPN FUNCTION PROTOYPES ******/
//Function prototype to store numbers in a string until a operation character is pressed which is returned
char getop(char *I_S); 

//Function prototype to store (push) number in array which is the stack
void push(double number); 

//Function prototype to pop the latest two values stored in the stack. Must be called twice to pop two numbers
double pop();

//Function prototype to display stack values on the second line of the LCD
void displayStack();

#endif

/**********************************************************************
* File name: rpn.c
* 
* REVISION HISTORY:
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Author            Date      		Comments on this revision
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Amritpal Parihar  9 June 2017		v1.0 8-bit LCD lib for LAB-X1 board
*                   22 March 2018   v1.1 Clean up 
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*
* ADDITIONAL NOTES:
*
**********************************************************************/
#include <xc.h>
#include "../../common/lcd.h"
#include "../KEYPAD/keyboard.h"
#include "../RPN_CAL/rpn.h"
#include <delays.h>
	
/* 
	For Lab-X1 board, here are the data and control signal definitions
	RS -> RE0
	E  -> RE1
	RW -> RE2
	DATA -> RD0 - RD7   
*/

//Function definition to store numbers in a string until a operation character is pressed which is returned
char getop(char *I_S){

	char operation = keyDebounce(); //Read keyboard
	
	//Store input numbers in string while no operation character is pressed
    while(operation != '+' && operation != '-' && operation != '*' && operation != '/' && operation != '='){

        //Do nothing if no button is pressed else store input numbers in a string
        if(operation == 0XFF){
            
        }
        
        else{
            
            LCDPut(operation);
            *I_S = operation;
             I_S++;
        }
        
        operation = keyDebounce(); //Re-read keyboard
	}

    //As all the numbers are stored in the string, make the last element equal to null to finish storing numbers in the string
	*I_S = NULL; 

	return operation;
}

double stack[10]; //Stack to store numbers
int index_counter = 0; //Keep count of elements that have a value in them 

//Function definition to store (push) number in array which is the stack
void push(double number){
		
    //If more than 10 elements are stored in the stack, display stack is full on LCD else store number in a empty element & keep count
	if(index_counter >= 10){
        
		LCDPutsCir("Stack Full",0);
        Delay10KTCYx(500); //2.5s delay
	}

    else{
			
        stack[index_counter] = number;
	    index_counter += 1;
    }
}

//Function definition to pop the latest two values stored in the stack. Must be called twice to pop two numbers
double pop(){
    
    //Subtract the index value to pop the second latest value stored where this function must be called 2x
    int pop_index = index_counter - 1; 
        
    int pop_value = stack[pop_index];
    
    //If no number or only one number is stored in the stack, display stack is empty on LCD else pop the latest number from the stack
    if(pop_index < 0){ 

		LCDPutsCir("Stack Empty",0);
        Delay10KTCYx(500); //2.5s delay
        return 0;
	}

    else{
  
        return pop_value;
    }
}

//Function definition to display stack values on the second line of the LCD
void displayStack(){
    
    char Display_Stack[70]; //Used to store and display stack values on the second line of the LCD
    int len_of_nums = 0; //Length of a number 
    int string_len = 0; //Total string length of Display_Stack[70] that has stack values
    
    LCDClear(); //Clear LCD screen
    
    LCDL2Home(); //Set cursor to line two of the LCD
   
    //Display stack value starting from the latest entry stored
    for(int k = index_counter - 1; k>=0; k--){
        
        sprintf(Display_Stack, "%.2f ", stack[k]); //Convert stack number to char and store it in the string 
         
        //Keep track of total string length
        len_of_nums = strlen(Display_Stack);
        string_len = string_len + len_of_nums;
        
        //If length is longer than the LCD line length, put -> at the end else display number
        if(string_len >= 20){
            
            LCDPutsCir("->", 38);
        }
        
        else{
            
        LCDPutString(Display_Stack); //Display stack values on the second line of the LCD
        }  
    }
    
    LCDL1Home(); //Set cursor back to line one of the LCD    
}

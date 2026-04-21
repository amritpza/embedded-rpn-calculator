/**********************************************************************
* File name: keyboard.c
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
#include "keyboard.h"
#include <delays.h>
#include "../../common/lcd.h"
	
/* 
	For Lab-X1 board, here are the data and control signal definitions
	RS -> RE0
	E  -> RE1
	RW -> RE2
	DATA -> RD0 - RD7   
*/

//Function to configure keyboard
void init_keyb(){

	INTCON2 &= 0x3f;    // Pull-up enabled (for inputs only)
    TRISB = 0x0F; 		// Row (0-3) as inputs and Col (4-7) as outputs
}

char keyboard[17] = {'/', '*', '-', '+', '7', '4', '1', '=', '8', '5', '2', '0', '9', '6', '3', '.', 0XFF}; //Characters for each button from top to bottom of each column starting from left
char RetValue; //Store character of button that was pressed

//Function to scan keyboard and return a character
char keyScan(){ 
   
    RetValue = NULL;
    
	//Read column 1. Return a character corresponding the button(s) pushed else return 0XFF

    OUTB4 = 0;
    OUTB5 = 1;
    OUTB6 = 1;
    OUTB7 = 1;       
    
    if( !INB0 ){
     
		RetValue = keyboard[0]; 
        
    } 
    
    else if( !INB1 ){
      
		RetValue =  keyboard[1]; 

    }
    
    else if( !INB2 ){
        
		RetValue =  keyboard[2]; 

    }   
    
    else if( !INB3 ){
        
		RetValue =  keyboard[3]; 
    }  


    //Read column 2. Return a character corresponding the button(s) pushed else return 0XFF

	OUTB4 = 1;
    OUTB5 = 0;
    OUTB6 = 1;
    OUTB7 = 1;       
    
    if( !INB0 ){
     
		RetValue =  keyboard[4]; 
        
    } 
    
    else if( !INB1 ){
        
		RetValue =  keyboard[5]; 

    }
    
    else if( !INB2 ){
        
		RetValue =  keyboard[6]; 

    }  
    
    else if( !INB3 ){
        
		RetValue =  keyboard[7]; 

    } 

	//Read column 3. Return a character corresponding the button(s) pushed else return 0XFF

	OUTB4 = 1;
    OUTB5 = 1;
    OUTB6 = 0;
    OUTB7 = 1;       
    
    if( !INB0 ){
     
        RetValue =  keyboard[8]; 

    } 
    
    else if( !INB1 ){
        
		RetValue =  keyboard[9]; 

    }
    
    else if( !INB2 ){
        
		RetValue =  keyboard[10]; 

    }  
    
    else if( !INB3 ){
        
		RetValue =  keyboard[11]; 

    } 

	//Read column 4. Return a character corresponding the button(s) pushed else return 0XFF

	OUTB4 = 1;
    OUTB5 = 1;
    OUTB6 = 1;
    OUTB7 = 0;       
    
    if( !INB0 ){
     
		RetValue =  keyboard[12]; 
        
    } 
    
    else if( !INB1 ){
        
		RetValue =  keyboard[13]; 

    }
    
    
    else if( !INB2 ){
        
		RetValue =  keyboard[14]; 

    }   
    
    else if( !INB3 ){

		RetValue =  keyboard[15]; 

    } 

    if(RetValue == NULL){
        
        RetValue =  keyboard[16]; 
    }

    return RetValue;

	}

//Function to wait for a key release to preventing key bouncing
char keyDebounce() {

    char a = keyScan();
    char c = a;

    //Loop until a key is release and return its value
    while( a != 0xff){

        //Re-read keyboard to avoid multiple presses to get a character on the LCD
        c = a;
        a = keyScan();

        Delay10KTCYx(20); //Delay for 100ms

    }

    return c;
}

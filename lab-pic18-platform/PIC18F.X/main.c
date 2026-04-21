/**********************************************************************
* File name: main.c
* 
* Descriptions: This program is modified to have two function; LCDPutString and 
* LCDPutsCir. The first function displays a string on the LCD until the last character is displayed
* and the second function displays message until the last character is displayed that will continue 
* on both lines of the LCD where the characters on the first lines are shifted to the right. Also, in the
* while loop, a message scrolls to the right every 1s with the help of a delay function. 
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Author            Date      		Comments on this revision
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Amritpal Parihar  Nov 15, 2018            
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*
* Additional notes:
**********************************************************************/

#include <xc.h>
#include <delays.h>
#include "../common/lcd.h"
#include "../common/initBoard.h"

#define MS50 10
#define MS100 20
#define S1 100

int main(void) {
    initOscillator();
    initIO();
    LCDInit();
    LCDClear();
    
    //Part 1
    
    //Function 1
    /*LCDPos(6);		// set the cursor at position 6
    LCDPutString ("Hello");*/

    //Function 2
    //LCDPutsCir("Hey, my name is Amritpal Parihar and I am awesome", 0);
    
     int pos = 0; //Position
    
    while (1) {
        
        //Part 2
        
        //Continue displaying the message on the first line of the LCD if the position is at 40 
        if(pos == 40){
            pos = 0; //Reset position
        }

         LCDPutsCir("Hey, my nm jk ui io op hhhjhhhnnnm", pos++); //Put at string on a LCD and move it to the right by 1 
         Delay10KTCYx(S1); // 1S delay
         LCDClear(); //Clear LCD
	}
}

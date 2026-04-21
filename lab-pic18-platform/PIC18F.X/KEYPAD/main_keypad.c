/**********************************************************************
* File name: main_keypad.c
* 
* Descriptions: This program reads the 4x4 keyboard on the LAB1-X board and displays a    
*               character to the LCD when any button is pressed. There are three functions 
*               used; init_keyb() to configure the keyboard, keyScan() to read the keyboard
*               and return a character to display it on the LCD, and keyDebounce() to wait for 
*               a key release to preventing key bouncing. 
*
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Author            Date      		Comments on this revision
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Amritpal Parihar  Nov 29, 2018            
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*  
* Additional notes:        
**********************************************************************/

#include <xc.h>
#include <delays.h>
#include "../../common/lcd.h"
#include "keyboard.h" 
#include "../../common/initBoard.h"

#define MS50 10
#define MS100 20
#define S1 100

int main(void) {
    initOscillator();
    initIO();
    LCDInit();
    LCDClear();
    
    init_keyb();
    
    char Val; //Character of button that was pressed
    
    while (1) {
      
      Val = keyDebounce(); //Get character of button that was pressed
      
      //If a button is pressed, display the character of it on LCD
      if(Val != 0XFF){
          
          LCDPut(Val); 
      }
	}
}

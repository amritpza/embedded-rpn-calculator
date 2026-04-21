/**********************************************************************
* File name: main_rpn_cal.c
* 
* Descriptions: The program implements a Reverse Polish Notation (RPN) calculator on a LAB 1-X board. The stack size is 10
*               where a maximum of 10 numbers can be stored and operations; * / - + can be done on them. The two latest values
*               stored on the stack are the operands and the result is stored in the stack. 
* 
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Author            Date      		Comments on this revision
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* Amritpal Parihar  Dec 10, 2018            
*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*  
* Additional notes:
**********************************************************************/

#include <xc.h>
#include <delays.h>
#include "../../common/lcd.h"
#include "../KEYPAD/keyboard.h"
#include "../RPN_CAL/rpn.h"
#include "../../common/initBoard.h"

#define MS50 10
#define MS100 20
#define S1 100

int main(void) {
    initOscillator();
    initIO();
    LCDInit();
    LCDClear();
    
    init_keyb(); //Initialize keyboard configurations 
    
    char C_NUM[70]; //String to store input numbers
    char op; //Store operation character
    
    double converter; //Used to store numbers in double format
    
    double a; //Operand one (latest stored value)
    double b; //Operand two (second latest stored value)
    double result; //Result of doing operations with a and b
    
    //Continously read input from keyboard and do calculations RPN style
    while (1) {
      
      op = getop(C_NUM); //Return operation character and store numbers in string
      
      switch(op){
          
          //If = is pressed, CONVERTS STRING TO FLOAT AND PUSH ON THE STACK
          case '=':
                    LCDClear(); //Clear LCD
                    converter = atof(C_NUM); //Convert number to double
                    push(converter); //Push the number into the stack
                    break; 
                    
          //If + is pressed, POP THE LATEST TWO VALUES, ADD THEM AND PUSH THE RESULT       
          case '+':
                   a = pop();
                   b = pop ();
                   result = b + a;
                   push(result);
                   break; 
                   
          //If * is pressed, POP THE LATEST TWO VALUES, MULTIPLY THEM AND PUSH THE RESULT 
          case '*':
                    a = pop();
                    b = pop ();
                    result = b * a;
                    push(result);
                    break; 
                    
          //If - is pressed, POP THE LATEST TWO VALUES, SUBSTRACT THEM AND PUSH THE RESULT          
          case '-':
                   a = pop();
                   b = pop ();
                   result = b - a;
                   push(result);
                   break; 
                   
          //If / is pressed, POP THE LATEST TWO VALUES, DIVIDE THEM AND PUSH THE RESULT         
          case '/':
                    a = pop();
                    b = pop ();
                    
                    //If dividand is zero, display Can't divide by zero on LCD else do the operation and push to stack
                    if(a == 0){
                        LCDPutsCir("Can't divide by zero",0);
                        Delay10KTCYx(500); //2.5s delay
                    }
                    else{
                       result = b / a;
                       push(result);
                    }
                    break;

      }
      
      //Execute function to store numbers in a string until a operation character is pressed which is returned          
      displayStack();
      
	}
}

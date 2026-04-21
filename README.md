# 📟 Embedded Reverse Polish Notation Calculator on PIC18 (Keypad + LCD)

## 🚀 Project Summary
This project implements a Reverse Polish Notation (RPN) calculator on a LAB-X1 board containing PIC18F4620 microcontroller, using a 4x4 matrix keypad for input and an LCD display for output.

It demonstrates:
- Low-level hardware interfacing (GPIO, registers)
- Modular embedded C design
- Stack-based computation (LIFO)
- Real-time user input handling

## 🎯 Key Features
- 🔢 RPN-based calculator engine (`+ - * /`)
- ⌨️ Custom keypad scanning with debouncing
- 📺 LCD-based stack display
- 🧠 Fixed-size stack implementation (depth = 10)
- ⚠️ Error handling (overflow, underflow, divide-by-zero)

## 🧱 Tech Stack
- **Language:** C  
- **Microcontroller:** PIC18F4620  
- **IDE:** MPLAB X  
- **Hardware:**
  - LAB-X1 Board
  - PICkit 3 Programmer

## ⌨️ Keypad Layout
    /	7	8	9
  
    `*` 4	5	6
  
    `-`	1	2	3

    `+`	=	0	.

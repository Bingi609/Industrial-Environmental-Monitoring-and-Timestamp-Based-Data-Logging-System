//KeyPd_Defines.h

// Include the LPC21xx header file.
#include<LPC21xx.h>
// Include the data type definitions.
#include"types.h"

// Define the row 0 pin number (P1.16).
#define R0 16//p1.16

// Define the row 1 pin number (P1.17).
#define R1 17

// Define the row 2 pin number (P1.18).
#define R2 18

// Define the row 3 pin number (P1.19).
#define R3 19

// Define the column 0 pin number (P1.20).
#define C0 20

// Define the column 1 pin number (P1.21).
#define C1 21

// Define the column 2 pin number (P1.22).
#define C2 22

// Define the column 3 pin number (P1.23).
#define C3 23//p1.23

// Declare the RTC menu array as an external variable.
extern u8 rtc_menu[8][15];

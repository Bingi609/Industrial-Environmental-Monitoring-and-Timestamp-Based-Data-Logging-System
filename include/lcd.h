//lcd.h

// Include the data type definitions.
#include"types.h"

// Function declaration to initialize the LCD.
void InitLCD(void);

// Function declaration to send a command to the LCD.
void CmdLCD(u8);

// Function declaration to display a single character on the LCD.
void CharLCD(u8);

// Function declaration to display a data byte on the LCD.
void DispLCD(u8);

// Function declaration to display a string on the LCD.
void StrLCD(u8 *);

// Function declaration to display an integer on the LCD.
void IntLCD(s32);

// Function declaration to display a floating-point value on the LCD.
void FltLCD(f32);

// Function declaration to store a custom character pattern in LCD CGRAM.
void StoreCustCharFont(void);

//lcd_defines1.h

// HD44780 LCD command definitions.

// Command to clear the LCD display.
#define CLEAR_LCD 0X01

// Command to return the cursor to its home position.
#define RET_CUR_HOME 0X02

// Command to move the cursor one position to the right.
#define SHIFT_CUR_RIGHT 0X06

// Command to move the cursor one position to the left.
#define SHIFT_CUR_LEFT  0X07

// Command to turn off the LCD display.
#define DSP_OFF 0X08

// Command to turn on the display and turn off the cursor.
#define DSP_ON_CUR_OFF 0X0C

// Command to turn on the display and show the cursor.
#define DSP_ON_CUR_ON 0X0E

// Command to turn on the display and make the cursor blink.
#define DSP_ON_CUR_BLINK 0X0F

// Command to shift the entire display to the left.
#define SHIFT_DISP_LEFT 0X10

// Command to shift the entire display to the right.
#define SHIFT_DISP_RIGHT 0X14

// Configure the LCD for 8-bit mode with one line.
#define MODE_8BIT_1LINE 0X30

// Configure the LCD for 4-bit mode with one line.
#define MODE_4BIT_1LINE 0X20

// Configure the LCD for 8-bit mode with two lines.
#define MODE_8BIT_2LINE 0X38

// Configure the LCD for 4-bit mode with two lines.
#define MODE_4BIT_2LINE 0X28

// Set the cursor to the first position of line 1.
#define GOTO_LINE1_POS0 0X80

// Set the cursor to position 11 of line 1.
#define GOTO_LINE1_POS11 0X8B

// Set the cursor to position 13 of line 1.
#define GOTO_LINE1_POS13 0X8D

// Set the cursor to position 14 of line 1.
#define GOTO_LINE1_POS14 0X8E

// Set the cursor to the first position of line 2.
#define GOTO_LINE2_POS0 0XC0

// Set the cursor to position 12 of line 2.
#define GOTO_LINE2_POS12 0XCC

// Set the cursor to the first position of line 3.
#define GOTO_LINE3_POS0 0X94

// Set the cursor to the first position of line 4.
#define GOTO_LINE4_POS0 0XD4

// Set the starting address of LCD CGRAM.
#define GOTO_CGRAM_START 0X40

// Define the LCD data lines (P0.5 to P0.12).
#define LCD_DAT 0xff//data lines --P0.5-P0.12

// Define the LCD Register Select pin (P0.13).
#define RS 13 //P0.13

// Define the LCD Enable pin (P0.14).
#define EN 14 //P0.14

// Define the LCD Read/Write pin (P0.15).
#define RW 15 //P0.15


// Define the bit mask for the Register Select pin.
#define rs 1<<RS

// Define the bit mask for the Enable pin.
#define en 1<<EN

// Define the bit mask for the Read/Write pin.
#define rw 1<<RW

//main.h

// Include the LPC21xx header file.
#include<LPC21xx.h>
// Include the data type definitions.
#include "types.h"
// Include the delay function declarations.
#include "delay.h"
// Include the general definitions.
#include "defines.h"
// Include the LCD register and command definitions.
#include "lcd_defines.h"
// Include the LCD function declarations.
#include "lcd.h"
// Include the RTC register and configuration definitions.
#include "rtc_defnes.h"
// Include the RTC function declarations.
#include "rtc.h"
// Include the UART register and configuration definitions.
#include "uart_defines.h"
// Include the UART function declarations.
#include "uart.h"
// Include the ADC register and configuration definitions.
#include "adc_defines.h"
// Include the ADC function declarations.
#include "adc.h"
// Include the LM35 temperature sensor function declarations.
#include "lm35.h"
// Include the keypad definitions.
#include "Kpm_Defines.h"
// Include the keypad function declarations.
#include "Kpm.h"

// Declare TT as an external variable.
extern u32 TT;
// Declare tt as an external variable.
extern f32 tt;
extern u32 flag;
// Declare the RTC configuration request flag as an external volatile variable.
extern volatile unsigned char rtc_config_requested;

// Function declaration to initialize all peripherals.
void all_init(void);

// Function declaration to enter menu edit mode.
void menu_edit_mode(void);

// Function declaration to handle alert information.
void alert_info(void);

// Function declaration to display system information.
void disp_info(void);

// Function declaration to display alert information on the LCD.
void Alert_Info_On_LCD(void);

// Function declaration to display system information through UART.
void Info_On_UART(void);

// Function declaration to display system information on the LCD.
void Info_On_LCD(void);

// Function declaration to transmit alert information through UART.
void ALERT_Info_On_UART(void);

// Function declaration for the external interrupt 1 service routine.
void __irq EINT1_ISR(void);

// Function declaration to initialize external interrupt 1.
void EINT1_Init(void);

// Function declaration to display the main menu.
void MAIN_MENU(void);

// Function declaration to display the RTC menu.
void RTC_MENU(void);

// Function declaration to edit RTC information.
void Edit_RTC_Info(void);

// Function declaration to get the day of the week from the date.
u8 GetDayFromDate(void);

// Function declaration to read a number from the keypad.
u32 Num_from_KeyPd(void);

// Function declaration to edit the temperature threshold.
void EDIT_TT(void);

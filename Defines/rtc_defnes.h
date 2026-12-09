//rtc_defines.h
// Prevent this header file from being included more than once.
#ifndef RTC_DEFINES_H
// Define the RTC header guard.
#define RTC_DEFINES_H

// System clock and peripheral clock definitions
// Set the oscillator frequency to 12 MHz.
#define FOSC 12000000
// Set the CPU clock to five times the oscillator frequency.
#define CCLK (5*FOSC)
// Set the peripheral clock to one-fourth of the CPU clock.
#define PCLK (CCLK/4)

// RTC configuration values
// Calculate the integer prescaler value for a 32.768 kHz RTC clock.
#define PREINT_VAL ((PCLK/32768)-1)
// Calculate the fractional prescaler value.
#define PREFRAC_VAL (PCLK-(PREINT_VAL+1)*32768)

// RTC control register bits
// Enable the RTC.
#define RTC_ENABLE  (1<<0)
// Reset the RTC.
#define RTC_RESET   (1<<1)
// Select the RTC clock source.
#define RTC_CLKSRC  (1<<4)

//#define _LPC2148


// End the include guard.
#endif

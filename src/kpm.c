//KeyPd.c

// Include the LPC21xx header file.
#include<LPC21xx.h>
// Include the keypad pin definitions.
#include"kpm_defines.h"
// Include the user-defined data types.
#include"types.h"

// Declare a lookup table to store the keypad values.
u8 LUT[][4]={1,2,3,'A',
             // Store the values of the second row.
             4,5,6,'B',
             // Store the values of the third row.
             7,8,9,'C',
             // Store the values of the fourth row.
             '*',0,'#','D'};

// Initialize the keypad GPIO pins.
void KeyPdInit(void)
{
                // Configure R0, R1, R2 and R3 as output pins.
                IODIR1|=((1<<R0)|(1<<R1)|(1<<R2)|(1<<R3));
            // P1.16 to P1.19 are configured as output pins.
                // Set all row pins to LOW.
                IOCLR1=((1<<R0)|(1<<R1)|(1<<R2)|(1<<R3));
                // Initialize all rows to LOW.

}

// Check the status of the keypad columns.
u8 ColStat(void)
{
        // Check whether all four column pins are HIGH.
        if((((IOPIN1>>20)&0x0f)==0x0f))
                // Return 1 if all columns are HIGH.
                return 1;
        // Execute this block if the condition is false.
        else
                // Return 0 if any column is LOW.
                return 0;
}

// Identify the pressed key and return its value.
u8 KeyVal(void)
{
                // Declare variables to store the detected row and column numbers.
                char row_val=0,col_val=0;
                // Set row R0 to LOW.
                IOCLR1=(1<<R0);
                // Set rows R1, R2 and R3 to HIGH.
                IOSET1=((1<<R1)|(1<<R2)|(1<<R3));
                // Check whether any column pin becomes LOW.
                if((((IOPIN1>>20)&0x0f)!=0x0f))
                {
                        // Store the row number 0.
                        row_val=0;
                        // Jump to colcheck to identify the pressed column.
                        goto colcheck;
                }
                // Set row R1 to LOW.
                IOCLR1=(1<<R1);
                // Set rows R0, R2 and R3 to HIGH.
                IOSET1=((1<<R0)|(1<<R2)|(1<<R3));
                // Check whether any column pin becomes LOW.
                if((((IOPIN1>>20)&0x0f)!=0x0f))
                {
                        // Store the row number 1.
                        row_val=1;
                        // Jump to colcheck to identify the pressed column.
                        goto colcheck;
                }
                // Set row R2 to LOW.
                IOCLR1=(1<<R2);
                // Set rows R0, R1 and R3 to HIGH.
                IOSET1=((1<<R0)|(1<<R1)|(1<<R3));
                // Check whether any column pin becomes LOW.
                if((((IOPIN1>>20)&0x0f)!=0x0f))
                {
                        // Store the row number 2.
                        row_val=2;
                        // Jump to colcheck to identify the pressed column.
                        goto colcheck;
                }
                // Set row R3 to LOW.
                IOCLR1=(1<<R3);
                // Set rows R0, R1 and R2 to HIGH.
                IOSET1=((1<<R0)|(1<<R1)|(1<<R2));
                // Check whether any column pin becomes LOW.
                if((((IOPIN1>>20)&0x0f)!=0x0f))
                        // Store the row number 3.
                        row_val=3;
                // Define the colcheck label to identify the pressed column.
                colcheck:
                // Check whether column C0 is LOW.
                if(((IOPIN1>>C0)&1)==0)
                        // Store column number 0.
                        col_val=0;
                // Check whether column C1 is LOW.
                else if(((IOPIN1>>C1)&1)==0)
                        // Store column number 1.
                        col_val=1;
                // Check whether column C2 is LOW.
                else if(((IOPIN1>>C2)&1)==0)
                        // Store column number 2.
                        col_val=2;
                // If none of the above columns is LOW, select column 3.
                else
                        // Store column number 3.
                        col_val=3;

                // Set all row pins to LOW.
                IOCLR1=((1<<R0)|(1<<R1)|(1<<R2)|(1<<R3));
        // Initialize all rows to LOW.

                // Return the keypad value using the detected row and column.
                return(LUT[row_val][col_val]);

}

//defines1.h

// Macro to set the specified bit to 1.
#define SETBIT(WORD,BP) WORD|=1<<BP

// Macro to clear the specified bit to 0.
#define CLRBIT(WORD,BP) WORD&=~(1<<BP)

// Macro to toggle the specified bit.
#define CPLBIT(WORD,BP) WORD^=(1<<BP)

// Macro to write a value (0 or 1) to the specified bit.
#define WRITEBIT(WORD,BP,BIT) WORD=((WORD&~(1<<BP))|(BIT<<BP))

// Macro to write a 4-bit value to the specified nibble.
#define WRITENIBBLE(WORD,SBP,NIBBLE) WORD=((WORD&~(0xf<<SBP))|(NIBBLE<<SBP))

// Macro to write an 8-bit value to the specified byte.
#define WRITEBYTE(WORD,SBP,BYTE) WORD=((WORD&~(0xff<<SBP))|(BYTE<<SBP))

// Macro to write a 16-bit value to the specified half-word.
#define WRITEHWORD(WORD,SBP,HWORD) WORD=((WORD&~(0xffff<<SBP))|(HWORD<<SBP))


// Macro to read the value of the specified bit.
#define READBIT(WORD,BP) (WORD>>BP)&1

// Define the VIC channel number for External Interrupt 1.
#define EINT1_VIC_CHNO 15

// Define the buzzer pin number as 18.
#define BUZZER 18


//main_defintion.c

#include "main.h"
		s32 hour,min,sec,date,month,year,day;
    u32 flag=0;
		f32 Temp;
		u8 key;
void all_init(void)
{
	// Initialize RTC 
    RTC_Init();

    // Initialize the LCD
    InitLCD();

    //Initialize UART
    InitUART();

    // Initialize ADC 
    Init_ADC(CH1);

    // Initialize KPM 
    KeyPdInit();
	EINT1_Init();
}

void alert_info(void)
{
	CmdLCD(CLEAR_LCD);
	SETBIT(IOSET0,BUZZER);
    Alert_Info_On_LCD();
    ALERT_Info_On_UART();
	delay_ms(500);
	CmdLCD(CLEAR_LCD);
}

void disp_info(void)
{
    SETBIT(IOCLR0,BUZZER);
	//CmdLCD(CLEAR_LCD);
    // Get and display the current time on LCD
    Info_On_LCD();
	Info_On_UART();
}

void menu_edit_mode(void)
{
    flag=1;
	UARTTxStr(" ***Main Menu Mode Activated***\n\r");

	while(flag)
    {
		//       u8 key;
		MAIN_MENU();

        while(ColStat()); //wait for sw press
        delay_ms(10);     //for avoiding keybouncing time.
        key=KeyVal();
        while(!ColStat());//wait for sw release

		CmdLCD(CLEAR_LCD);
		IntLCD(key);
		delay_ms(500);

        if(key==1)
        {
            UARTTxStr(" ***Time Editing Mode Activated***\n\r");
            RTC_MENU();
            Edit_RTC_Info();
            //MAIN_MENU();
        }
        else if(key==2)
        {
            UARTTxStr(" ***Threshold Temp Editing Mode Activated***\n\r");
            EDIT_TT();
            //MAIN_MENU();
        }
        else if(key==3)
        {
            flag=0;
			rtc_config_requested=0;
            UARTTxStr(" ***Exit From Editing Mode***\n\r");
            CmdLCD(CLEAR_LCD);
            delay_ms(10);
        }
	}
}

void __irq EINT1_ISR(void)
{
	EXTINT = (1U<<1);     //Clear EINT0 interrupt flag

	rtc_config_requested = 1;

	VICVectAddr = 0;   //Signal end of interrupt
}

void EINT1_Init(void)
{
	PINSEL0 &= ~(3U<<6);
	PINSEL0 |= 0x000000C0;

	EXTMODE |= (1U<<1);

	EXTPOLAR &= ~(1U<<1);

	EXTINT = (1U<<1);

	VICIntSelect &= ~(1U<<EINT1_VIC_CHNO);

	VICVectAddr1 = (u32)EINT1_ISR;

	VICVectCntl1 = (1U<<5)|EINT1_VIC_CHNO;

	VICIntEnable = (1U<<EINT1_VIC_CHNO);
}

void Alert_Info_On_LCD(void)
{
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("-Over Temp!");
	CmdLCD(GOTO_LINE2_POS0);
	IntLCD(Read_LM35('C'));
	StrLCD("  >  ");
	IntLCD(tt);
}

void ALERT_Info_On_UART(void)
{
    {
        UARTTxStr("Temp: ");
        UARTTxF32(tt);
		UARTTxChar(223);
        UARTTxStr("C @");
        UARTTx_SendRTC();
        UARTTxStr(" -OVER TEMP!\r\n");
    }
}

void Info_On_LCD(void)
{
    // Get and display the current time on LCD

    GetRTCTimeInfo(&hour,&min,&sec);
    DisplayRTCTime(hour,min,sec);
    DisplayTemp();
    GetRTCDateInfo(&date,&month,&year);
    DisplayRTCDate(date,month,year);
    GetRTCDay(&day);
    DisplayRTCDay(day);
}

void Info_On_UART(void)
{
	if(SEC==59)
    {
        delay_ms(1000);
		//Date     Time    Temparature
        //15/10/2026    19:30:11    29.032923�C
		UARTTx_SendRTC();
		UARTTxStr("     ");
        UARTTxF32(Read_LM35('C'));
		UARTTxChar(223);
		UARTTxChar('C');
        UARTTxStr("\r\n");
	}
}

void MAIN_MENU(void)
{
    UARTTxStr("*** Entered to Editing Mode ***\r\n");
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("1.EDIT RTC INFO");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("2.EDIT TT 3.EXIT");
}

void RTC_MENU(void)
{
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("1.H 2.M 3.S 4.D");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("5.M 6.Y 7.D 8.E");
}

void Edit_RTC_Info(void)
{
    s32 H,Mi,S,D,M,Y;
    u8 weekday;

    while(1)
    {
        u8 key;

        while(ColStat());          // wait for key press
        delay_ms(10);
        key=KeyVal();              // read key ONCE
        while(!ColStat());         // wait for key release

        switch(key)
        {
            case 1:     // Hour
                h:CmdLCD(CLEAR_LCD);
                StrLCD("Enter Hour:");
                H = Num_from_KeyPd();

                if(H > 23)
				{
					CmdLCD(CLEAR_LCD);
                	StrLCD("Invalid");
					delay_ms(500);
					goto h;
				}

                HOUR=H;
                break;

            case 2:     // Minute
                m:CmdLCD(CLEAR_LCD);
                StrLCD("Enter Minute:");
                Mi = Num_from_KeyPd();

                if(Mi > 59)
				{
					CmdLCD(CLEAR_LCD);
                	StrLCD("Invalid");
					delay_ms(500);
					goto m;
				}

                MIN=Mi;
                break;

            case 3:     // Second
                s:CmdLCD(CLEAR_LCD);
                StrLCD("Enter Second:");
                S = Num_from_KeyPd();

                if(S > 59)
				{
					CmdLCD(CLEAR_LCD);
                	StrLCD("Invalid");
					delay_ms(500);
					goto s;
				}

                SEC=S;
                break;

            case 4:     // Date
                d:CmdLCD(CLEAR_LCD);
                StrLCD("Enter Date:");
                D = Num_from_KeyPd();

                if(D < 1 || D > 31)
				{
					CmdLCD(CLEAR_LCD);
                	StrLCD("Invalid");
					delay_ms(500);
					goto d;
				}

                DOM=D;
                break;

            case 5:     // Month
                M:CmdLCD(CLEAR_LCD);
                StrLCD("Enter Month:");
                M = Num_from_KeyPd();

                if(M < 1 || M > 12)
				{
					CmdLCD(CLEAR_LCD);
                	StrLCD("Invalid");
					delay_ms(500);
					goto M;
				}

                MONTH=M;
                break;

            case 6:     // Year
                CmdLCD(CLEAR_LCD);
                StrLCD("Enter Year:");
                Y = Num_from_KeyPd();

                if(Y > 2026)Y = 2026;

                YEAR=Y;
                break;

            case 7:     // Day (auto)
                weekday = GetDayFromDate();
                SetRTCDay(weekday);
                CmdLCD(CLEAR_LCD);
                StrLCD("Day Updated");
                delay_ms(500);
                break;

            case 8:     // Exit & Save
                CmdLCD(CLEAR_LCD);
                StrLCD("Saved");
                delay_ms(1000);
				UARTTxStr(" ***Exit From Time Editing Mode***\n\r");
                return;
        }

        RTC_MENU();
    }
}

u32 Num_from_KeyPd(void)
{
    u32 num = 0;
    u8 key;

    while(1)
    {
        while(ColStat());      // wait for key press
        delay_ms(10);
        key = KeyVal();        // read key once
        while(!ColStat());     // wait for key release

        if(key <= 9)
        {
            num = (num * 10) + key;
            IntLCD(key);       // display digit
        }

        // CLEAR (*)
        else if(key == '*')
        {
            if(num<10)
                num = 0;
			else
			    num=num/10;

            CmdLCD(SHIFT_DISP_LEFT);      //Move curser one position left

			CharLCD(' ');	   //Erase the last deplayed character

			CmdLCD(SHIFT_DISP_LEFT);      //Move curser left again
        }

        // ENTER (#)
        else if(key == '#')
        {
            return num;
        }
    }
}

u8 GetDayFromDate(void)
{
   u8 key;

   CmdLCD(CLEAR_LCD);
   CmdLCD(GOTO_LINE1_POS0);
   StrLCD("0-S 1-M 2-T 3-W");
   CmdLCD(GOTO_LINE2_POS0);
   StrLCD("4-T 5-F 6-S");

   while(1)
   {
      while(ColStat());
      delay_ms(10);
      key=KeyVal();
      while(!ColStat());

      if(key>=0 && key<=6)
      {
         return key;
      }
   }
}

void EDIT_TT(void)
{
   // extern u32 SP;
    CmdLCD(CLEAR_LCD);

    while(!ColStat());    // wait until key is released
    delay_ms(200);

    StrLCD("Enter TT:");

    TT=Num_from_KeyPd();   // take value from keypad
	CmdLCD(CLEAR_LCD);
	IntLCD(TT);
	delay_ms(500);

    if(TT>50) TT=50;    // safety limit (LM35)

    CmdLCD(CLEAR_LCD);
    StrLCD("TT Saved");
    delay_ms(500);
	UARTTxStr(" ***Exit From Threshold Temp Editing Mode***\n\r");
}


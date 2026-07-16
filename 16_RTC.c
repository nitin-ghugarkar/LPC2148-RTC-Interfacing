/*=========================================================
    LPC2148 RTC + LCD (8 BIT MODE)
    ------------------------------------------------
    CPU Clock  : 60 MHz using PLL
    PCLK       : 15 MHz
    LCD Mode   : 8-bit
    RTC Crystal: 32.768 kHz

    LCD CONNECTIONS
    ------------------------------------------------
    D0 -> P0.0
    D1 -> P0.1
    D2 -> P0.2
    D3 -> P0.3
    D4 -> P0.4
    D5 -> P0.5
    D6 -> P0.6
    D7 -> P0.7

    RS -> P0.8
    RW -> P0.9
    EN -> P0.10

    LCD DISPLAY
    ------------------------------------------------
    Line1 -> DD/MM/YYYY
    Line2 -> HH:MM:SS

    TIMER0 USED FOR DELAY
==========================================================*/

#include <LPC214X.H>
#include <stdio.h>

//=====================================================
// LCD CONTROL PINS
//=====================================================

#define RS  (1<<8)
#define RW  (1<<9)
#define EN  (1<<10)

//=====================================================
// FUNCTION PROTOTYPES
//=====================================================

void PLL0_Init(void);

void timer0_delay_ms(unsigned int ms);

void lcd_init(void);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_string(char *str);

void RTC_Init(void);
void RTC_SetTime(void);

//=====================================================
// MAIN PROGRAM
//=====================================================

int main()
{
    char line1[17];
    char line2[17];

    // Initialize PLL
    PLL0_Init();

    // Initialize LCD
    lcd_init();

    // Initialize RTC
    RTC_Init();

    // Set Initial Time and Date
    RTC_SetTime();

    while(1)
    {
        //=================================================
        // DISPLAY DATE ON FIRST LINE
        //=================================================

        sprintf(line1,"%02d/%02d/%04d",
                DOM, MONTH, YEAR);	
			
        // Move cursor to first line
        lcd_cmd(0x80);
									
        // Display date
        lcd_string(line1);

        //=================================================
        // DISPLAY TIME ON SECOND LINE
        //=================================================

        sprintf(line2,"%02d:%02d:%02d",
                HOUR, MIN, SEC);

        // Move cursor to second line
        lcd_cmd(0xC0);

        // Display time
        lcd_string(line2);

        // Refresh LCD every 1 second
        timer0_delay_ms(1000);
    }
}

//=====================================================
// PLL INITIALIZATION
//=====================================================
// Fosc  = 12 MHz
// CCLK  = 60 MHz
// PCLK  = 15 MHz
//=====================================================

void PLL0_Init(void)
{
    // Enable PLL
    PLL0CON = 0x01;

    /*
        PLL0CFG Explanation

        MSEL = 4  -> M = 5
        PSEL = 1  -> P = 2

        CCLK = M x Fosc
              = 5 x 12MHz
              = 60MHz
    */

    PLL0CFG = 0x24;

    // Feed sequence
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    // Wait until PLL locks
    while(!(PLL0STAT & (1<<10)));

    // Connect PLL
    PLL0CON = 0x03;

    // Feed sequence again
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    /*
        VPBDIV = 0x00

        PCLK = CCLK/4
              = 60MHz/4
              = 15MHz
    */

    VPBDIV = 0x00;
}

//=====================================================
// RTC INITIALIZATION
//=====================================================

void RTC_Init(void)
{
    // Reset RTC counters
    CCR = 0x02;        
	
    /*
        RTC uses 32.768kHz crystal

        PREINT and PREFRAC generate
        accurate 1 second timing
    */

    PREINT  = 0x01C8; // DEC --> 456
    PREFRAC = 0x61C0; // DEC ---> 25024

    // Enable RTC
    CCR = 0x01;
}

//=====================================================
// SET INITIAL TIME AND DATE
//=====================================================

void RTC_SetTime(void)
{
    // Time
    SEC   = 30;   // 0 --> 59
    MIN   = 15;  // 0 --> 5

//12:18 PM
HOUR  = 13;  // 0 --> 23

    // Date
    DOM   = 26;
    MONTH = 6;
    YEAR  = 2026;
}

//=====================================================
// LCD INITIALIZATION
//=====================================================

void lcd_init(void)
{
    /*
        P0.0 to P0.10 as OUTPUT
    */

    IO0DIR |= 0x000007FF;

    // Initial LCD power ON delay
    timer0_delay_ms(20);

    // 8-bit mode, 2 lines, 5x7 matrix
    lcd_cmd(0x38);

    // Display ON Cursor OFF
    lcd_cmd(0x0C);

    // Auto increment cursor
    lcd_cmd(0x06);

    // Clear display
    lcd_cmd(0x01);
}

//=====================================================
// LCD COMMAND FUNCTION
//=====================================================

void lcd_cmd(unsigned char cmd)
{
    // Clear old data
    IO0CLR = 0x000007FF;

    /*
        Put command on data bus
        P0.0 to P0.7
    */

    IO0SET = cmd;

    // RS = 0 for command
    IO0CLR = RS;

    // RW = 0 for write
    IO0CLR = RW;

    // Generate Enable pulse
    IO0SET = EN;

    timer0_delay_ms(2);

    IO0CLR = EN;

    timer0_delay_ms(2);
}

//=====================================================
// LCD DATA FUNCTION
//=====================================================

void lcd_data(unsigned char data)
{
    // Clear old data
    IO0CLR = 0x000007FF;

    /*
        Put data on LCD bus
        P0.0 to P0.7
    */

    IO0SET = data;

    // RS = 1 for data
    IO0SET = RS;

    // RW = 0 for write
    IO0CLR = RW;

    // Enable pulse
    IO0SET = EN;

    timer0_delay_ms(2);

    IO0CLR = EN;

    timer0_delay_ms(2);
}

//=====================================================
// LCD STRING FUNCTION
//=====================================================

void lcd_string(char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}

//=====================================================
// TIMER0 DELAY FUNCTION
//=====================================================
// PCLK = 15MHz
//
// Timer frequency = 15MHz
//
// Prescaler value:
// PR = 14999
//
// Timer increment:
// 15MHz / 15000 = 1000Hz
//
// Therefore:
// 1 increment = 1ms
//=====================================================

void timer0_delay_ms(unsigned int ms)
{
    // Reset Timer Counter and Prescale Counter
    T0TCR = 0x02;

    // Prescaler value for 1ms delay
    T0PR = 14999;

    // Reset Timer Counter value
    T0TC = 0;

    // Enable Timer
    T0TCR = 0x01;

    // Wait until desired milliseconds completed
    while(T0TC < ms);

    // Stop Timer
    T0TCR = 0x00;
}
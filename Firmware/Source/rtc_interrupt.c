/*
 * File Name: rtc_menu.c
 * Description: Source file for RTC menu and lab access-time configuration.
 *              Provides options to edit RTC time, date, day and lab
 *              opening and closing times through the keypad and LCD.
 */
#include <LPC214x.h>       // Includes LPC214x/LPC21xx microcontroller register definitions.
#include "types.h"         // Includes user-defined data types such as u8 and u32.
#include "lcd.h"           // Contains LCD function declarations.
#include "lcd_defines.h"   // Contains LCD command and position macros.
#include "kpm.h"           // Contains keypad function declarations.
#include "kpm_defines.h"   // Contains keypad-related definitions.
#include "delay.h"         // Contains delay function declarations.
#include "rtc_defines.h"   // Contains RTC register and bit definitions.
#include "ext_interrupt.h" // Contains external interrupts declaratios
#include "rtc.h"           // Includes RTC function declarations.

/* Global variables used to store the laboratory opening time.
   ON_HOUR - Opening hour.
   ON_MIN  - Opening minute.
   ON_SEC  - Opening second. */
u32 ON_HOUR = 7;
u32 ON_MIN = 0;
u32 ON_SEC = 0;

/* Global variables used to store the laboratory closing time.
   OFF_HOUR - Closing hour.
   OFF_MIN  - Closing minute.
   OFF_SEC  - Closing second. */
u32 OFF_HOUR = 20;
u32 OFF_MIN = 30;
u32 OFF_SEC = 0;


/* Displays the main RTC editing menu on the LCD.
   Allows the user to select time editing, date editing,
   access-time configuration or exit.

   No arguments and no return value. */
void rtc_edit_display(void)
{
    u8 key;  // Stores the key pressed by the user.

    InitLCD();  // Initializes the LCD.

    StrLCD("RTC EDIT MENU");  // Displays the RTC editing menu title.
    delay_s(1);               // Waits for one second.

RTC_MENU:
    CmdLCD(CLEAR_LCD);        // Clears the LCD display.
    CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first line.
    StrLCD("1.TIME 2.DATE");  // Displays time and date options.

    CmdLCD(GOTO_LINE2_POS0);  // Moves the cursor to the second line.
    StrLCD("3.ACCESS 4.EXIT"); // Displays access and exit options.

    while(1)
    {
        key = KeyScan();  // Reads the key pressed on the keypad.
        delay_s(1);       // Provides a delay after key detection.

        switch(key)
        {
            case '1':
                TIME_EDIT_MENU();  // Opens the time editing menu.

                CmdLCD(CLEAR_LCD);
                StrLCD("TIME UPDATED");  // Displays the update message.
                delay_ms(500);

                goto RTC_MENU;  // Returns to the main RTC menu.

            case '2':
                DATE_EDIT_MENU();  // Opens the date editing menu.

                CmdLCD(CLEAR_LCD);
                StrLCD("DATE UPDATED");
                delay_ms(500);

                goto RTC_MENU;  // Returns to the main RTC menu.

            case '3':
                ACCESS_EDIT_MENU();  // Opens the lab access-time menu.

                CmdLCD(CLEAR_LCD);
                StrLCD("LAB ACCESSED");
                delay_ms(500);

                goto RTC_MENU;  // Returns to the main RTC menu.

            case '4':
                goto RTC_EXIT;  // Jumps to the exit section.

            default:
                break;  // Ignores invalid key presses.
        }
    }

RTC_EXIT:
    CmdLCD(CLEAR_LCD);       // Clears the LCD.
    StrLCD("EXITING MENU");  // Displays the exit message.
    delay_ms(500);

    return;  // Returns to the calling function.
}


/* Displays the laboratory access-time configuration menu.
   Allows the user to edit opening time, closing time or exit.

   No arguments and no return value. */
void ACCESS_EDIT_MENU(void)
{
    u8 key;  // Stores the key pressed by the user.

ACCESS_MENU:
    CmdLCD(CLEAR_LCD);
    StrLCD("1.ON-T  2.OFF-T");  // Displays ON-time and OFF-time options.

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("3.EXIT MENU");      // Displays the exit option.

    while(1)
    {
        key = KeyScan();  // Reads the keypad input.
        delay_s(1);

        switch(key)
        {
            case '1':
                EDIT_ON_TIME();  // Calls the function to set lab opening time.
                goto ACCESS_MENU;

            case '2':
                EDIT_OFF_TIME();  // Calls the function to set lab closing time.
                goto ACCESS_MENU;

            case '3':
                return;  // Exits the access-time menu.

            default:
                break;  // Ignores invalid key presses.
        }
    }
}


/* Displays the time editing menu.
   Allows the user to edit hours, minutes and seconds.

   No arguments and no return value. */
void TIME_EDIT_MENU(void)
{
    u8 key;  // Stores the key pressed by the user.

TIME_MENU:
    CmdLCD(CLEAR_LCD);
    StrLCD("1.HOUR 2.MIN");  // Displays hour and minute options.

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("3.SEC 4.EXIT");  // Displays second and exit options.

    while(1)
    {
        key = KeyScan();  // Reads the keypad input.
        delay_s(1);

        switch(key)
        {
            case '1':
                EDIT_HOUR();  // Calls the function to edit hours.

                CmdLCD(CLEAR_LCD);
                StrLCD("HOUR UPDATED");
                delay_ms(500);

                goto TIME_MENU;

            case '2':
                EDIT_MINUTES();  // Calls the function to edit minutes.

                CmdLCD(CLEAR_LCD);
                StrLCD("TIME UPDATED");
                delay_ms(500);

                goto TIME_MENU;

            case '3':
                EDIT_SECONDS();  // Calls the function to edit seconds.

                CmdLCD(CLEAR_LCD);
                StrLCD("SEC UPDATED");
                delay_ms(500);

                goto TIME_MENU;

            case '4':
                return;  // Exits the time editing menu.

            default:
                break;  // Ignores invalid key presses.
        }
    }
}


/* Displays the date editing menu.
   Allows the user to edit date, month, year and day.

   No arguments and no return value. */
void DATE_EDIT_MENU(void)
{
    u8 key;  // Stores the key pressed by the user.

DATE_MENU:
    CmdLCD(CLEAR_LCD);
    StrLCD("1.DT 2.MN 3.YR");  // Displays date, month and year options.

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("4.DY 5.EXIT");    // Displays day and exit options.

    while(1)
    {
        key = KeyScan();  // Reads the keypad input.
        delay_s(1);

        switch(key)
        {
            case '1':
                EDIT_DATE();  // Calls the function to edit date.

                CmdLCD(CLEAR_LCD);
                StrLCD("DATE UPDATED");
                delay_ms(500);

                goto DATE_MENU;

            case '2':
                EDIT_MONTH();  // Calls the function to edit month.

                CmdLCD(CLEAR_LCD);
                StrLCD("MONTH UPDATED");
                delay_ms(500);

                goto DATE_MENU;

            case '3':
                EDIT_YEAR();  // Calls the function to edit year.

                CmdLCD(CLEAR_LCD);
                StrLCD("YEAR UPDATED");
                delay_ms(500);

                goto DATE_MENU;

            case '4':
                EDIT_DAY();  // Calls the function to edit the day of the week.

                CmdLCD(CLEAR_LCD);
                StrLCD("DAY UPDATED");
                delay_ms(500);

                goto DATE_MENU;

            case '5':
                return;  // Exits the date editing menu.

            default:
                break;  // Ignores invalid key presses.
        }
    }
}


/* Accepts and updates the RTC hour value.
   Valid hour range: 0 to 23.

   No arguments and no return value. */
void EDIT_HOUR(void)
{
    u32 value;  // Stores the hour entered by the user.

RETRY:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER HOURS:");

    value = ReadNum();  // Reads the numeric value from the keypad.

    if(value < 24)
    {
        HOUR = value;  // Updates the RTC hour variable.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");  // Displays an error for invalid hours.
        delay_s(1);

        goto RETRY;  // Asks the user to enter the hour again.
    }
}


/* Accepts and updates the RTC minute value.
   Valid minute range: 0 to 58 in the current condition.

   No arguments and no return value. */
void EDIT_MINUTES(void)
{
    u32 value;  // Stores the minute entered by the user.

AGAIN:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER MINUTES:");

    value = ReadNum();  // Reads the numeric value from the keypad.

    if(value < 60)
    {
        MIN = value;  // Updates the RTC minute variable.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");
        delay_s(1);

        goto AGAIN;  // Requests the minute value again.
    }
}


/* Accepts and updates the RTC second value.
   Valid second range: 0 to 58 in the current condition.

   No arguments and no return value. */
void EDIT_SECONDS(void)
{
    u32 value;  // Stores the second entered by the user.

ONCE:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER SECONDS:");

    value = ReadNum();  // Reads the numeric value from the keypad.

    if(value < 60)
    {
        SEC = value;  // Updates the RTC second variable.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");
        delay_s(1);

        goto ONCE;  // Requests the second value again.
    }
}


/* Accepts and updates the RTC date.
   Valid date range: 1 to 31.

   No arguments and no return value. */
void EDIT_DATE(void)
{
    u32 value;  // Stores the date entered by the user.

DATE:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER DATE:");

    value = ReadNum();  // Reads the date from the keypad.

    if(value >= 1 && value <= 31)
    {
        DOM = value;  // Updates the RTC date variable.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");
        delay_s(1);

        goto DATE;  // Requests the date again.
    }
}


/* Accepts and updates the RTC month.
   Valid month range: 1 to 12.

   No arguments and no return value. */
void EDIT_MONTH(void)
{
    u32 value;  // Stores the month entered by the user.

MONTHS:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER MONTH:");

    value = ReadNum();  // Reads the month from the keypad.

    if(value >= 1 && value <= 12)
    {
        MONTH = value;  // Updates the RTC month variable.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");
        delay_s(1);

        goto MONTHS;  // Requests the month again.
    }
}


/* Accepts and updates the RTC year.
   Valid year range: 2026 to 2099.

   No arguments and no return value. */
void EDIT_YEAR(void)
{
    u32 value;     // Stores the year entered by the user.
    u8 lastkey;    // Stores the last keypad key detected by ReadNum2().

YEARS:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER YEAR:");

    ReadNum2(&value, &lastkey);  // Reads the year and last key information.

    if(value >= 2026 && value <= 2099)
    {
        YEAR = value;  // Updates the RTC year variable.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");
        delay_s(1);

        goto YEARS;  // Requests the year again.
    }
}


/* Accepts and updates the RTC day of the week.
   Valid day range: 0 to 6.
   The day numbering must match the RTC driver's convention.

   No arguments and no return value. */
void EDIT_DAY(void)
{
    u32 day;  // Stores the day number entered by the user.

DAY:
    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER DAY:");

    CmdLCD(GOTO_LINE2_POS0 + 10);  // Moves the cursor to the second line.
    day = ReadNum();               // Reads the day number from the keypad.

    if(day <= 6)
    {
        SetRTCDay(day);  // Updates the RTC day-of-week register.
        delay_s(1);
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("INVALID ENTRY");
        delay_s(1);

        goto DAY;  // Requests the day number again.
    }
}


/* Accepts and stores the laboratory opening time.
   Reads opening hour, minute and second from the keypad.
   Displays access granted or access denied based on the entered values.

   No arguments and no return value. */
void EDIT_ON_TIME(void)
{
ON_TIME:
    CmdLCD(CLEAR_LCD);
    StrLCD("SET ON HOUR:");

    CmdLCD(GOTO_LINE2_POS0);
    ON_HOUR = ReadNum();  // Reads and stores the laboratory opening hour.

    CmdLCD(CLEAR_LCD);
    StrLCD("SET ON MIN:");

    CmdLCD(GOTO_LINE2_POS0);
    ON_MIN = ReadNum();   // Reads and stores the laboratory opening minute.

    CmdLCD(CLEAR_LCD);
    StrLCD("SET ON SEC:");

    CmdLCD(GOTO_LINE2_POS0);
    ON_SEC = ReadNum();   // Reads and stores the laboratory opening second.

    if(ON_HOUR >= 9 && ON_MIN > 0 && ON_SEC > 0)
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("LAB OPEN");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("ACCESS GRANTED");

        delay_ms(500);
        CmdLCD(CLEAR_LCD);

        return;  // Returns after accepting the entered values.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("LAB CLOSED");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("ACCESS DENIED");

        delay_s(1);
        CmdLCD(CLEAR_LCD);

        goto ON_TIME;  // Requests the opening time again.
    }
}


/* Accepts and stores the laboratory closing time.
   Reads closing hour, minute and second from the keypad.
   Displays access granted or access denied based on the entered values.

   No arguments and no return value. */
void EDIT_OFF_TIME(void)
{
OFF_TIME:
    CmdLCD(CLEAR_LCD);
    StrLCD("SET OFF HOUR:");

    CmdLCD(GOTO_LINE2_POS0);
    OFF_HOUR = ReadNum();  // Reads and stores the laboratory closing hour.

    CmdLCD(CLEAR_LCD);
    StrLCD("SET OFF MIN:");

    CmdLCD(GOTO_LINE2_POS0);
    OFF_MIN = ReadNum();   // Reads and stores the laboratory closing minute.

    CmdLCD(CLEAR_LCD);
    StrLCD("SET OFF SEC:");

    CmdLCD(GOTO_LINE2_POS0);
    OFF_SEC = ReadNum();   // Reads and stores the laboratory closing second.

    if(OFF_HOUR < 20 && OFF_MIN < 60 && OFF_SEC < 60)
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("LAB OPEN");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("ACCESS GRANTED");

        delay_ms(500);
        CmdLCD(CLEAR_LCD);

        return;  // Returns after accepting the entered values.
    }
    else
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("LAB CLOSED");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("ACCESS DENIED");

        delay_s(1);
        CmdLCD(CLEAR_LCD);

        goto OFF_TIME;  // Requests the closing time again.
    }
}

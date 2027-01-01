/*
 * File Name: rtc.c
 * Description: Source file for Real-Time Clock (RTC) operations.
 *              Implements RTC initialization, reading, setting and
 *              displaying time, date and day on the LCD.
 */

#include <LPC214x.h>       // Includes LPC2148 controller register definitions.
#include "types.h"          // Includes user-defined data types such as u8, u32 and s32.
#include "lcd.h"            // Includes LCD function declarations.
#include "delay.h"          // Includes delay function declarations.
#include "lcd_defines.h"    // Includes LCD command and pin definitions.
#include "rtc_defines.h"    // Includes RTC register and configuration definitions.
#include "kpm.h"             // Includes keypad function declarations.
#include "kpm_defines.h"    // Includes keypad configuration definitions.
#include "rtc.h"             // Includes RTC function declarations.

/* Stores the abbreviated names of the seven days of the week.
   Index 0 = Sunday, 1 = Monday, ..., 6 = Saturday. */
char week[][4] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

/* Global variables used to store RTC time, date and day information. */
s32 hour, min, sec, date, month, year, day;

/* Stores the key value received from the keypad. */
u8 lastkey;

/* Stores the user's menu selection and password value. */
u32 choice, pwd = 0;


/* Reads the current RTC time, date and day
   and displays the retrieved information on the LCD. */
void Display(void)
{
    // Reads the current hour, minute and second from RTC.
    GetRTCTimeInfo(&hour, &min, &sec);

    // Displays the retrieved time on the LCD.
    DisplayRTCTime(hour, min, sec);

    // Reads the current date, month and year from RTC.
    GetRTCDateInfo(&date, &month, &year);

    // Displays the retrieved date on the LCD.
    DisplayRTCDate(date, month, year);

    // Reads the current day of the week from RTC.
    GetRTCDay(&day);

    // Displays the retrieved day on the LCD.
    DisplayRTCDay(day);
}


/* Initializes the RTC peripheral.
   Resets the RTC and configures the clock source and prescaler
   according to the selected microcontroller. */
void RTC_Init(void)
{
    // Disables and resets the RTC.
    CCR = RTC_RESET;

#if (CPU == LPC2129)

    // Configures the integer part of the RTC prescaler.
    PREINT = PREINT_VAL;

    // Configures the fractional part of the RTC prescaler.
    PREFRAC = PREFRAC_VAL;

    // Enables the RTC.
    CCR = RTC_ENABLE;

#elif (CPU == LPC2148)

    // Enables the RTC using the external clock source.
    CCR = RTC_ENABLE | RTC_CLKSRC;

#endif
}


/* Reads the current RTC time from the hardware registers.
   First pointer  - Stores the current hour (0-23).
   Second pointer - Stores the current minute (0-59).
   Third pointer  - Stores the current second (0-59). */
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    // Reads the hour value from the RTC register.
    *hour = HOUR;

    // Reads the minute value from the RTC register.
    *minute = MIN;

    // Reads the second value from the RTC register.
    *second = SEC;
}


/* Displays the given RTC time on the LCD in HH:MM:SS format.
   First argument  - Hour value (0-23).
   Second argument - Minute value (0-59).
   Third argument  - Second value (0-59). */
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    // Moves the LCD cursor to the first row, first column.
    CmdLCD(GOTO_LINE1_POS0);

    // Displays the tens digit of the hour.
    CharLCD((hour / 10) + 48);

    // Displays the units digit of the hour.
    CharLCD((hour % 10) + 48);

    // Displays the time separator.
    CharLCD(':');

    // Displays the tens digit of the minute.
    CharLCD((minute / 10) + 0x30);

    // Displays the units digit of the minute.
    CharLCD((minute % 10) + 0x30);

    // Displays the time separator.
    CharLCD(':');

    // Displays the tens digit of the second.
    CharLCD((second / 10) + '0');

    // Displays the units digit of the second.
    CharLCD((second % 10) + '0');
}


/* Reads the current RTC date from the hardware registers.
   First pointer  - Stores the date (1-31).
   Second pointer - Stores the month (1-12).
   Third pointer  - Stores the year (four digits). */
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    // Reads the date value from the RTC register.
    *date = DOM;

    // Reads the month value from the RTC register.
    *month = MONTH;

    // Reads the year value from the RTC register.
    *year = YEAR;
}


/* Displays the given RTC date on the LCD in DD/MM/YYYY format.
   First argument  - Date value (1-31).
   Second argument - Month value (1-12).
   Third argument  - Year value (four digits). */
void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    // Moves the LCD cursor to the second row, first column.
    CmdLCD(GOTO_LINE2_POS0);

    // Displays the tens digit of the date.
    CharLCD((date / 10) + 48);

    // Displays the units digit of the date.
    CharLCD((date % 10) + 48);

    // Displays the date separator.
    CharLCD('/');

    // Displays the tens digit of the month.
    CharLCD((month / 10) + 0x30);

    // Displays the units digit of the month.
    CharLCD((month % 10) + 0x30);

    // Displays the date separator.
    CharLCD('/');

    // Displays the four-digit year on the LCD.
    U32LCD(year);
}


/* Updates the RTC time with the given values.
   First argument  - Hour to be set (0-23).
   Second argument - Minute to be set (0-59).
   Third argument  - Second to be set (0-59). */
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    // Sets the hour in the RTC register.
    HOUR = hour;

    // Sets the minute in the RTC register.
    MIN = minute;

    // Sets the second in the RTC register.
    SEC = second;
}


/* Updates the RTC date with the given values.
   First argument  - Date to be set (1-31).
   Second argument - Month to be set (1-12).
   Third argument  - Year to be set (four digits). */
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    // Sets the date in the RTC register.
    DOM = date;

    // Sets the month in the RTC register.
    MONTH = month;

    // Sets the year in the RTC register.
    YEAR = year;
}


/* Reads the current day of the week from RTC.
   Pointer argument - Stores the day of the week.
   0 = Sunday, 1 = Monday, ..., 6 = Saturday. */
void GetRTCDay(s32 *day)
{
    // Reads the day of the week from the RTC register.
    *day = DOW;
}


/* Displays the current day of the week on the LCD.
   Argument - Day of the week (0 = Sunday, ..., 6 = Saturday). */
void DisplayRTCDay(u32 day)
{
    // Moves the LCD cursor to the first row, twelfth column.
    CmdLCD(GOTO_LINE1_POS0 + 11);

    // Displays the corresponding abbreviated day name.
    StrLCD((char *)week[day]);
}


/* Sets the day of the week in the RTC.
   Argument - Day to be set (0 = Sunday, ..., 6 = Saturday). */
void SetRTCDay(u32 day)
{
    // Updates the day of the week in the RTC register.
    DOW = day;
}


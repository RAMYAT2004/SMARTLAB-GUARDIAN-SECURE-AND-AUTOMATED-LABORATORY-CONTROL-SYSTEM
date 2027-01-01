/*
 * File Name: main.c
 * Project Name: Smart Lab Guardian
 * Description:
 * Main program that integrates the LCD, keypad, RTC, external
 * interrupts, and RC5 remote-control modules.
 *
 * Main operations:
 * 1. Initialize all hardware peripherals.
 * 2. Display the welcome message.
 * 3. Accept and verify the password through the keypad.
 * 4. Initialize RTC time, date, and day.
 * 5. Continuously display RTC information.
 * 6. Handle emergency shutdown through EINT0.
 * 7. Handle RTC settings through EINT1.
 * 8. Control LEDs using an RC5 infrared remote.
 */

#include <LPC214x.h>       // Includes LPC214x microcontroller register definitions.
#include "types.h"         // Includes user-defined data types.
#include "lcd.h"           // Includes LCD function declarations.
#include "lcd_defines.h"   // Includes LCD commands and pin definitions.
#include "delay.h"         // Includes software delay function declarations.
#include "kpm.h"           // Includes keypad function declarations.
#include "kpm_defines.h"   // Includes keypad pin and key definitions.
#include "rtc.h"           // Includes RTC function declarations.
#include "rtc_defines.h"   // Includes RTC clock and control definitions.
#include "eint.h"          // Includes external interrupt function declarations.
#include "eint_defines.h"  // Includes external interrupt pin definitions.
#include "ext_interrupt.h" // Includes rtc and shutdown interrupt declarations
#include "rc5.h"           // Includes RC5 remote-control function declarations.
#include "rc5_defines.h"   // Includes RC5 timing and TSOP pin definitions.


/* Variables used to store the received RC5 frame information
   and RTC-related status information. */
u32 address, command, toggle, rtc_stop;


/* External RTC variables defined in the RTC source file.
   These variables hold the current time, date, month, year, and day. */
extern s32 hour, min, sec, date, month, year, day;


/* Enumeration representing the days of the week.
   Values are assigned automatically starting from 0.

   SUN = 0
   MON = 1
   TUE = 2
   WED = 3
   THU = 4
   FRI = 5
   SAT = 6 */
enum days {SUN, MON, TUE, WED, THU, FRI, SAT};


/* External interrupt status flags.
   These variables are defined in the EINT source file.

   emergency_flag:
   Set when the emergency external interrupt occurs.

   rtc_edit_flag:
   Set when the RTC settings external interrupt occurs. */
extern u32 emergency_flag;
extern u32 rtc_edit_flag;


/* Variables used to identify repeated RC5 remote-control frames.

   last_address - Stores the address of the previously accepted frame.
   last_command - Stores the command of the previously accepted frame.
   last_toggle  - Stores the toggle bit of the previously accepted frame.
   previous_key_valid - Indicates whether a previous frame was stored. */
extern unsigned int last_address;
extern unsigned int last_command;
extern unsigned int last_toggle;
extern unsigned char previous_key_valid;


/*
 * Function Name: main
 * Description:
 * Main entry point of the Smart Lab Guardian project.
 * Initializes peripherals, verifies the password, and continuously
 * monitors RTC information, external interrupts, and RC5 commands.
 *
 * Return value:
 * int - Returns an integer to the calling environment.
 */
int main()
{
    /* Stores the password entered through the keypad. */
    u32 pwd = 0;

    /* Stores additional keypad input information returned by ReadNum2(). */
    u8 lastkey;


    /* Configure the TSOP receiver pin as an input.
       The TSOP sensor receives infrared signals from the RC5 remote. */
    IO0DIR &= ~(1 << TSOP_PIN);


    /* Configure LED1 and LED2 pins as output pins. */
    IO0DIR |= (1U << LED1) | (1U << LED2);

    /* Configure the buzzer pin as an output pin. */
    IO0DIR |= (1U << BUZZER);


    /* Initialize the LCD module. */
    InitLCD();

    /* Initialize the keypad module. */
    InitKPM();

    /* Initialize the Real-Time Clock module. */
    RTC_Init();

    /* Initialize External Interrupt 0 for emergency shutdown. */
    Init_EINT0();

    /* Initialize External Interrupt 1 for RTC settings. */
    Init_EINT1();


    /* Turn ON LED1 and LED2 initially. */
    IOSET0 = 1 << LED1;
    IOSET0 = 1 << LED2;


PWD:

    /* Clear the LCD before displaying the welcome message. */
    CmdLCD(CLEAR_LCD);

    /* Position the cursor at the beginning of the first LCD line. */
    CmdLCD(GOTO_LINE1_POS0);

    /* Display the welcome message on the first line. */
    StrLCD("WELCOME TO");

    /* Move the cursor to the beginning of the second LCD line. */
    CmdLCD(GOTO_LINE2_POS0);

    /* Display the project name on the second line. */
    StrLCD("SMART LAB");


    /* Wait for one second before displaying the password prompt. */
    delay_s(1);


    /* Clear the LCD to display the password prompt. */
    CmdLCD(CLEAR_LCD);

    /* Position the cursor at the beginning of the first line. */
    CmdLCD(GOTO_LINE1_POS0);

    /* Ask the user to enter the password. */
    StrLCD("ENTER PASSWORD");

    /* Read the numeric password entered through the keypad.
       pwd stores the entered number.
       lastkey stores additional input information. */
    ReadNum2(&pwd, &lastkey);


    /* Compare the entered password with the predefined password. */
    if(pwd != PASSWORD)
    {
        /* Clear the LCD when the entered password is incorrect. */
        CmdLCD(CLEAR_LCD);

        /* Position the cursor at the beginning of the first line. */
        CmdLCD(GOTO_LINE1_POS0);

        /* Display an error message. */
        StrLCD("WRONG PASSWORD");

        /* Wait for one second. */
        delay_s(1);

        /* Return to the password prompt. */
        goto PWD;
    }


    /* Execute this section when the entered password is correct. */

    /* Clear the LCD. */
    CmdLCD(CLEAR_LCD);

    /* Display the successful password verification message. */
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("CORRECT PASSWORD");

    /* Wait for one second. */
    delay_s(1);


    /* Clear the LCD and display the lab access status. */
    CmdLCD(CLEAR_LCD);

    /* Display the access message on the first line. */
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("LAB ACCESS ");

    /* Display the granted message on the second line. */
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("GRANTED");

    /* Wait for one second before continuing. */
    delay_s(1);

    /* Clear the LCD. */
    CmdLCD(CLEAR_LCD);


    /* ---------------- RTC INITIALIZATION ---------------- */

    /* Set the initial RTC time.
       Arguments: hours, minutes, seconds. */
    SetRTCTimeInfo(19, 44, 0);

    /* Set the initial RTC date.
       Arguments: date, month, year. */
    SetRTCDateInfo(21, 4, 2026);

    /* Set the initial day of the week.
       TUE corresponds to 2 in the days enumeration. */
    SetRTCDay(TUE);


    /* ---------------- MAIN APPLICATION LOOP ---------------- */

    /* Continuously monitor RTC, interrupts, and remote-control commands. */
    while(1)
    {
        /* Display the current RTC information on the LCD. */
        Display();


        /* ---------------- RTC SETTINGS INTERRUPT ---------------- */

        /* Check whether the RTC settings interrupt has occurred. */
        if(rtc_edit_flag == 1)
        {
            /* Enter the RTC settings menu. */
            rtc_edit_display();

            /* Clear the LCD after exiting the RTC settings menu. */
            CmdLCD(CLEAR_LCD);

            /* Reset the RTC edit flag after handling the request. */
            rtc_edit_flag = 0;
        }


        /* ---------------- EMERGENCY INTERRUPT ---------------- */

        /* Check whether the emergency interrupt has occurred. */
        if(emergency_flag == 1)
        {
            /* Clear the LCD before displaying the emergency message. */
            CmdLCD(CLEAR_LCD);

            /* Execute the emergency shutdown operation. */
            EnterShutdown();

            /* Clear the LCD after the shutdown function completes. */
            CmdLCD(CLEAR_LCD);

            /* Turn ON both LEDs after the shutdown function completes. */
            IO0SET |= (1U << LED1) | (1U << LED2);

            /* Reset the emergency flag after handling the interrupt. */
            emergency_flag = 0;
        }


        /* ---------------- RC5 REMOTE CONTROL ---------------- */

        /* Receive valid RC5 frames from the infrared remote.
           The function stores the received address, command, and toggle bit.
           The loop continues while RC5_Receive() returns a non-zero value. */
        while(RC5_Receive(&address, &command, &toggle))
        {
            /* Check whether the received frame is different from
               the previously accepted frame.

               If the address, command, and toggle bit are all identical,
               the frame is treated as a repeated frame and skipped. */
            if(!(previous_key_valid &&
                 address == last_address &&
                 command == last_command &&
                 toggle == last_toggle))
            {
                /* Store the newly accepted RC5 frame information. */
                last_address = address;
                last_command = command;
                last_toggle = toggle;

                /* Indicate that a valid previous frame is now available. */
                previous_key_valid = 1;


                /* Execute the operation corresponding to the received
                   RC5 remote-control command. */
                switch(command)
                {
                    case 1:

                        /* Turn OFF LED1 (active-low LED configuration). */
                        CmdLCD(CLEAR_LCD);
                        IOCLR0 = (1U << LED1);

                        /* Display the LED1 ON status. */
                        CmdLCD(CLEAR_LCD);
                        CmdLCD(GOTO_LINE2_POS0 + 10);
                        StrLCD("L1 ON");

                        break;


                    case 2:

                        /* Turn ON LED1 (active-low LED configuration). */
                        CmdLCD(CLEAR_LCD);
                        IOSET0 = (1U << LED1);

                        /* Display the LED1 OFF status. */
                        CmdLCD(CLEAR_LCD);
                        CmdLCD(GOTO_LINE2_POS0 + 10);
                        StrLCD("L1 OFF");

                        break;


                    case 3:

                        /* Turn OFF LED2 (active-low LED configuration). */
                        CmdLCD(CLEAR_LCD);
                        IOCLR0 = (1U << LED2);

                        /* Display the LED2 ON status. */
                        CmdLCD(CLEAR_LCD);
                        CmdLCD(GOTO_LINE2_POS0 + 10);
                        StrLCD("L2 ON");

                        break;


                    case 4:

                        /* Turn ON LED2 (active-low LED configuration). */
                        CmdLCD(CLEAR_LCD);
                        IOSET0 = (1U << LED2);

                        /* Display the LED2 OFF status. */
                        CmdLCD(CLEAR_LCD);
                        CmdLCD(GOTO_LINE2_POS0 + 10);
                        StrLCD("L2 OFF");

                        break;


                    default:

                        /* Clear the LCD when an unsupported command is received. */
                        CmdLCD(CLEAR_LCD);

                        /* Display an invalid command message. */
                        StrLCD("INVALID");

                        /* Wait for one second. */
                        delay_s(1);

                        break;
                }
            }
        }


        /* Wait until the TSOP receiver output returns to its idle state
           before attempting to receive another RC5 frame. */
        WaitIdle();
    }
}

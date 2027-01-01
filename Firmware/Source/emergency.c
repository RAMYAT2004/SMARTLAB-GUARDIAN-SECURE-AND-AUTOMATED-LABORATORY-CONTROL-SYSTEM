/*
 * File Name: emergency.c
 * Description: Source file containing the emergency shutdown function.
 *              Displays an emergency message, switches OFF both LEDs,
 *              and activates the buzzer for 2 seconds.
 */

#include <LPC214x.h>       // Includes LPC214x microcontroller register definitions.
#include "lcd.h"            // Includes LCD function declarations.
#include "lcd_defines.h"    // Includes LCD commands and pin definitions.
#include "delay.h"          // Includes software delay function declarations.
#include "eint_defines.h"   // Includes external interrupt pin definitions.


/*
 * Function Name: EnterShutdown
 * Description:
 * Performs the emergency shutdown operation.
 *
 * Operations:
 * 1. Clears the LCD display.
 * 2. Switches OFF LED1 and LED2.
 * 3. Switches ON the buzzer.
 * 4. Displays the emergency message.
 * 5. Keeps the buzzer ON for 2 seconds.
 * 6. Switches OFF the buzzer.
 *
 * Arguments: None.
 * Return value: None.
 */
void EnterShutdown(void)
{
    // Clear the LCD display before starting the emergency operation.
    CmdLCD(CLEAR_LCD);

    // Switch OFF LED1 and LED2.
    IOCLR0 = (1U << LED1) | (1U << LED2);

    // Activate the buzzer to indicate an emergency condition.
    IOSET0 = (1U << BUZZER);

    // Clear the LCD display before displaying the emergency message.
    CmdLCD(CLEAR_LCD);

    // Display the emergency warning message on the LCD.
    StrLCD("EMERGENCY");

    // Keep the buzzer active for 2 seconds.
    delay_s(2);

    // Deactivate the buzzer after the delay.
    IOCLR0 = (1U << BUZZER);
}

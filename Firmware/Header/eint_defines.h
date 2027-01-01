 /*
 * File Name: eint_defines.h
 * Description: Header file containing macro definitions for External
 *              Interrupts (EINT0 and EINT1), their pin configurations,
 *              VIC interrupt channel numbers and output pin assignments
 *              for LEDs and buzzer.
 */

#include <LPC214x.h>  // Includes LPC214x microcontroller register definitions.
#include "types.h"    // Includes user-defined data types such as u8 and u32.

/* External Interrupt 0 pin configuration.
   EINT0 is connected to P0.1.
   Used to activate the RTC editing menu. */
#define EINT0_PIN0 1

/* External Interrupt 1 pin configuration.
   EINT1 is connected to P0.3.
   Used to activate the emergency shutdown operation. */
#define EINT1_PIN0 3

/* PINSEL0 function selection bits for EINT0.
   Selects the external interrupt function for pin P0.1.
   Bits 3:2 are configured as 11. */
#define EINT0_PIN_FUNC 0X0000000C

/* PINSEL0 function selection bits for EINT1.
   Selects the external interrupt function for pin P0.3.
   Bits 7:6 are configured as 11. */
#define EINT1_PIN_FUNC 0X000000C0

/* VIC interrupt channel number assigned to EINT0.
   Used to enable and configure EINT0 in the Vector Interrupt Controller. */
#define EINT0_VIC_CHNO 14

/* VIC interrupt channel number assigned to EINT1.
   Used to enable and configure EINT1 in the Vector Interrupt Controller. */
#define EINT1_VIC_CHNO 15

/* GPIO pin assignment for LED1.
   LED1 is connected to P0.4. */
#define LED1 4

/* GPIO pin assignment for LED2.
   LED2 is connected to P0.5. */
#define LED2 5

/* GPIO pin assignment for the buzzer.
   The buzzer is connected to P0.6. */
#define BUZZER 6


/*
 * File Name: rtc_defines.h
 * Description: Header file containing clock configuration,
 *              RTC prescaler values, RTC control bit definitions,
 *              and the system password.
 */

#include <lpc214x.h>    // Includes LPC214x microcontroller register definitions.

/* Main oscillator frequency.
   The external crystal connected to the LPC2148 operates at 12 MHz. */
#define FOSC 12000000

/* CPU clock frequency.
   CCLK = FOSC * 5, resulting in 60 MHz. */
#define CCLK (FOSC*5)

/* Peripheral clock frequency.
   PCLK = CCLK / 4, resulting in 15 MHz. */
#define PCLK (CCLK/4)

/* Integer prescaler value for the RTC.
   Used to generate the required 32.768 kHz clock from PCLK. */
#define PREINT_VAL  ((int) ((PCLK / 32768) - 1))

/* Fractional prescaler value for the RTC.
   Compensates for the difference between PCLK and the
   integer prescaler contribution. */
#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768))

/* RTC control register bit definitions. */

/* Enables the RTC when set to 1. */
#define RTC_ENABLE (1<<0)

/* Resets the RTC when set to 1. */
#define RTC_RESET (1<<1)

/* Selects the RTC clock source when set to 1. */
#define RTC_CLKSRC (1<<4)

/* Default password required for system access. */
#define PASSWORD 2222

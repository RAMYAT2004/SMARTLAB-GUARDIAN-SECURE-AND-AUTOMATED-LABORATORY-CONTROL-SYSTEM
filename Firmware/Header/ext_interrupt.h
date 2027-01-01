/*
 * File Name: rtc_menu.h
 * Description: Header file containing function declarations
 *              for RTC settings and equipment access-time configuration.
 */

/* Performs emergency shutdown of the equipment.
   Switches OFF the LEDs, activates the buzzer,
   displays the emergency message on the LCD
   and switches OFF the buzzer after the delay.
   No arguments and no return value. */
void EnterShutdown(void);

/* ---------------- RTC TIME EDITING ---------------- */

/* Allows the user to edit the seconds value of the RTC. */
void EDIT_SECONDS(void);

/* Allows the user to edit the minutes value of the RTC. */
void EDIT_MINUTES(void);

/* Allows the user to edit the hours value of the RTC. */
void EDIT_HOUR(void);


/* ---------------- RTC DATE EDITING ---------------- */

/* Allows the user to edit the date value of the RTC. */
void EDIT_DATE(void);

/* Allows the user to edit the month value of the RTC. */
void EDIT_MONTH(void);

/* Allows the user to edit the year value of the RTC. */
void EDIT_YEAR(void);

/* Allows the user to edit the day of the week in the RTC. */
void EDIT_DAY(void);


/* ---------------- EQUIPMENT ACCESS TIME SETTINGS ---------------- */

/* Allows the user to edit the equipment ON time.
   Sets the time at which equipment access is enabled. */
void EDIT_ON_TIME(void);

/* Allows the user to edit the equipment OFF time.
   Sets the time at which equipment access is disabled. */
void EDIT_OFF_TIME(void);


/* ---------------- EDITING MENUS ---------------- */

/* Displays and manages the equipment access-control editing menu. */
void ACCESS_EDIT_MENU(void);

/* Displays and manages the RTC time editing menu. */
void TIME_EDIT_MENU(void);

/* Displays and manages the RTC date editing menu. */
void DATE_EDIT_MENU(void);

/* Displays the RTC editing options on the LCD. */
void rtc_edit_display(void);

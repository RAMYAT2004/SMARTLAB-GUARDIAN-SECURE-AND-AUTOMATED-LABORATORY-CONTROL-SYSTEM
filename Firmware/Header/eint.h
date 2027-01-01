/*
 * File Name   : eint.h
 * Description : Header file for External Interrupt (EINT) handling.
 *               Contains function declarations for RTC menu interrupt,
 *               emergency interrupt initialization and shutdown operation.
 */


/* Interrupt Service Routine for EINT1 (RTC Editing Menu). */
void RTC_Menu_ISR(void)__irq;


/* Interrupt Service Routine for EINT0 (Emergency Shutdown). */
void Emergency_ISR(void)__irq;


/* Initializes EINT0 for emergency shutdown. */
void Init_EINT0(void);


/* Initializes EINT1 for RTC editing menu access. */
void Init_EINT1(void);

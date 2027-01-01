#include<LPC214x.h>
#include"eint_defines.h"
#include"types.h"
#include"delay.h"
#include"lcd.h"
#include"lcd_defines.h"


 volatile u32 emergency_flag = 0;
 volatile u32 rtc_edit_flag = 0;

void RTC_Menu_ISR(void)__irq
{
		rtc_edit_flag =1;

	//isr activity end
	//clear status of eint0/re-enable eint0
	//in EIP
	EXTINT=(1<<0);
	//clear status of einto in vic
	VICVectAddr=0;
}
void Emergency_ISR(void)__irq
{
		emergency_flag = 1;

	//clear status of eint0/re-enable eint0
	//in EIP
	EXTINT=(1<<1);
	//clear status of einto in vic
	VICVectAddr=0;
}
void Init_EINT0(void)
{
    PINSEL0&=~(3<<(1*2));
		PINSEL0|=EINT0_PIN_FUNC;
	 VICIntEnable = (1<< EINT0_VIC_CHNO);
	   VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;
    VICVectAddr0 = (unsigned)RTC_Menu_ISR;
   
	  EXTMODE = (1<< 0);
	  EXTPOLAR&=~(1<<0);
}	

void Init_EINT1(void)
{
    PINSEL0&=~(3<<(3*2));
		PINSEL0|=EINT1_PIN_FUNC;
	  VICIntEnable = (1<< EINT1_VIC_CHNO);
	   VICVectCntl1 = (1<< 5) | EINT1_VIC_CHNO;
    VICVectAddr1 = (unsigned)Emergency_ISR;
  	EXTMODE = (1<< 1);
	   EXTPOLAR&=~(1<<1);
}	

/* Emergency shutdown */
void EnterShutdown(void)
{
		CmdLCD(CLEAR_LCD);
	IOCLR0 = (1U << LED1) | (1U << LED2);
	IOSET0 = (1U << BUZZER);
	//delay_s(3);
	CmdLCD(CLEAR_LCD);
	StrLCD("EMERGENCY");
	delay_s(2);
	IOCLR0 = (1U << BUZZER);
	
}


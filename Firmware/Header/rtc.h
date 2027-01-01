#include"types.h"
void RTC_Init(void);
void GetRTCTimeInfo(s32 *,s32 *,s32 *);
void DisplayRTCTime(u32,u32,u32);
void GetRTCDateInfo(s32 *,s32 *,s32 *);
void DisplayRTCDate(u32,u32,u32);

void SetRTCTimeInfo(u32,u32,u32);
void SetRTCDateInfo(u32,u32,u32);

void GetRTCDay(s32 *);
void DisplayRTCDay(u32);
void SetRTCDay(u32);
void Display(void);


void EDIT_SECONDS(void);
void EDIT_MINUTES(void);
void EDIT_HOUR(void);
void EDIT_DATE(void);
void EDIT_MONTH(void);
void EDIT_YEAR(void);
void EDIT_DAY(void);
void EDIT_ON_TIME(void);
void EDIT_OFF_TIME(void);
void ACCESS_EDIT_MENU(void);
void TIME_EDIT_MENU(void);
void DATE_EDIT_MENU(void);
void rtc_edit_display(void);

#include"types.h"
#include"lpc21xx.h"
#include"defines.h"
#include"lcd_defines.h"
#include"delay.h"

void WriteLCD(u8 dat)
{
#if(LCD_MODE==8)
   //write any byte to d0-d7
  WRITEBYTE(IOPIN0,LCD_DATA,dat);
   //select write operations
  IOCLR0=1<<LCD_RW;
   //provide high to low pulse on EN
  IOSET0=1<<LCD_EN;
  delay_us(1);
  IOCLR0=1<<LCD_EN;
   //delay b/w bytes
  delay_ms(2);
#endif

#if(LCD_MODE==4)
    //select write operations
  IOCLR0=1<<LCD_RW;
    //write upper nibble to d4-d7
  WRITENIBBLE(IOPIN0,LCD_DATA+4,(dat>>4));
    //provide high to low pulse on EN
  IOSET0=1<<LCD_EN;
    //delay_us(1)
  IOCLR0=1<<LCD_EN;
   //delay b/w bytes
   //write lower nibble of byte d4~d7
  WRITENIBBLE(IOPIN0,LCD_DATA+4,(dat&15));
   //provide high to low pulse on EN
  IOSET0=1<<LCD_EN;
  delay_us(1);
  IOCLR0=1<<LCD_EN;
   //delay b/w bytes
  delay_ms(2);
#endif
}

void CmdLCD(u8 cmd)
{
   //select cmd reg
  IOCLR0=1<<LCD_RS;
	//write cmds via reg
   WriteLCD(cmd);
}

void CharLCD(u8 asciiVal)
{
   //select data reg
  IOSET0=1<<LCD_RS;
   //write to ddram/display screen via reg
  WriteLCD(asciiVal);
}

void InitLCD(void)
{
  IODIR0|=((0xff<<LCD_DATA)|(1<<LCD_RS)|(1<<LCD_RW)|(1<<LCD_EN));
#if(LCD_MODE==8)
  delay_ms(15);
  CmdLCD(0x30);
  delay_ms(4);
  delay_us(100);
  CmdLCD(0x30);
  delay_ms(100);
  CmdLCD(MODE_8BIT_2LINE);
  CmdLCD(DSP_ON_CUR_OFF);
  CmdLCD(CLEAR_LCD);
  CmdLCD(SHIFT_CUR_RIGHT);
#endif

#if(LCD_MODE==4)
  delay_ms(15);
  CmdLCD(0x03);
  delay_ms(4);
  delay_us(100);
  CmdLCD(0x03);
  delay_ms(100);
  CmdLCD(0x03);
  CmdLCD(0x02);
  CmdLCD(MODE_4BIT_2LINE);
  CmdLCD(DSP_ON_CUR_OFF);
  CmdLCD(CLEAR_LCD);
  CmdLCD(SHIFT_CUR_RIGHT);
#endif
}

void StrLCD(s8 *s)
{
 while(*s)
 CharLCD(*s++);
}

void u32LCD(u32 n)
{
 u8 a[10];
 s32 i=0;
 if(n==0)
 {
   CharLCD('0');
 }
 else
 {
  while(n>0)
  {
   a[i]=(n%10)+48;
   n/=10;
   i++;
  }
  for(--i;i>=0;i--)
  {
   CharLCD(a[i]);
  }
 }
}


void s32LCD(s32 sn)
{
 if(sn<0)
 {
  CharLCD('-');
  sn=-sn;
 }
  u32LCD(sn);
}

void f32LCD(f32 fN,u8 nDP)
{
 u32 n,i;
 if(fN<0.0)
 {
  CharLCD('-');
  fN=-fN;
 }
 n=fN;
 u32LCD(n);
 CharLCD('.');
 for(i=0;i<nDP;i++)
 {
  fN=(fN-n)*10;
  n=fN;
  CharLCD(n+48);
 }
}

void BuildCGRAM(u8*p,u8 nBytes)
{
 u32 i;
    //goto to CGRAM start address
 CmdLCD(GOTO_CGRAM_START);
    //select data reg
 IOSET0=1<<LCD_RS;
    //select write operations
 IOCLR0=1<<LCD_RW; 	
	//Write the cgram via data reg
 for(i=0;i<nBytes;i++)
 {
  WriteLCD(p[i]);
 }
    //goto back to ddram/display
  CmdLCD(GOTO_LINE1_POS0);
}

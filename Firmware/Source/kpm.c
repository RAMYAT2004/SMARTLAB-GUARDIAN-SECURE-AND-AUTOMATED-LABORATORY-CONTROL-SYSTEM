#include<LPC21xx.h>
#include"types.h"
#include"defines.h"
#include"kpm_defines.h"
#include"lcd_defines.h"
#include"lcd.h"
/*
u8 kpmLUT[4][4]={ {0,1,2,3},{4,5,6,7},{8,9,10,11},{12,13,14,15}};
*/
u8 kpmLUT[4][4]={ {'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'C','0','=','#'}};

 void InitKPM(void)
 {
  //ground all row lines
  SETBIT(IODIR1,ROW0);
  SETBIT(IODIR1,ROW1);
  SETBIT(IODIR1,ROW2);
  SETBIT(IODIR1,ROW3);
  //sll col lines are input high
  //default any I/P &high
 }
 u8 ColScan(void)
 {
  u8 t;
  t=READBIT(IOPIN1,COL0)&
 	READBIT(IOPIN1,COL1)&
    READBIT(IOPIN1,COL2)&
	READBIT(IOPIN1,COL3);
	return t;
 }
 u8 RowCheck(void)
 {
  u8 r;
  //grounding 0th row only
  CLRBIT(IOPIN1,ROW0);
  SETBIT(IOPIN1,ROW1);
  SETBIT(IOPIN1,ROW2);
  SETBIT(IOPIN1,ROW3);
  //check if key pressed in 0th row
  if(ColScan()==0)
  {
   r=0;
   goto last;
  }
  //grounding 1st row only
  SETBIT(IOPIN1,ROW0);
  CLRBIT(IOPIN1,ROW1);
  SETBIT(IOPIN1,ROW2);
  SETBIT(IOPIN1,ROW3);
  //check if key is pressed in 1st row
  if(ColScan()==0)
  {
   r=1;
   goto last;
  }
  //grounding 2nd row only
  SETBIT(IOPIN1,ROW0);
  SETBIT(IOPIN1,ROW1);
  CLRBIT(IOPIN1,ROW2);
  SETBIT(IOPIN1,ROW3);
  //check if key is pressed in 2nd row
  if(ColScan()==0)
  {
   r=2;
   goto last;
  }
  //grounding 3rd row only
  SETBIT(IOPIN1,ROW0);
  SETBIT(IOPIN1,ROW1);
  SETBIT(IOPIN1,ROW2);
  CLRBIT(IOPIN1,ROW3);
  if(ColScan()==0)
  {
   r=3;
   }
   last:
  CLRBIT(IOPIN1,ROW0);
  CLRBIT(IOPIN1,ROW1);
  CLRBIT(IOPIN1,ROW2);
  CLRBIT(IOPIN1,ROW3);
  return r;
  }
  u8 ColCheck(void)
  {
   u8 c;
   if(READBIT(IOPIN1,COL0)==0)
   c=0;
   else if(READBIT(IOPIN1,COL1)==0)
   c=1;
   else if(READBIT(IOPIN1,COL2)==0)
   c=2;
   else if(READBIT(IOPIN1,COL3)==0)
   c=3;
   return c;
  }
 u8 KeyScan(void)
  {
   u8 r,c,keyV;
   while(ColScan());
   r=RowCheck();
   c=ColCheck();
   keyV=kpmLUT[r][c];
   return keyV;
  }

 u32 ReadNum(void)
 {
  u32 keyV,sum=0;
  while(1)
  {
   keyV=KeyScan();
   if((keyV>='0')&&(keyV<='9'))
   {
	sum=(sum*10)+(keyV-'0');
   //CmdLCD(GOTO_LINE2_POs0);
   //u32(sum);
   while(ColScan()==0);
   }
   else
   {
	if(keyV=='c')
	{
	 //CmdLCD(CLEAR_LCD);
	}
	while(ColScan()==0);
	break;
   }
  }
  return sum;
 }
 
void ReadNum2(u32 *num,u8 *lastKey)
{
         u32 count=0;
         *num=0;
        while(1)
        {
                *lastKey=KeyScan();
                if((*lastKey>='0') && (*lastKey<='9') && count<4)
                {
                        *num=(*num * 10)+(*lastKey-'0');
                        CmdLCD(GOTO_LINE2_POS0+count++);
                        CharLCD('*');
                        while(ColScan()==0);
                }
                else if(*lastKey=='C')
                {
                                *num=*num/10;
                                 count--;
                            CmdLCD(GOTO_LINE2_POS0+count);
                                  CharLCD(' ');
                                 //CmdLCD(GOTO_LINE2_POS0);
                    		      while(ColScan()==0);
                }
                else if(*lastKey=='=')
                {
                         while(ColScan()==0);
                        //if(count==4)
                                break;
                }
                else
                {
                        while(ColScan()==0);
                }
        }
}
 
 
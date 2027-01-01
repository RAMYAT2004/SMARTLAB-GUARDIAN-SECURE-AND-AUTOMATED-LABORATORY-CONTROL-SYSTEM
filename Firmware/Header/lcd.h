#include"types.h"
void WriteLCD(u8 dat);
void CmdLCD(u8 cmd);
void CharLCD(u8 asciiVal);
void InitLCD(void);
void StrLCD(s8 *);
void u32LCD(u32);
void s32LCD(s32);
void f32LCD(f32,u8);
void BuildCGRAM(u8*,u8);


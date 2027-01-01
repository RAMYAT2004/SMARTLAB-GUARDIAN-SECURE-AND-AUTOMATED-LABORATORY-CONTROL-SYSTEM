#include"types.h"
static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us);
void WaitIdle(void);
unsigned char RC5_Receive(unsigned int *address,   // Output: 5-bit address
                          unsigned int *command,   // Output: 6-bit command
                          unsigned int *toggle);

//void ProcessRemote(unsigned int command);
//s32 RC5_remote(u32*,u32*,u32*);
/*
  */

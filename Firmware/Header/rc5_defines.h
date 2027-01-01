#include<LPC21xx.h>
#define TSOP_PIN 20 
#define RC5_PIN  ((IO0PIN >> TSOP_PIN) & 1)

#define RC5_T   1778                    // Full RC5 bit time = 1778 us

#define RC5_H   889                     // Half bit time = 889 us (T/2)

#define RC5_Q   444                     // Quarter bit time = 444 us (T/4)

#define STEP_US 20                      // Polling step in us while waiting for an edge

#define BUZZER 6

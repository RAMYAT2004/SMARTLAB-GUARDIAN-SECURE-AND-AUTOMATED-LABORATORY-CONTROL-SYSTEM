/*
 * File Name: defines.h
 * Description: Header file containing commonly used macros
 *              for byte, nibble, and individual bit manipulation.
 */


/* Writes an 8-bit BYTE value into WORD starting from STARTBIT.
   First clears the existing 8 bits and then inserts the new BYTE value.

   Parameters:
   WORD     - Register or variable to be modified.
   STARTBIT - Starting bit position.
   BYTE     - 8-bit value to be inserted. */
#define WRITEBYTE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xFF<<STARTBIT))|(BYTE<<STARTBIT))


/* Reads the value of a single bit from WORD.

   Parameters:
   WORD - Register or variable to be read.
   BIT  - Bit position to be checked.

   Return value:
   Returns 0 if the bit is cleared or 1 if the bit is set. */
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)


/* Writes a 4-bit BYTE value into WORD starting from STARTBIT.
   First clears the existing 4 bits and then inserts the new nibble.

   Parameters:
   WORD     - Register or variable to be modified.
   STARTBIT - Starting bit position.
   BYTE     - 4-bit value to be inserted. */
#define WRITENIBBLE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xF<<STARTBIT))|(BYTE<<STARTBIT))


/* Reads a 4-bit nibble from WORD starting at the specified bit position.

   Parameters:
   WORD - Register or variable to be read.
   BIT  - Starting bit position of the nibble.

   Return value:
   Returns the extracted 4-bit value (0 to 15). */
#define READNIBBLE(WORD,BIT) ((WORD>>BIT)&15)


/* Sets the specified bit in WORD to 1.

   Parameters:
   WORD - Register or variable to be modified.
   BIT  - Bit position to be set. */
#define SETBIT(WORD,BIT) WORD|=(1<<BIT)


/* Clears the specified bit in WORD by setting it to 0.

   Parameters:
   WORD - Register or variable to be modified.
   BIT  - Bit position to be cleared. */
#define CLRBIT(WORD,BIT) WORD&=~(1<<BIT)

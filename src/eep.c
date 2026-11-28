/*********************************************************************************************
*     Project :      Geraete-Interface Neue Vernetzung                                       *
*     Hardware:      8713/000101/M001                                                        *
*     Target:        ATmega64, 7.37 MHz                                                      *
*     Compiler:      AVR-GCC / GNU C                                                       * 
*     File:          eep.c  eeprom-base-routines                                             * 
*     Last update:                                                                           *
*--------------------------------------------------------------------------------------------* 
*     09.12.03/TB/   Create                        			                     *                   
*--------------------------------------------------------------------------------------------*
*********************************************************************************************/

 
#include "spiuart.h"                                       // Target-Definition-File 




/****************************** Prototypes ***********************************************/

void WriteChar(WORD adr, BYTE dat);    
// Write 1 Char in EEPROM

void WriteWord(WORD adr, WORD dat);    
// Write 1 Word in EEPROM

void WriteLong(WORD adr, LONG dat);    
// Write 1 Long in EEPROM

BYTE ReadChar(WORD adr);
// read 1 Char from EEPROM

WORD ReadWord(WORD adr);
// read 1 Word from EEPROM

LONG ReadLong(WORD adr);
// read 1 Long from EEPROM

BOOL ECompareString(WORD adr, BYTE elen, PTR ptr, BYTE len);
//Vergleicht EEP-String mit Ram-String und liefert True bei uebereinstimmung














/****************************** ReadWord **********************************************/ 
/*    Default:  lies Word from EEPROM, Ausfuehrung in Main                            */
/*                                                                                    */  
/*    Input :   adr     Startadresse Word, = Hi-Byte                                  */
/*                                                                                    */  
/*                                                                                    */    
/*    Output:   Word aus EEPROM                                                       */
/**************************************************************************************/
/**
 * @brief Read a 16-bit value from EEPROM.
 * @param adr EEPROM address of the most significant byte.
 * @return Combined 16-bit EEPROM value.
 */
WORD ReadWord(WORD adr)
{
  WORD x;
  x = ReadChar(adr); 
  x = x << 8;
  x = x | ReadChar(adr+1);
  return x;
}







/****************************** WriteWord *********************************************/ 
/*    Default:  schreibt Word in EEPROM, Ausfuehrung in Main                          */
/*                                                                                    */  
/*    Input :   adr     Startadresse Word, = Hi-Byte                                  */
/*              dat     DatenWord 16Bit                                               */  
/*                                                                                    */    
/**************************************************************************************/
/**
 * @brief Write a 16-bit value to EEPROM.
 * @param adr EEPROM address of the most significant byte.
 * @param dat 16-bit value to store.
 */
void WriteWord(WORD adr, WORD dat)
{
  WriteChar(adr+1, dat);
  dat = dat>>8;
  WriteChar(adr, dat);
}







/****************************** ReadWord **********************************************/ 
/*    Default:  lies Longint from EEPROM, Ausfuehrung in Main                         */
/*                                                                                    */  
/*    Input :   adr     Startadresse Word, = Hi-Byte                                  */
/*                                                                                    */  
/*                                                                                    */    
/*    Output:   Long aus EEPROM                                                       */
/**************************************************************************************/
/**
 * @brief Read a 32-bit value from EEPROM.
 * @param adr EEPROM address of the most significant byte.
 * @return Combined 32-bit EEPROM value.
 */
LONG ReadLong(WORD adr)
{
  LONG x;
  x = ReadChar(adr); 
  x = x << 8;
  x = x | ReadChar(adr+1);
  x = x << 8;
  x = x | ReadChar(adr+2);
  x = x << 8;
  x = x | ReadChar(adr+3);
  return x;
}



/****************************** WriteLong *********************************************/ 
/*    Default:  schreibt Longint in EEPROM, Ausfuehrung in Main                       */
/*                                                                                    */  
/*    Input :   adr     Startadresse Word, = Hi-Byte                                  */
/*              dat     DatenWord 32Bit                                               */  
/*                                                                                    */    
/**************************************************************************************/
/**
 * @brief Write a 32-bit value to EEPROM.
 * @param adr EEPROM address of the most significant byte.
 * @param dat 32-bit value to store.
 */
void WriteLong(WORD adr, LONG dat)
{
  WriteChar(adr+3, dat);
  dat = dat>>8;
  WriteChar(adr+2, dat);
  dat = dat>>8;
  WriteChar(adr+1, dat);
  dat = dat>>8;
  WriteChar(adr, dat);
}





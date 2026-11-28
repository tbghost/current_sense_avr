/*********************************************************************************************
*     Project :      SPI-UART                                                                *
*     Hardware:      all Mega8                                                               *
*     Target:        ATmega8, 7.37 MHz                                                       *
*     Compiler:      AVR-GCC / GNU C                                                       * 
*     File:          main.cpp              	 	 	 	 	     *
*     Last update:                                                                           *
*--------------------------------------------------------------------------------------------* 
*     04.06.04/TB/   Create                        			                     *                   
*--------------------------------------------------------------------------------------------*
*********************************************************************************************/
/**
 * @file spiuart.h
 * @brief Shared types, constants, and legacy firmware definitions.
 * @mainpage SPI-UART ATmega48 Firmware
 *
 * Firmware documentation for the SPI-to-UART bridge implemented for the
 * ATmega48. The firmware supports UART buffering, SPI slave handling, EEPROM
 * access, debugging, and watchdog-safe operation.
 */

#ifndef SPIUART_H
#define SPIUART_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __ATTRIBUTED_UNUSED__
#define __ATTRIBUTED_UNUSED__ __attribute__((unused))
#endif

#ifndef __version_1
#define __version_1 __attribute__((used))
#endif


/*** Preprocessor ***/
#define _ATMEGA48
#define _SIMULATE       1
#define _SPIDBG         1





#ifndef _ASM
//   #include "iom48.h"
//   #include "inavr.h"
//   #include "stdlib.h"

   /*** BIT-ZUGRIFF auf Register ***/
   #define SET(x,y) (x |= (1<<y))
   #define CLR(x,y) (x &= ~(1<<y))
   #define CHK(x,y) (x & (1<<y))

   /*** Variables ***/
   #define BYTE  unsigned char  
   #define WORD  unsigned short
   #define LONG  unsigned long
   #define PTR   unsigned char *
   #define BOOL  unsigned char 

   /*** Static Variables ***/
   #define SBYTE  BYTE
   #define SWORD  WORD
   #define SLONG  LONG
   #define SPTR   PTR
   #define SBOOL  BOOL

   /*** Flash Constants ***/
   #define FBYTE  const unsigned char
   #define FWORD  const unsigned short
   #define FLONG  const unsigned long
   #define FPTR   const unsigned char *
   #define FWPTR  const unsigned short *
   #define FBOOL  const unsigned char
   #define GPTR   unsigned char *
   #define SWAP8(x)	(((x & 0x0f) << 4) | (x >> 4))


   /*** Global Variables in Registers ***/ 
   extern volatile unsigned char flag;
   /* Legacy register variables were removed for GNU AVR compatibility. */





   /*** MEGA 48 USER PORT-DEFINITIONS ***/

   // Bit-Settings PortB //		
   #define      LOW  	0x00	                //(Pin 12 TQFP) Input free
   #define	EINS    0x01	                //(Pin 13 TQFP) Input = nChip select
   #define	DIR     0x02                    //(Pin 14 TQFP) Input free  
   #define      MOSI    0x03                    //(Pin 15 TQFP) Output SPI  			
   #define	MISO	0x04	                //(Pin 16 TQFP) Input SPI 
   #define	SCK	0x05                    //(Pin 17 TQFP) Input SPI
   #define	XTAL1   0x06                    //(Pin 7 TQFP)  extern XTAL1
   #define	XTAL2   0x07	                //(Pin 8 TQFP)  extern XTAL2

   // Bit-Settings PortD //		
   #define	RXD	    0x00                    //(Pin 30 TQFP) Input, debug-Uart
   #define	TXD	    0x01	                //(Pin 31 TQFP) Output, debug-Uart
   #define	SDO	    0x02	                //(Pin 32 TQFP) Input, 1 = Command, 0 = Uart 
   #define	EnMe    0x03	                //(Pin 1  TQFP) Output to M64 1 =  Data received			
   #define	MUXEMP  0x04	                //(Pin 2  TQFP) Input internal Pull Up
   #define	TICK    0x05	                //(Pin 9  TQFP) Output,Data to Mainboard
//   #define	PRXD	0x06                    //(Pin 10 TQFP) Input, internal Pull Up
//   #define	PTXD	0x07                    //(Pin 11 TQFP) Input, read Test-Button

   // Bit-Settings PortC //		
   //#define	TOUCH	0x00                    //(Pin 23 TQFP) Output, 0V = LED an, Vcc = Led aus
   #define	TOUCH	0x01	                //(Pin 24 TQFP) Input, analog
   #define	SDI     0x02	                //(Pin 25 TQFP) Output 0 = LED on
   #define	AVRsel	0x03	                //(Pin 26 TQFP) Input, analog			
   #define	SHCLK	0x04	                //(Pin 27 TQFP) Ouput, 0 = led on	
   #define	RTS_PIN 0x05	                //(Pin 28 TQFP) Input, analog	
   #define	nRES	0x06                    //(Pin 29 TQFP) Input, analog 	

   #define      AIN6    0x06                    //(Pin 19 TQFP) Input, analog
   #define      AIN7    0x07                    //(Pin 20 TQFP) Input, analog
 
    

   /********************* System ********************************************************/
   #define TRUE    1                       /* Wahr */
   #define FALSE   0                       /* Unwahr */
   #define MAX_EEPADRESS 512               // Mega 48 includes EEPROM, 0..511
   #define CLK     7372800                 //SystemClock 
   //#define CLK     8000000                 //SystemClock 


   /*--------------------- Error Messages -------------------*/
   
   /* 0x01 ... 0x3F uncritical error, document only */ 
   #define  UART_RESET              0x01 
   #define  DATA_FAIL1              0x02
   #define  CHECKSUM_FAIL1          0x03
   #define  ENQ_FAIL1               0x04
   #define  DATA_FAIL2              0x05
   #define  CHECKSUM_FAIL2          0x06
   #define  ENQ_FAIL2               0x07
   #define  GSG_UPDATE_FAIL1        0x08
   #define  GSG_UPDATE_FAIL2        0x09
   #define  RECEIVER_FAIL1          0x0A
   #define  RECEIVER_FAIL2          0x0B
        
   
   /* 0x40 ... 0x7F normal error, wdog-reset */
   #define  CREATE_MSG_FAILED       0x41  
   #define  RX1OVR                  0x42         // rx1 buffer ovr      
   #define  RX0OVR                  0x43         // rx0 buffer ovr 
   #define  BOOTCRC_FAIL            0x44         // Bootloader crc failure
   #define  BOOT_TRANSMISSION       0x45
   #define  BOOT_ADRESS             0x46
   #define  RX2OVR                  0x47
      
   /* 0x80 ... 0xFF timecritical error, shortest wdog-reset */
   #define  BOOTRESET               0x81         // 




   /*------------------- EEPROM Adressen --------------------*/
   #define EEPID                    0x01                         
   #define EEPCFG                   0x20    
   #define EEPDBG                   0x30   
   






   /*** FLAGS in s_flag-Register ***/ 
   #define NEWID             0             // 1= new program , update EEPROM
   #define SAVERR            1             // 1= bei Error save Status in EEPROM-Debugbuffer 
   #define TOUT	             2             // 1= Timeout-counter for delays// 


   /*** FLAGS in u_flag-Register ***/ 
   #define  INTERL      6     
   #define  ONLINE      7
       
  
   /*** Uart defines on System clk 7.3728Mhz ***/
   #define  _9600BD          47 
   #define  _14400BD         31 
   #define  _19200BD         23 
   #define  _28800BD         15 
   #define  _38400BD         11 
   #define  _57600BD         7 
   #define  _76800BD         5 
   #define  _115200BD        3 
   
   #define  _MDB_MASTER      1
   #define  _MDB_SLAVE       2
   #define  _NORMAL          0 
   
   #define ESC     0x1B                    // Escape-Sequence
   #define LF      0x0A                    // Line-Feed
   #define EOT     0x04                    // End of Transmit
   #define SYN     0x16                    // Sync  
   #define CR      0x0D                    // Carriage Return
   #define XON     0x11                    // XON
   #define XOFF    0x13                    // XOFF
   #define ENQ     0x05                    // Enquiry, Abfrage
   #define STX     0x02                    // Start of Text
   #define ETX     0x03                    // End of text  




   /* 24.05.04/TB routing message-adress */
   #define  GIF      0x00
   
   #define  GSG1     0x01
   #define  GSG1VDAI 0x02
   #define  GSG1GIF  0x03
   
   #define  TCPIP    0x10
   #define  GSG2     0x11
   #define  GSG2VDAI 0x12
   #define  GSG2GIF  0x13
     
     

   /* status message */
   #define  CREATE      1 
   #define  AVAIABLE    2
   #define  PROCESS     3
   #define  SUCCESS     4
   #define  TERMINATE   5
   #define  KILL        6
   


   /*** status gif ***/
   
   /*** FLAGS in g_bit[0]-Register Tastenflags ***/ 
   #define BUTTON_L1        0           // 1= interne Taste war laenger als 1 sec gedrueckt    
   #define BUTTON_S1        1           // 1= interne Taste war laenger als 20ms gedrueckt                 
   





   /*** FLAGS in g_bit[1]-Register LedFlags ***/ 
   #define  TLIGHT         0             // 1= my Toplight on 0 = my Toplight off 

   
   
   /* gif status flags g_flag0 */
   #define  GSG            0
   #define  ADP            1
   #define  TC             2
   #define  LOESCH         3
   #define  CKS            4
   #define  RD             5             // Rueckmeldung wenn String gesendet 
   #define  PON            6
   #define  UPD            7             // update geraet 
  

  
   
   
   
   
   
   
   
   /*** link-Files ***/
   
   /*** gif.s90 ***/
   __version_1 extern void _delay(BYTE i);
   __version_1 extern WORD CrcChk(WORD sadr, WORD cks, WORD ladr, BYTE stat);
   __version_1 extern BYTE write_page(PTR ptr, WORD adress);
   __version_1 extern void fill_temp_buffer(WORD data, WORD adress);
   __version_1 extern WORD read_program_memory (WORD adress);

   
   /*** main.c ***/
   extern void Wait(unsigned char time);
   extern void SetLed(WORD i);
   extern __version_1 BYTE _swap(BYTE x );
   extern BYTE HTC (BYTE x);
   extern BYTE CTH (BYTE x);


   /*** eep.c ***/
   extern void WriteChar(WORD adr, BYTE dat);    
   extern void WriteWord(WORD adr, WORD dat);    
   extern void WriteLong(WORD adr, LONG dat);
   extern BYTE ReadChar(WORD adr);
   extern WORD ReadWord(WORD adr);
   extern LONG ReadLong(WORD adr);
   extern BOOL ECompareString(WORD adr, BYTE elen, PTR ptr, BYTE len);



#endif /* _ASM */

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* SPIUART_H */


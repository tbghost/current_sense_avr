/*********************************************************************************************
*     Project :      SPI-UART MDB-Slave                                                      *
*     Hardware:      Mega48                                                                  *
*     Target:        ATmega48, 7.37 MHz                                                      *
*     Compiler:      AVR-GCC / GNU C                                                       * 
*     File:          main.cpp              	 	 	 	 	     *
*     Last update:                                                                           *
*--------------------------------------------------------------------------------------------* 
*     04.06.04/TB/   Create                        			                     *                   
*--------------------------------------------------------------------------------------------*
*     06.07.04/TB/   version spu10 = $6B70                        			     *
*--------------------------------------------------------------------------------------------*
*     14.09.04/TB/   create spu12                                 			     *
*                    udr-Pin wird nicht mehr als indikator fuer angeschlossenes GSG benutzt  *                    
*                    $9493                                                                   *   
*--------------------------------------------------------------------------------------------*
*     13.03.07/TB/   uebernahme fuer spimdb10                         			     *
*                                                                                            *                    
*                    spimdb10.hex                                                            *   
*--------------------------------------------------------------------------------------------*
*     10.04.07/TB/   spi-int Uro nach ro++ Uri nach ri++, sizeof mit SIZOF_ ersetzt 	     *
*                    dadurch word - char problem beseitigt                                   *                    
*                    spimdb11.hex                                                            *   
*--------------------------------------------------------------------------------------------*
*     12.04.07/TB/   Uart_ini in normal mode ucsr0 = 0x06, 8bit                 	     *
*                                                                                            *                    
*                    spimdb12.hex  $32AF                                                     *   
*--------------------------------------------------------------------------------------------*
*     29.10.07/TB/   bei uart ini laden defaults aus eep                         	     *
*                    schnellstart                                                            *                    
*                    spimdb13.hex  $                                                         *   
*--------------------------------------------------------------------------------------------*
*     14.01.13/TB/   use as spi to usart-converter for trace jackpot - AVR-usart    	     *
*                    CLK 7.372MHz, usart 8,n,1 115200    
*                    spi-slave -> DIR = 0V, LED an                                           *                    
*                    m48_spiusart10.hex  $B83E                                               *   
*********************************************************************************************/
                                                                              
      
#ifndef ENABLE_BIT_DEFINITIONS 
   #define ENABLE_BIT_DEFINITIONS
#endif

#ifndef __AVR_ATmega48__
   #define __AVR_ATmega48__
#endif 


#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/wdt.h>
#include "spiuart.h"                                       // Target-Definition-File 



/*************************  header ********************************************************/
/* first free cells after interrupt vectortable = & 0x0046 (Word) = &0x008C (Byte)        */
/* contains the Header with ID for Selfprogramming - Options                              */
/* count of programpages      -------------------|.......| (128 pages Mega8)              */
/* pagesize (in bytes)        -----------------------------|.......| (64 bytes Mega 8     */
/* ---------------------------------------------------------------------------------------*/
const struct {
    unsigned char reserved[0x58];
    unsigned char header[4];
} _boot_metadata __attribute__((section(".progmem.gcc.boot_metadata"), used)) = {
    .reserved = {0xFF},
    .header = {0x00,0x1A,0x00,0x40}
};

 

/*** private Const ***/
const unsigned char _id[21] __attribute__((section(".progmem.data"), used)) = {'M','4','8',' ','S','P','I','-','U','A','R','T',' ','X','1','.','3',' ','a','d','p'};


// spi-statusflags (s_flag)
#define  RNINE 0              // 1 = if set RCV then this byte bit 0 and next byte uart data 
#define  RCV   1              // 1 = next byte uartdata 
#define  SND   2              // 1 = data send on uart directly, 0 = data load into uart transmitbuffer only 
#define  RTOUT 3              // 1 = last received data timeout, data valid 
#define  TXRDY 4              // 1 = uart transmitter bereit 0 = transmitter busy
#define  EEPBUSY  5           // 1 = eeprom zugriff nicht moeglich 0 = eep frei

#define  FIRST 7              // 1 = second byte from master 0 = first byte from master   
  

// spi-commands from master (spiin[0])
// note : if not (TRM and CFG and EEP) -> next byte dummy data
#define  TNINE 0              // ninth bit if 9bit uart transfer
#define  TRM   1              // 1 = this byte bit 0 and next byte uartdata
//#define  SND   2              // 1 = data send on uart directly, 0 = data load into uart transmitbuffer only
#define  _CFG  3              // 1 = next byte config 
#define  _EEP  4              // 1 = next byte eep    
#define  ADR   5              // 1 = next byte adress
#define  WR    6              // 1 = write, 0 = read
#define  REST  7              // 1 = reset uart


#define SIZOF_RBUF  64
#define SIZOF_TBUF  64
/******************* SPI - transfers ******************************************************
*     command     Master   ------   MSB first ------>    Slave                            *                   
*     reset       0x60  -  00         --->               hw-uart-reset                    *
*                                                                                         *   
*     readid      0x34  -  adr Config --->               set adr-offset to Configbaseadr  *
*/                         
                                 




//### u_flag ###
#define     _UEN     0

#define     SIZOF_BUF   128

typedef struct 
{
    unsigned char *i;
    unsigned char *o;
    unsigned char buf[SIZOF_BUF];
}   USART, *PUSART;


typedef struct 
{
    unsigned char *p;
    unsigned short len;
    unsigned long tout;
}   _DBG, *PDBG;


#define     DBGMAXLEN   70

      

      
// variables 
volatile unsigned char flag;
static USART _usart;
static unsigned long systime;
static _DBG _dbg;



//***************************** ReadChar **************************************************//
//*      Anmelden EEPROM-Zugriff aus main-Program, warten bis EEPROM frei                 *//
//*      lies 1 Byte von EEPROM                                                           *//  
//*      Ruecksetzen EEPROM-Zugriff aus main Program                                      *// 
//*                                                                                       *//
//*      Input:    adr           EEPROM-Adresse 16Bit                                     *//
//*                                                                                       *//  
//*      Register: e_flag, EEM   1 = EEPROM Zugriff aus Main-Program anmelden             *// 	
//*                e_flag, EEI   1 = EEPROM Zugriff im Interrupt aktiv                    *// 
//*                EECR, EEWE    1 = EEPROM wird beschrieben                              *//
//*                                                                                       *//
//*      Output:   1 Byte aus EEPROM                                                      *//   
//*****************************************************************************************//
/**
 * @brief Read one byte from EEPROM.
 * @param adr EEPROM byte address.
 * @return Byte read from EEPROM.
 * @note Polls until an EEPROM write cycle is complete.
 */
BYTE ReadChar(WORD adr)
{
   while (CHK(EECR, EEPE));	                       /* warte bis EEPROM - Zugriff frei */
   EEAR = adr;                                          /* setze EEPROM-Adresse */
   SET(EECR, EERE);	                               /* set EEPROM Read strobe (4 Clocks, CPU halts 2 clocks) */
   return EEDR;                                         /* Rueckgabe EEPByte */
}





//***************************** WriteChar *************************************************//
//*      Anmelden EEPROM-Zugriff aus main-Program, warten bis EEPROM frei                 *//
//*      schreib 1 Byte in EEPROM                                                         *//  
//*      Ruecksetzen EEPROM-Zugriff aus main Program                                      *// 
//*                                                                                       *//
//*      Input:    adr           EEPROM-Adresse 16Bit                                     *//
//*                dat           DatenByte 8 Bit                                          *// 
//*                                                                                       *//  
//*      Register: e_flag, EEM   1 = EEPROM Zugriff aus Main-Program anmelden             *// 	
//*                EECR, EEWE    1 = EEPROM wird beschrieben                              *//
//*                                                                                       *//
//*      Output:   1 Byte aus EEPROM                                                      *//   
//*****************************************************************************************//
/**
 * @brief Write one byte to EEPROM.
 * @param adr EEPROM byte address.
 * @param dat Byte to store.
 * @note Marks EEPROM as busy and starts the write cycle.
 */
void WriteChar(WORD adr, BYTE dat)
{
   while (CHK(EECR, EEPE));	                       /* warte bis EEPROM - Zugriff frei */
   SET(flag, EEPBUSY);
   EEAR = adr;                                      /* setze EEPROM-Adresse */
   EEDR = dat;                                          /* lade Daten in EEPROM-Port */
    cli();
   SET(EECR, EEMPE);                                    /* set Master Write-Bit */
   SET(EECR, EEPE);                                     /* set EEPROM Write strobe */
    sei();
}







//***************************** WriteChar *************************************************//
//*      Anmelden EEPROM-Zugriff aus main-Program, warten bis EEPROM frei                 *//
//*      schreib 1 Byte in EEPROM                                                         *//  
//*      Ruecksetzen EEPROM-Zugriff aus main Program                                      *// 
//*                                                                                       *//
//*      Input:    adr           EEPROM-Adresse 16Bit                                     *//
//*                dat           DatenByte 8 Bit                                          *// 
//*                                                                                       *//  
//*      Register: e_flag, EEM   1 = EEPROM Zugriff aus Main-Program anmelden             *// 	
//*                EECR, EEWE    1 = EEPROM wird beschrieben                              *//
//*                                                                                       *//
//*      Output:   1 Byte aus EEPROM                                                      *//   
//*****************************************************************************************//
void WriteCharInt(WORD adr, BYTE dat)
{
   if (!CHK(EECR, EEPE))	                       /* warte bis EEPROM - Zugriff frei */
   {
        SET(flag, EEPBUSY);
        EEAR = adr;                                      /* setze EEPROM-Adresse */
        EEDR = dat;                                          /* lade Daten in EEPROM-Port */
        cli();
        SET(EECR, EEMPE);                                    /* set Master Write-Bit */
        SET(EECR, EEPE);	                               /* set EEPROM Write strobe (4 Clocks, CPU halts 2 clocks) */ //SET(e_flag, EEM);                                        // Melde EEP-Zugriff an
        sei();
    }
}








/*********************** U0_Init ****************************************************
*     Set up the uart0, default : 8Databits, 1Stopbit                               *
*-----------------------------------------------------------------------------------*
*     Input:      baud     = Baudrate                                               *
*                 par      = parity                                                 *
*     Output:                                                                       *
************************************************************************************/
void Uart_Ini(void)
{
    
    PUSART pu = (PUSART)&_usart;  
    UCSR0A  = 0;
    UCSR0B = (0<<RXCIE0)+(0<<TXCIE0)+(0<<UDRIE0)+(1<<RXEN0)+(1<<TXEN0)+(0<<UCSZ02)+(0<<RXB80)+(0<<TXB80); 
    UBRR0 = 3;
    pu->i = &pu->buf[0];
    pu->o = &pu->buf[0];
   
}




void UIN (unsigned char dat)
{
    PUSART pu = (PUSART)&_usart;  
    if (pu->i >= &pu->buf[SIZOF_BUF])
        pu->i = &pu->buf[0];
    *pu->i++ = dat;
}




void Uart_Wr(unsigned char *p, unsigned char len)
{
    while (len-- > 0)
        UIN(*p++);
}





void Uart_Hdl (void)
{
    PUSART pu = (PUSART)&_usart;  
  
    if (CHK(UCSR0A, UDRE0))
    {
        if (pu->i != pu->o)    
        {    
            if (pu->o >= &pu->buf[SIZOF_BUF])
                pu->o = &pu->buf[0];
            UDR0 = *pu->o++;
        
        }
        
    }
}


    

void  Wait( unsigned char time )
{
    unsigned short l;

    while (time-- > 0)
    {
        wdt_reset();
        l = 1140;
        while (l-- > 0);
    }
}

/*********************** HexToChar **************************************************
*     Hex to char                                                                   *
*-----------------------------------------------------------------------------------*
*     Input:     x 8bit hex only use lower nibble                                   *
*                                                                                   *
*     Output:                                                                       *
************************************************************************************/
unsigned char HTC (unsigned char x)
{
  x &= 0x0F;
  if (x > 0x09) 
    return x + 0x37;
  else
    return x + 0x30;
}



unsigned long GetSysTime(void)
{
    return systime;
}

/*********************** LongToABCD *************************************************
*     convert unsigned long into ASCII-BCD in char array                            *
*-----------------------------------------------------------------------------------*
*     Input:     num    32bit long                                                  *
*                ptr    startadress of char array at pos of smallest digit          *
*     Output:    *ptr                                                               *
************************************************************************************/
void LongToABCD(unsigned int num, unsigned char range, unsigned char * ptr)
{
      int i, high, low;
      
      if (range > 4)
         i = 4;
      else
         i = range;
      
      while (i > 0)
      {
            low  = (int)(num % 10);         // rest 
            *(ptr--) = (char) low + 0x30;   // lower nibble
            num /= 10;                      // ganz 
            if (num < 1)
                break;  
            high = (int)(num % 10);         // rest 
            *(ptr--) = (char) high + 0x30;  // higher nibble
            num /= 10;                      // ganz 
            if (num < 1)
                break;  
            i--;
      }
}



void Dbg_Msg(const unsigned char *str1, unsigned char len)
{
    PDBG dbg = (PDBG) &_dbg;    
    //                          |0             12  15                                                     70 + 1   
    unsigned char izeile[] =   {"\n -I-  "};//                                                       "}; // + \0                            
    const unsigned char *p;
    unsigned char i;

    //LongToABCD(time, 8, &izeile[9]);
    dbg->len = 6;
    p = &izeile[0];
    i = 0;
    while (i++ < dbg->len)
        UIN (*p++);
    p = str1;
    i = 0;
    while ((i < len) && (dbg->len < DBGMAXLEN))
    {
        UIN(*p++);
        i++;
        dbg->len++;
    }
    UIN('\n');
    dbg->len = DBGMAXLEN;
}   







//----------------------------- DBGU_Print_Uart ----------------------------------
//    print actual transmitted or received char in debugbuffer include timestamp
//    call in uart interupt only !!
//    all other debug->options must be disabled !!   
//--------------------------------------------------------------------------------
//    Input:                               
//                                                                                
//    Output:                                                                    
//--------------------------------------------------------------------------------
void Dbg_Serial(unsigned char data)
{
    UIN(data);  
}  
 

void Spi_Slave_Init(void)
{
    unsigned char i;
    // reinit spi 
    SPCR = (1<<SPE)+(0<<MSTR)+(0<<CPOL)+(0<<CPHA)+(0<<SPR1)+(0<<SPR0);  
    i = SPSR;
    //SPSR = (1<<SPI2X);
    i = SPDR; 
    i = i; 
}

void Spi_Slave_Hdl(void)
{
    if (SPSR &(1<<SPIF))
    {
        //SET(PORTD, TICK);
        //UDR0 = SPDR;//*pu->o++;
        Dbg_Serial(SPDR);
        //CLR(PORTD, TICK);
    }    
}

void Init(void)
{
    // Init PortB		
    DDRB  = (0<<SCK) | (0<<MISO) | (0<<MOSI) | (0<<DIR) | (1<<EINS) | (1<<LOW);
    PORTB = (1<<SCK) | (1<<MISO) | (1<<MOSI) | (1<<DIR) | (1<<EINS) | (0<<LOW); 

    // Init PortC		
    DDRC =  (1<<RTS_PIN) | (1<<SHCLK) | (1<<AVRsel) | (0<<SDI) | (1<<TOUCH);	
    PORTC = (0<<RTS_PIN) | (1<<SHCLK) | (0<<AVRsel) | (0<<SDI) | (1<<TOUCH);					

    // Init PortD		
    DDRD =  (1<<TICK) | (1<<MUXEMP) | (0<<EnMe) | (1<<SDO) | (1<<TXD) | (0<<RXD) ;	
    PORTD = (0<<TICK) | (0<<MUXEMP) | (0<<EnMe) | (1<<SDO) | (1<<TXD) | (1<<RXD);


    SET(ACSR,ACD);           //power to the analog comparator is switched off
    CLR(ADCSRA,ADEN);      //power to the analogdigital converter is switched off
    //PRR = (1<<PRTW1)|(1<<PRTIM1)|(1<<PRTIM2)|(1<<PRSPI)|(1<<PRADC);

    // Init Timer1 as Syncron Timer all 1 ms // 
    //OCR1A = 920;
    //TCCR1B = (1<<WGM12) | (1<<CS11);  // Prescaler 8 CTC OCR-Compare 	 
    //TCCR1C = (1<<FOC1A);
    //TIMSK1 = (1<<OCIE1A); 

    /*;**** Software Initialization ****  */ 
    flag  = 0;
    systime = 0;

    //CLR(PORTB, DIR);
    //Wait(200);
    //SET(PORTB, DIR);
    //Wait(100);
    //CLR(PORTB, DIR); 
    //Wait(200);
    //SET(PORTB, DIR);
    //Wait(100);
    //CLR(PORTB, DIR);
    //Wait(200);
    //SET(PORTB, DIR);
    //Wait(200);

    // ReInit PortB		
    //DDRB  = (0<<SCK) | (0<<MISO) | (0<<MOSI) | (0<<DIR) | (0<<EINS) | (0<<LOW);
    //PORTB = (1<<SCK) | (1<<MISO) | (1<<MOSI) | (1<<DIR) | (0<<EINS) | (1<<LOW); 
    //DDRB  = (0<<SCK) | (0<<MISO) | (0<<MOSI) | (0<<DIR) | (1<<EINS) | (0<<LOW);
    CLR(PORTB, EINS);
    Spi_Slave_Init();
    
    Uart_Ini(); 
    
    Dbg_Msg(reinterpret_cast<const unsigned char *>("M48_SPI_DBG_10"),14);

    
    //PRR=(1<<PRTW1)|(1<<PRTIM2)|(1<<PRTIM1)|(1<<PRSPI)|(1<<PRADC);  // reduce Power   	
    // sei(); /* enable interrupts when UART or timer interrupt handlers are added */

}     /* end initia */





/************************** TIMER2-Compare Interrupt ************************************/
/*  Wird alle 208us ausgeloest                                                          */
/****************************************************************************************/         
// GNU AVR equivalent: ISR(TIMER1_COMPA_vect)
//{ 
    //SET(PORTD, TICK);
//    systime++;
    //CLR(PORTD, TICK);
//}









/*** main-loop ***/
int main(void)
{
    //unsigned char i,k;
   
    /*** 5.7us to here / 3.6864MHz Clk ***/
    Init();

   
    /*** Watchdog Enable 2048ms ***/ 
    WDTCSR = (1<<WDCE) + (1<<WDE); 
    WDTCSR = 0x0F; 
  
    // Main-Loop 
    while (42)           
    { 
        // ms timer ovr
        //if (CHK(TIFR1, OCF1A))
        //{
        //    TCNT1 = 0;
         
            //if ((rtout > 0) && (rtout < pCfg->rtout)) 
            //    rtout++;
            
        //    SET(TIFR1, OCF1A);
        //}
        wdt_reset();

        Spi_Slave_Hdl();

        Uart_Hdl();
    }  
}







#ifndef AVR_STUB_IO_H
#define AVR_STUB_IO_H

#include <stdint.h>

/* Host replacements for the ATmega48 registers used by src/main.cpp. */
extern volatile uint8_t DDRB, PORTB, DDRC, PORTC, DDRD, PORTD;
extern volatile uint8_t ACSR, ADCSRA, WDTCSR;
extern volatile uint8_t SPCR, SPSR, SPDR;
extern volatile uint8_t UCSR0A, UCSR0B, UDR0;
extern volatile uint8_t EECR, EEDR;
extern volatile uint16_t UBRR0, EEAR;

#define RXCIE0 7
#define TXCIE0 6
#define UDRIE0 5
#define RXEN0  4
#define TXEN0  3
#define UCSZ02 2
#define RXB80  1
#define TXB80  0
#define UDRE0  5

#define EEMPE 2
#define EEPE  1
#define EERE  0

#define SPIF 7
#define SPE  6
#define MSTR 4
#define CPOL 3
#define CPHA 2
#define SPR1 1
#define SPR0 0

#define ACD  7
#define ADEN 7
#define WDCE 4
#define WDE  3

#endif

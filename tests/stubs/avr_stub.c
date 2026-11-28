#include <avr/io.h>
#include <avr/wdt.h>

volatile uint8_t DDRB, PORTB, DDRC, PORTC, DDRD, PORTD;
volatile uint8_t ACSR, ADCSRA, WDTCSR;
volatile uint8_t SPCR, SPSR, SPDR;
volatile uint8_t UCSR0A, UCSR0B, UDR0;
volatile uint8_t EECR, EEDR;
volatile uint16_t UBRR0, EEAR;

unsigned stub_wdt_reset_count;

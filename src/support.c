#include <avr/io.h>

#define UART_BAUD 9600UL
#define UART_UBRR ((F_CPU / (16UL * UART_BAUD)) - 1UL)

/** @brief Initialize UART0 for 9600 baud, 8-N-1 transmission. */
void uart_init(void)
{
    UBRR0H = (uint8_t)(UART_UBRR >> 8);
    UBRR0L = (uint8_t)UART_UBRR;
    UCSR0A = 0;
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

/**
 * @brief Transmit one character on UART0.
 * @param value Character to transmit.
 */
void uart_write_char(char value)
{
    while ((UCSR0A & (1 << UDRE0)) == 0) {
    }
    UDR0 = (uint8_t)value;
}

/**
 * @brief Transmit a null-terminated string on UART0.
 * @param text String to transmit.
 */
void uart_write_string(const char *text)
{
    while (*text != '\0') {
        uart_write_char(*text++);
    }
}

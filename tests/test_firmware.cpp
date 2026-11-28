#include <string.h>

/* Compile the firmware translation unit as-is so its static state is reachable. */
#define main firmware_main
#include "main.cpp"
#undef main

#include "test_framework.h"

static void setup(void)
{
    DDRB = PORTB = DDRC = PORTC = DDRD = PORTD = 0;
    ACSR = ADCSRA = WDTCSR = 0;
    SPCR = SPSR = SPDR = 0;
    UCSR0A = UCSR0B = UDR0 = 0;
    EECR = EEDR = 0;
    UBRR0 = EEAR = 0;
    stub_wdt_reset_count = 0;
    flag = 0;
    systime = 0;
    Uart_Ini();
}

/* Run Uart_Hdl until the transmit ring buffer is empty. */
static size_t drain(char *out, size_t max)
{
    size_t n = 0;

    UCSR0A = (1 << UDRE0);
    while (_usart.o != _usart.i && n < max) {
        Uart_Hdl();
        out[n++] = (char)UDR0;
    }
    return n;
}

static void test_htc(void)
{
    CHECK_EQ('0', HTC(0x0));
    CHECK_EQ('9', HTC(0x9));
    CHECK_EQ('A', HTC(0xA));
    CHECK_EQ('F', HTC(0xF));
    CHECK_EQ('B', HTC(0x1B));
}

static void test_long_to_abcd_four_digits(void)
{
    unsigned char buf[8];

    memset(buf, '.', sizeof buf);
    LongToABCD(1234, 4, &buf[5]);
    CHECK(memcmp(&buf[2], "1234", 4) == 0);
    CHECK_EQ('.', buf[1]);
}

static void test_long_to_abcd_short_number(void)
{
    unsigned char buf[8];

    memset(buf, '.', sizeof buf);
    LongToABCD(7, 4, &buf[5]);
    CHECK_EQ('7', buf[5]);
    CHECK_EQ('.', buf[4]);

    memset(buf, '.', sizeof buf);
    LongToABCD(0, 4, &buf[5]);
    CHECK_EQ('0', buf[5]);
    CHECK_EQ('.', buf[4]);
}

static void test_long_to_abcd_range_counts_digit_pairs(void)
{
    unsigned char buf[8];

    memset(buf, '.', sizeof buf);
    LongToABCD(1234, 1, &buf[5]);
    CHECK(memcmp(&buf[4], "34", 2) == 0);
    CHECK_EQ('.', buf[3]);
}

static void test_uart_ini(void)
{
    setup();
    CHECK_EQ(0, UCSR0A);
    CHECK_EQ((1 << RXEN0) | (1 << TXEN0), UCSR0B);
    CHECK_EQ(3, UBRR0);
    CHECK(_usart.i == _usart.buf);
    CHECK(_usart.o == _usart.buf);
}

static void test_uart_transmits_in_order(void)
{
    char out[16];
    size_t n;

    setup();
    Uart_Wr((unsigned char *)"abc", 3);
    n = drain(out, sizeof out);
    CHECK_EQ(3, n);
    CHECK(memcmp(out, "abc", 3) == 0);
}

static void test_uart_waits_for_data_register_empty(void)
{
    setup();
    Uart_Wr((unsigned char *)"x", 1);

    UCSR0A = 0;
    Uart_Hdl();
    CHECK_EQ(0, UDR0);

    UCSR0A = (1 << UDRE0);
    Uart_Hdl();
    CHECK_EQ('x', UDR0);
}

static void test_uart_idle_leaves_data_register(void)
{
    setup();
    UCSR0A = (1 << UDRE0);
    UDR0 = 0x55;
    Uart_Hdl();
    CHECK_EQ(0x55, UDR0);
}

static void test_uart_ring_buffer_wraps(void)
{
    char out[SIZOF_BUF * 2];
    unsigned char data[100];
    size_t n;
    size_t i;

    setup();
    for (i = 0; i < sizeof data; i++)
        data[i] = (unsigned char)i;
    Uart_Wr(data, (unsigned char)sizeof data);
    drain(out, sizeof out);

    for (i = 0; i < sizeof data; i++)
        data[i] = (unsigned char)(i + 100);
    Uart_Wr(data, (unsigned char)sizeof data);
    n = drain(out, sizeof out);

    CHECK_EQ(sizeof data, n);
    CHECK(memcmp(out, data, sizeof data) == 0);
}

static void test_dbg_msg_adds_prefix_and_newline(void)
{
    char out[SIZOF_BUF];
    size_t n;

    setup();
    Dbg_Msg(reinterpret_cast<const unsigned char *>("AB"), 2);
    n = drain(out, sizeof out);
    CHECK_EQ(9, n);
    CHECK(memcmp(out, "\n -I- AB\n", 9) == 0);
}

static void test_dbg_msg_truncates_long_messages(void)
{
    char out[SIZOF_BUF];
    unsigned char msg[100];
    size_t n;

    setup();
    memset(msg, 'x', sizeof msg);
    Dbg_Msg(msg, (unsigned char)sizeof msg);
    n = drain(out, sizeof out);
    CHECK_EQ(DBGMAXLEN + 1, n);
    CHECK_EQ('\n', out[n - 1]);
}

static void test_spi_byte_is_forwarded_to_uart(void)
{
    char out[4];
    size_t n;

    setup();
    Spi_Slave_Hdl();
    CHECK(_usart.i == _usart.o);

    SPSR = (1 << SPIF);
    SPDR = 0x42;
    Spi_Slave_Hdl();
    n = drain(out, sizeof out);
    CHECK_EQ(1, n);
    CHECK_EQ(0x42, (unsigned char)out[0]);
}

static void test_read_char_uses_eeprom_registers(void)
{
    setup();
    EEDR = 0x5A;
    CHECK_EQ(0x5A, ReadChar(0x10));
    CHECK_EQ(0x10, EEAR);
    CHECK(EECR & (1 << EERE));
}

static void test_write_char_starts_eeprom_write(void)
{
    setup();
    WriteChar(0x20, 0xA5);
    CHECK_EQ(0x20, EEAR);
    CHECK_EQ(0xA5, EEDR);
    CHECK(EECR & (1 << EEMPE));
    CHECK(EECR & (1 << EEPE));
    CHECK(flag & (1 << EEPBUSY));
}

static void test_write_char_int_skips_busy_eeprom(void)
{
    setup();
    EECR = (1 << EEPE);
    WriteCharInt(0x30, 0x11);
    CHECK_EQ(0, EEAR);
    CHECK_EQ(0, flag);

    EECR = 0;
    WriteCharInt(0x30, 0x11);
    CHECK_EQ(0x30, EEAR);
    CHECK_EQ(0x11, EEDR);
    CHECK(flag & (1 << EEPBUSY));
}

static void test_wait_kicks_watchdog_per_tick(void)
{
    setup();
    Wait(3);
    CHECK_EQ(3, stub_wdt_reset_count);
}

static void test_init_configures_peripherals(void)
{
    char out[SIZOF_BUF];
    size_t n;

    setup();
    Init();

    CHECK_EQ(0x03, DDRB);
    CHECK_EQ(0x3C, PORTB);
    CHECK(ACSR & (1 << ACD));
    CHECK(!(ADCSRA & (1 << ADEN)));
    CHECK_EQ(1 << SPE, SPCR);
    CHECK_EQ(3, UBRR0);
    CHECK_EQ(0, flag);

    n = drain(out, sizeof out);
    CHECK_EQ(21, n);
    CHECK(memcmp(out, "\n -I- M48_SPI_DBG_10\n", 21) == 0);
}

int main(void)
{
    RUN_TEST(test_htc);
    RUN_TEST(test_long_to_abcd_four_digits);
    RUN_TEST(test_long_to_abcd_short_number);
    RUN_TEST(test_long_to_abcd_range_counts_digit_pairs);
    RUN_TEST(test_uart_ini);
    RUN_TEST(test_uart_transmits_in_order);
    RUN_TEST(test_uart_waits_for_data_register_empty);
    RUN_TEST(test_uart_idle_leaves_data_register);
    RUN_TEST(test_uart_ring_buffer_wraps);
    RUN_TEST(test_dbg_msg_adds_prefix_and_newline);
    RUN_TEST(test_dbg_msg_truncates_long_messages);
    RUN_TEST(test_spi_byte_is_forwarded_to_uart);
    RUN_TEST(test_read_char_uses_eeprom_registers);
    RUN_TEST(test_write_char_starts_eeprom_write);
    RUN_TEST(test_write_char_int_skips_busy_eeprom);
    RUN_TEST(test_wait_kicks_watchdog_per_tick);
    RUN_TEST(test_init_configures_peripherals);
    return TEST_SUMMARY();
}

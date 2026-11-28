#include <string.h>

#include "spiuart.h"
#include "test_framework.h"

static BYTE eeprom[MAX_EEPADRESS];

/* Host mocks for the byte-level EEPROM routines implemented in main.c. */
BYTE ReadChar(WORD adr)
{
    return eeprom[adr];
}

void WriteChar(WORD adr, BYTE dat)
{
    eeprom[adr] = dat;
}

static void test_word_is_stored_big_endian(void)
{
    memset(eeprom, 0, sizeof eeprom);
    WriteWord(0x10, 0x1234);
    CHECK_EQ(0x12, eeprom[0x10]);
    CHECK_EQ(0x34, eeprom[0x11]);
    CHECK_EQ(0x00, eeprom[0x12]);
}

static void test_word_roundtrip(void)
{
    memset(eeprom, 0, sizeof eeprom);
    WriteWord(0x40, 0xBEEF);
    CHECK_EQ(0xBEEF, ReadWord(0x40));
}

static void test_long_is_stored_big_endian(void)
{
    memset(eeprom, 0, sizeof eeprom);
    WriteLong(0x20, 0xA1B2C3D4UL);
    CHECK_EQ(0xA1, eeprom[0x20]);
    CHECK_EQ(0xB2, eeprom[0x21]);
    CHECK_EQ(0xC3, eeprom[0x22]);
    CHECK_EQ(0xD4, eeprom[0x23]);
    CHECK_EQ(0x00, eeprom[0x24]);
}

static void test_long_roundtrip(void)
{
    memset(eeprom, 0, sizeof eeprom);
    WriteLong(0x100, 0x12345678UL);
    CHECK_EQ(0x12345678UL, ReadLong(0x100));
}

int main(void)
{
    RUN_TEST(test_word_is_stored_big_endian);
    RUN_TEST(test_word_roundtrip);
    RUN_TEST(test_long_is_stored_big_endian);
    RUN_TEST(test_long_roundtrip);
    return TEST_SUMMARY();
}

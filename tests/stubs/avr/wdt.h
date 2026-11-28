#ifndef AVR_STUB_WDT_H
#define AVR_STUB_WDT_H

extern unsigned stub_wdt_reset_count;

#define wdt_reset() (stub_wdt_reset_count++)

#endif

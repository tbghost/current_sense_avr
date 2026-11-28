#include <avr/io.h>

.global asm_led_toggle
.type asm_led_toggle, @function
asm_led_toggle:
    in r24, _SFR_IO_ADDR(PORTB)
    ldi r25, (1 << PB5)
    eor r24, r25
    out _SFR_IO_ADDR(PORTB), r24
    ret

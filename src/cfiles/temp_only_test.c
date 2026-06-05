/* temp_only_test.c
 * Blocking temperature test that prints result only to the 16x2 LCD.
 * Usage: call Temp_LCDTest_once() after lcd_init() and OneWire_Init().
 */
#include "../hfiles/temp_only_test.h"
#include "../hfiles/onewire.h"
#include "../hfiles/timer_delay.h"
#include "../hfiles/lcd.h"
#include "../hfiles/utils.h"
#include <stdint.h>

void Temp_LCDTest_once(void)
{
    uint8_t lsb = 0, msb = 0;
    int16_t raw = 0;
    int temp_x10 = 0;
    char buf[16];

    /* Start conversion (Skip ROM) */
    if(!OneWire_Reset())
    {
        lcd_clear();
        lcd_set_cursor(0, 0);
        lcd_print("OW Reset fail");
        return;
    }
    OneWire_WriteByte(0xCC); /* Skip ROM */
    OneWire_WriteByte(0x44); /* Convert T */

    /* Wait conversion (typical 750 ms for 12-bit) */
    delayMs(800);

    /* Read scratchpad */
    if(!OneWire_Reset())
    {
        lcd_clear();
        lcd_set_cursor(0, 0);
        lcd_print("No device");
        return;
    }
    OneWire_WriteByte(0xCC); /* Skip ROM */
    OneWire_WriteByte(0xBE); /* Read Scratchpad */
    lsb = OneWire_ReadByte();
    msb = OneWire_ReadByte();

    raw = (int16_t)((msb << 8) | lsb);
    /* Convert raw to tenths of degrees: temp_x10 = raw * 5 / 8 */
    temp_x10 = (int)((int32_t)raw * 5 / 8);

    /* Display on LCD (first row) */
    lcd_clear();
    lcd_set_cursor(0, 0);
    lcd_print("Temp:");

    /* Print whole and fractional part */
    int whole = temp_x10 / 10;
    int frac  = temp_x10 % 10;
    if(frac < 0) frac = -frac;

    intToStr(whole, buf);
    lcd_print(buf);
    lcd_print(".");
    intToStr(frac, buf);
    lcd_print(buf);
    lcd_print("C");

    /* Second row: raw bytes for debug */
    lcd_set_cursor(0, 1);
    lcd_print("L:");
    intToStr(lsb, buf); lcd_print(buf);
    lcd_print(" M:");
    intToStr(msb, buf); lcd_print(buf);
}

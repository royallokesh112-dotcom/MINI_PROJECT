#include <LPC21xx.h>
#include "lcd_defines.h"
#include "defines.h"
#include "types.h"
#include "delay.h"

/**
 * @brief Writes an 8-bit value to the LCD.
 *
 * @details Transfers a byte through the parallel data bus and
 *          generates an enable pulse to latch the data.
 *
 * @param[in] byte Command or character to be transmitted.
 *
 * @note The register selection must be configured before calling
 *       this function.
 */
void Writelcd(u8 byte)
{
    /* Select LCD write operation. */
    IOCLR0 = 1 << LCD_RW;

    /* Place the byte on the 8-bit data bus (D0-D7). */
    WRITEBYTE(IOPIN0, LCD_DATA, byte);

    /* Generate an enable pulse to latch the data. */
    IOSET0 = 1 << LCD_EN;
    delay_us(1);
    IOCLR0 = 1 << LCD_EN;

    /* Allow sufficient time for command execution. */
    delay_ms(2);
}

/**
 * @brief Sends a command to the LCD instruction register.
 *
 * @param[in] cmd LCD instruction byte.
 */
void Cmdlcd(u8 cmd)
{
    /* Select the instruction register by clearing RS. */
    IOCLR0 = 1 << LCD_RS;

    Writelcd(cmd);
}

/**
 * @brief Initializes the LCD in 8-bit interface mode.
 *
 * @details Configures GPIO directions, executes the power-on
 *          initialization sequence, and sets the LCD operating mode.
 *
 * @note Uses fixed delays instead of busy flag polling.
 */
void Initlcd(void)
{
    /* Configure LCD data and control pins as GPIO outputs. */
    IODIR0 |= (0xFF << LCD_DATA) | (1 << LCD_RS) |
              (1 << LCD_RW) | (1 << LCD_EN);

    /* Allow the LCD power supply to stabilize. */
    delay_ms(15);

    /* Execute the LCD initialization sequence. */
    Cmdlcd(0x30);
    delay_ms(4);
    delay_us(100);

    Cmdlcd(0x30);
    delay_us(100);

    Cmdlcd(0x30);

    /* Configure 8-bit interface and two-line display mode. */
    Cmdlcd(MODE_8BIT_2LINE);

    /* Enable the display and disable the cursor. */
    Cmdlcd(DSP_ON_CUR_OFF);

    /* Clear display memory and reset the cursor position. */
    Cmdlcd(CLEAR_LCD);

    /* Configure automatic cursor movement to the right. */
    Cmdlcd(SHIFT_CUR_RIGHT);
}

/**
 * @brief Displays a single character on the LCD.
 *
 * @param[in] asciiVal Character code to be displayed.
 */
void Charlcd(u8 asciiVal)
{
    /* Select the LCD data register. */
    IOSET0 = 1 << LCD_RS;

    /* Write the character through the data register. */
    Writelcd(asciiVal);
}

/**
 * @brief Displays a null-terminated string on the LCD.
 *
 * @param[in] s Pointer to the string to be displayed.
 *
 * @pre The pointer must reference a valid null-terminated string.
 */
void Strlcd(s8 *s)
{
    /* Transmit characters until the null terminator is reached. */
    while (*s)
        Charlcd(*s++);
}

/**
 * @brief Displays an unsigned 32-bit integer in decimal format.
 *
 * @details Extracts decimal digits using modulo and division
 *          operations and displays them in reverse extraction order.
 *
 * @param[in] n Unsigned 32-bit integer to be displayed.
 *
 * @note Supports values from 0 to 4294967295.
 */
void U32lcd(u32 n)
{
    s32 i = 0;

    /* Maximum of 10 decimal digits for a 32-bit unsigned integer. */
    u8 a[10];

    /* Handle zero as a special case. */
    if (n == 0)
    {
        Charlcd('0');
    }
    else
    {
        /* Extract digits from least to most significant. */
        while (n > 0)
        {
            /* Convert the extracted digit to its ASCII value. */
            a[i++] = (n % 10) + 48;
            n /= 10;
        }

        /* Display digits from most to least significant. */
        for (--i; i >= 0; i--)
        {
            Charlcd(a[i]);
        }
    }
}

/**
 * @brief Displays a signed 32-bit integer in decimal format.
 *
 * @param[in] n Signed 32-bit integer to be displayed.
 *
 * @note Negative values are displayed with a leading minus sign.
 */
void S32lcd(s32 n)
{
    /* Handle negative values. */
    if (n < 0)
    {
        Charlcd('-');

        /* FIXME: Negating INT32_MIN causes signed integer overflow. */
        n = -n;
    }

    /* Display the magnitude using the unsigned integer routine. */
    U32lcd(n);
}

/**
 * @brief Displays a floating-point value with decimal precision.
 *
 * @details Separates the integer and fractional portions and
 *          displays the requested number of decimal digits.
 *
 * @param[in] fn  Floating-point value to be displayed.
 * @param[in] nDP Number of digits after the decimal point.
 *
 * @note Fractional digits are truncated rather than rounded.
 *       Floating-point representation may affect displayed precision.
 *
 * @pre The input must be finite, and its absolute integer portion
 *      must be representable as a 32-bit unsigned integer.
 */
void F32lcd(f32 fn, u8 nDP)
{
    u32 n, i;

    /* Handle negative floating-point values. */
    if (fn < 0.0)
    {
        Charlcd('-');
        fn = -fn;
    }

    /* Extract and display the integer portion. */
    n = fn;
    U32lcd(n);

    /* Display the decimal separator. */
    Charlcd('.');

    /* Extract and display fractional digits sequentially. */
    for (i = 0; i < nDP; i++)
    {
        fn = (fn - n) * 10;
        n = fn;

        /* Convert the fractional digit to its ASCII value. */
        Charlcd(n + 48);
    }
}

/**
 * @brief Loads custom character patterns into LCD CGRAM.
 *
 * @details Writes user-defined character bitmap data into
 *          Character Generator RAM and restores DDRAM addressing
 *          after completing the transfer.
 *
 * @param[in] p      Pointer to the custom character bitmap data.
 * @param[in] nBytes Number of bytes to be written into CGRAM.
 *
 * @pre The pointer must reference a valid buffer containing
 *      at least nBytes bytes.
 *
 * @note Standard HD44780-compatible LCDs provide 64 bytes of CGRAM,
 *       supporting up to eight custom 5x8 character patterns.
 */
void BuildCGRAM(u8 *p, u8 nBytes)
{
    u32 i;

    /* Set the CGRAM starting address. */
    Cmdlcd(GOTO_CGRAM_START);

    /* Select write operation and the data register. */
    IOCLR0 = 1 << LCD_RW;
    IOSET0 = 1 << LCD_RS;

    /* Transfer custom character bitmap data into CGRAM. */
    for (i = 0; i < nBytes; i++)
    {
        Writelcd(p[i]);
    }

    /* Restore DDRAM addressing at the first display position. */
    Cmdlcd(GOTO_LINE1_POS0);
}

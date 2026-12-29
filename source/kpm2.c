

/*========================== HEADER FILES ===================================*/

#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"

/*========================== GLOBAL VARIABLES ===============================*/

/**
 * @brief Keypad character lookup table.
 *
 * @details Maps the detected row and column indices to their
 *          corresponding keypad characters.
 */
u8 kpmlut[4][4] =
{
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

/*========================== FUNCTION DEFINITIONS ===========================*/

/**
 * @brief Initializes the matrix keypad GPIO pins.
 *
 * @details Configures the four keypad row pins as outputs.
 *          Column pins must be configured as inputs.
 *
 * @param  None
 * @return None
 */
void Initkpm(void)
{
    IODIR1 |= 1 << ROW0;
    IODIR1 |= 1 << ROW1;
    IODIR1 |= 1 << ROW2;
    IODIR1 |= 1 << ROW3;
}

/**
 * @brief Scans the keypad column input pins.
 *
 * @details Performs a logical AND operation on all four column
 *          inputs to detect an active-low key press.
 *
 * @param  None
 * @return 1 if all columns are HIGH.
 * @return 0 if any column is LOW.
 */
u8 colscan(void)
{
    u8 t;

    t = READBIT(IOPIN1, COL0) &
        READBIT(IOPIN1, COL1) &
        READBIT(IOPIN1, COL2) &
        READBIT(IOPIN1, COL3);

    return t;
}

/**
 * @brief Identifies the row associated with a pressed key.
 *
 * @details Sequentially drives each row LOW while keeping the
 *          remaining rows HIGH and monitors the column inputs.
 *
 * @param  None
 * @return Row index (0 to 3) when a key is detected.
 * @return 0xFF if no valid row is detected.
 */
u8 rowcheck(void)
{
    u8 r;

    /* Initialize with an invalid row index. */
    r = 0xFF;

    /* Scan row 0. */
    IOCLR1 = 1 << ROW0;
    IOSET1 = 1 << ROW1;
    IOSET1 = 1 << ROW2;
    IOSET1 = 1 << ROW3;

    if (colscan() == 0)
    {
        r = 0;
        goto last;
    }

    /* Scan row 1. */
    IOSET1 = 1 << ROW0;
    IOCLR1 = 1 << ROW1;
    IOSET1 = 1 << ROW2;
    IOSET1 = 1 << ROW3;

    if (colscan() == 0)
    {
        r = 1;
        goto last;
    }

    /* Scan row 2. */
    IOSET1 = 1 << ROW0;
    IOSET1 = 1 << ROW1;
    IOCLR1 = 1 << ROW2;
    IOSET1 = 1 << ROW3;

    if (colscan() == 0)
    {
        r = 2;
        goto last;
    }

    /* Scan row 3. */
    IOSET1 = 1 << ROW0;
    IOSET1 = 1 << ROW1;
    IOSET1 = 1 << ROW2;
    IOCLR1 = 1 << ROW3;

    if (colscan() == 0)
    {
        r = 3;
        goto last;
    }

last:

    /* Restore all row outputs to the LOW state. */
    IOCLR1 = 1 << ROW0;
    IOCLR1 = 1 << ROW1;
    IOCLR1 = 1 << ROW2;
    IOCLR1 = 1 << ROW3;

    return r;
}

/**
 * @brief Identifies the column associated with a pressed key.
 *
 * @details Checks each column input for an active-low signal.
 *
 * @pre    At least one column must be LOW.
 *
 * @param  None
 * @return Column index (0 to 3).
 */
u8 colcheck(void)
{
    u8 c;

    if (READBIT(IOPIN1, COL0) == 0)
        c = 0;

    else if (READBIT(IOPIN1, COL1) == 0)
        c = 1;

    else if (READBIT(IOPIN1, COL2) == 0)
        c = 2;

    else if (READBIT(IOPIN1, COL3) == 0)
        c = 3;

    return c;
}

/**
 * @brief Detects and returns the pressed keypad character.
 *
 * @details Waits for a key press, identifies the corresponding
 *          row and column, and retrieves the character from
 *          the keypad lookup table.
 *
 * @note   This is a blocking function. Execution remains inside
 *         the function until a key press is detected.
 *
 * @param  None
 * @return ASCII character of the detected key.
 */
u8 keyscan(void)
{
    u8 r, c, keyV;

    /* Wait until a key press is detected. */
    while (colscan());

    /* Identify the active row and column. */
    r = rowcheck();
    c = colcheck();

    /* Retrieve the corresponding keypad character. */
    keyV = kpmlut[r][c];

    return keyV;
}

/**
 * @brief Reads a multi-digit unsigned integer from the keypad.
 *
 * @details Accepts numeric characters and constructs an unsigned
 *          integer while displaying the current value on the LCD.
 *
 *          Key operations:
 *          - '0' to '9': Append a numeric digit.
 *          - 'B'       : Remove the last digit.
 *          - '*'       : Clear the LCD and terminate input.
 *          - Other keys: Terminate numeric input.
 *
 * @note   The function blocks until a termination key is pressed.
 *         A fixed delay is used to reduce rapid key detection.
 *
 * @param  None
 * @return Accumulated unsigned 32-bit integer.
 */
u32 ReadNum(void)
{
    u32 keyV, sum = 0;

    while (1)
    {
        /* Read the pressed key and apply an input delay. */
        keyV = keyscan();
        delay_ms(300);

        if ((keyV >= '0') && (keyV <= '9'))
        {
            /* Convert ASCII digit and append to the value. */
            sum = (sum * 10) + (keyV - '0');

            /* Clear the previous numeric display. */
            Cmdlcd(GOTO_LINE2_POS0);
            Strlcd("                ");
            Cmdlcd(GOTO_LINE2_POS0);

            /* Display the updated numeric value. */
            U32lcd(sum);

            /* Wait for key release to avoid repeated entry. */
            while (colscan() == 0);
        }
        else if (keyV == 'B')
        {
            /* Remove the least significant decimal digit. */
            sum = sum / 10;

            /* Refresh the LCD input field. */
            Cmdlcd(GOTO_LINE2_POS0);
            Strlcd("                ");
            Cmdlcd(GOTO_LINE2_POS0);

            if (sum)
            {
                U32lcd(sum);
            }
        }
        else
        {
            /* Clear the LCD when the '*' key is pressed. */
            if (keyV == '*')
            {
                Cmdlcd(CLEAR_LCD);
            }

            /* Wait for key release before terminating input. */
            while (colscan() == 0);

            break;
        }
    }

    return sum;
}

/**
 * @brief Reads numeric input and reports the terminating key.
 *
 * @details Accumulates numeric digits into the supplied variable
 *          and updates the LCD with the current numeric value.
 *          Input terminates when a non-numeric key is detected.
 *
 * @param[in,out] num
 *        Pointer to the initialized numeric accumulator.
 *
 * @param[out] lastkey
 *        Pointer used to store the last detected keypad character.
 *
 * @pre    Both pointers must be valid and non-NULL.
 *         The numeric accumulator must be initialized by the caller.
 *
 * @note   This is a blocking function.
 *
 * @return None
 */
void ReadNum2(u32 *num, u8 *lastkey)
{
    while (1)
    {
        /* Store the detected keypad character. */
        *lastkey = keyscan();

        if ((*lastkey >= '0') && (*lastkey <= '9'))
        {
            /* Append the received digit to the accumulator. */
            *num = (*num * 10) + (*lastkey - '0');

            /* Display the updated numeric value. */
            Cmdlcd(GOTO_LINE2_POS0);
            U32lcd(*num);

            /* Wait until the pressed key is released. */
            while (colscan() == 0);
        }
        else
        {
            /* Clear the LCD if the designated clear key is received. */
            if (*lastkey == 'c')
            {
                Cmdlcd(CLEAR_LCD);
            }

            /* Wait for key release and terminate numeric input. */
            while (colscan() == 0);

            break;
        }
    }
}

/*========================== END OF FILE ====================================*/

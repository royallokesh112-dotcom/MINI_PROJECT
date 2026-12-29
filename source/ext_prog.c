#include "header_files.h"
#include "header.h"

/* Interrupt event and configuration menu status flags. */
volatile u32 external_int = 0, flag = 0;

/* Shared menu selection and street light scheduling parameters. */
extern s32 op, start_hour, end_hour, start_min, end_min;

/* Temporary storage for input validation. */
s32 temp;

/* External interrupt configuration masks and VIC channel. */
#define PIN_EXT_FUNC         0X15400300
#define EXT0_CHAN_NO         17
#define EXT0_INT_CLR         0X08
#define EXT0_MODE_EDG_SEN    0X08
#define EXT0_RISE_EDG_SEN    0X08

/**
 * @brief Handles the external interrupt event.
 *
 * @details Sets the interrupt status flag for foreground processing,
 *          clears the pending interrupt, and acknowledges the VIC.
 *
 * @note LCD and keypad operations are deferred to the foreground
 *       application to minimize interrupt latency.
 */
void external_ISR(void) __irq
{
    external_int = 1;

    /* Clear the pending external interrupt. */
    EXTINT = EXT0_INT_CLR;

    /* Acknowledge interrupt completion to the VIC. */
    VICVectAddr = 0;
}

/**
 * @brief Configures the external interrupt and VIC.
 *
 * @details Configures pin multiplexing, edge-sensitive triggering,
 *          IRQ selection, and interrupt vector registration.
 *
 * @note Channel 17 and mask 0x08 correspond to EINT3.
 *       Verify pin configuration against the target hardware.
 */
void set_external_interrup(void)
{
    /* Configure the required pin functions. */
    PINSEL1 &= ~(3 << (((20 - 16) * 2)));
    PINSEL1 |= PIN_EXT_FUNC;

    /* Clear any previously pending interrupt. */
    EXTINT = EXT0_INT_CLR;

    /* Configure edge-sensitive interrupt triggering. */
    EXTMODE = EXT0_MODE_EDG_SEN;

    /* Select IRQ mode instead of FIQ mode. */
    VICIntSelect &= ~(1 << EXT0_CHAN_NO);

    /* Enable the external interrupt channel. */
    VICIntEnable |= 1 << EXT0_CHAN_NO;

    /* Configure VIC vector slot 3. */
    VICVectCntl3 = 0X20 | EXT0_CHAN_NO;

    /* Register the interrupt service routine. */
    VICVectAddr3 = (unsigned int)external_ISR;
}

/**
 * @brief Processes the keypad-driven configuration menu.
 *
 * @details Provides an LCD-based interface for configuring:
 *          - RTC time
 *          - Street light operating schedule
 *          - RTC date and day of week
 *          - Menu exit
 *
 * @note This function performs blocking keypad operations
 *       and must be called outside the interrupt context.
 */
void external_int_occur(void)
{
    /* Indicate that the configuration menu is active. */
    flag = 1;

    /* Display the available configuration options. */
    Cmdlcd(CLEAR_LCD);

    Cmdlcd(GOTO_LINE1_POS0);
    Strlcd("1.TIME");

    Cmdlcd(GOTO_LINE2_POS0);
    Strlcd("2.SET");

    Cmdlcd(GOTO_LINE1_POS0 + 9);
    Strlcd("3.DATE");

    Cmdlcd(GOTO_LINE2_POS0 + 9);
    Strlcd("4.EXIT");

    /* Read and display the selected menu option. */
    op = ReadNum();

    Cmdlcd(CLEAR_LCD);
    U32lcd(op);
    delay_ms(100);

    switch (op)
    {
        /* RTC time configuration. */
        case 1:
        {
Hour:
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("SET HOUR");

            temp = ReadNum();

            /* Validate the hour against the 24-hour format. */
            if (temp < 0 || temp > 23)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID HOUR");
                delay_s(1);
                goto Hour;
            }

            HOUR = temp;

Min:
            Cmdlcd(CLEAR_LCD);
            Strlcd("SET MIN");

            MIN = ReadNum();

            /* FIXME: Validate the newly entered minute instead of temp. */
            if (temp < 0 || temp > 59)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID MIN");
                delay_ms(1000);
                goto Min;
            }

            MIN = temp;

Sec:
            Cmdlcd(CLEAR_LCD);
            Strlcd("SET SEC");

            SEC = ReadNum();

            /* FIXME: Validate the newly entered second instead of temp. */
            if (temp < 0 || temp > 59)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID SEC");
                delay_ms(1000);
                goto Sec;
            }

            SEC = temp;
        }
        break;

        /* Street light operating schedule configuration. */
        case 2:
        {
            flag = 1;

Hour_on:
            /* Request the street light activation hour. */
            Cmdlcd(CLEAR_LCD);
            Strlcd("HOURS LIGHT ON");

            start_hour = ReadNum();

            /* FIXME: temp does not contain the newly entered hour. */
            if (temp < 0 || temp > 23)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID TIME");
                delay_s(1);
                goto Hour_on;
            }

            start_hour = temp;

Min_on:
            /* Request the street light activation minute. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("MINS LIGHT ON");

            start_min = ReadNum();

            /* FIXME: Validate the newly entered activation minute. */
            if (temp < 0 || temp > 59)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID MIN");
                delay_ms(1000);
                goto Min_on;
            }

            start_min = temp;

Hour_end:
            /* Request the street light deactivation hour. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("HOURS LIGHT OF");

            end_hour = ReadNum();

            /* FIXME: Validate the newly entered deactivation hour. */
            if (temp < 0 || temp > 23)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID TIME");
                delay_ms(100);
                goto Hour_end;
            }

            /* FIXME: This assignment should update end_hour. */
            start_hour = temp;

Min_off:
            /* Request the street light deactivation minute. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("MIN LIGHT OFF");

            end_min = ReadNum();

            /* FIXME: Validate the newly entered deactivation minute. */
            if (temp < 0 || temp > 59)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID MIN");
                delay_ms(1000);
                goto Min_off;
            }

            /* FIXME: This assignment should update end_min. */
            start_min = temp;
        }
        break;

        /* RTC date and day-of-week configuration. */
        case 3:
        {
DATE:
            /* Request the day of the month. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("SET DATE");

            DOM = ReadNum();

            /* Validate the basic day-of-month range (1-31). */
            if (DOM < 1 || DOM > 31)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID DATE");
                delay_ms(100);
                goto DATE;
            }

Month:
            /* Request the calendar month. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("SET MONTH");

            MONTH = ReadNum();

            /* Validate the month range (1-12). */
            if (MONTH < 1 || MONTH > 12)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID MONTH");
                delay_ms(100);
                goto Month;
            }

Year:
            /* Request the calendar year. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("SET YEAR");

            YEAR = ReadNum();

            /* Validate the supported year range (2000-2099). */
            if (YEAR < 2000 || YEAR > 2099)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID YEAR");
                delay_ms(100);
                goto Year;
            }

DAY:
            /* Request the day-of-week index. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("SET DAY");

            DOW = ReadNum();

            /* Validate the day-of-week range (0-6). */
            if (DOW > 6)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID DAY");
                delay_ms(100);
                goto DAY;
            }
        }
        break;

        /* Exit the configuration menu. */
        case 4:
        {
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("EXITING MENU..");

            delay_ms(100);
            Cmdlcd(CLEAR_LCD);

            /* Reset interrupt and configuration status flags. */
            external_int = 0;
            flag = 0;

            /* Return control to the foreground application. */
            return;
        }
    }

    /* Clear the LCD after processing the selected operation. */
    Cmdlcd(CLEAR_LCD);
}

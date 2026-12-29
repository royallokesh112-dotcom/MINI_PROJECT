#include "header_files.h"
#include "header.h"

extern s32 start_hour, end_hour, start_min, end_min;
extern volatile u32 flag;

/* Day-of-week lookup table indexed by the RTC DOW register. */
static char days[][4] =
{
    "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"
};

/* Indicates whether the street light operating interval is active. */
volatile s32 alarm = 0;

/**
 * @brief Displays the current RTC time, date, and day on the LCD.
 *
 * @note Includes a blocking delay of one second.
 */
void display_time()
{
    /* Display time in HH:MM:SS format. */
    Cmdlcd(GOTO_LINE1_POS0);
    Charlcd((HOUR / 10) + '0');
    Charlcd((HOUR % 10) + '0');
    Charlcd(':');
    Charlcd((MIN / 10) + '0');
    Charlcd((MIN % 10) + '0');
    Charlcd(':');
    Charlcd((SEC / 10) + '0');
    Charlcd((SEC % 10) + '0');

    /* Display the day of the week. */
    Cmdlcd(GOTO_LINE1_POS0 + 9);
    Strlcd((char *)days[DOW]);

    /* Display the calendar date. */
    Cmdlcd(GOTO_LINE2_POS0);
    Charlcd((DOM / 10) + '0');
    Charlcd((DOM % 10) + '0');
    Charlcd('/');
    Charlcd((MONTH / 10) + '0');
    Charlcd((MONTH % 10) + '0');
    Charlcd('/');
    U32lcd(YEAR % 100);

    delay_s(1);
}

/**
 * @brief Checks whether the current time is within the operating interval.
 *
 * @return 1 if the operating interval is active, otherwise 0.
 *
 * @note Supports schedules crossing midnight.
 *       Equal start and end times disable the operating interval.
 */
u32 check_boundary(void)
{
    u32 current, start, end;

    /* Convert time values into minutes elapsed since midnight. */
    current = HOUR * 60 + MIN;
    start = start_hour * 60 + start_min;
    end = end_hour * 60 + end_min;

    /* Operating interval within the same calendar day. */
    if (start < end)
    {
        return (current >= start &&
                current < end);
    }

    /* Operating interval crossing midnight. */
    else if (start > end)
    {
        return (current >= start ||
                current < end);
    }

    return 0;
}

/**
 * @brief Handles the RTC alarm interrupt and updates the next alarm.
 */
void RTC_ISR(void) __irq
{
    if (ILR & 0X02)
    {
        /* Clear the alarm interrupt and update the schedule. */
        ILR = 0X02;
        set_alarm();
    }

    /* Acknowledge interrupt completion to the VIC. */
    VICVectAddr = 0;
}

/**
 * @brief Configures the RTC alarm and vectored interrupt controller.
 */
void RTC_IntSet(void)
{
    /* Disable alarm matching during initialization. */
    AMR = 0xFF;

    /* Enable the RTC using the external 32.768 kHz clock source. */
    CCR = 0X11;

    init_alarm(HOUR);

    /* Clear pending interrupts and disable counter increment interrupts. */
    ILR = 0X03;
    CIIR = 0X00;

    /* Configure RTC interrupt channel 13 in VIC vector slot 0. */
    VICIntEnable = 1 << 13;
    VICIntSelect &= ~(1 << 13);
    VICVectCntl0 = 0x20 | 13;
    VICVectAddr0 = (unsigned long)RTC_ISR;

    /* Enable alarm matching for hours and minutes. */
    AMR = 0XF9;
}

/**
 * @brief Updates the RTC alarm based on the current operating interval.
 *
 * @details Schedules the next activation or deactivation boundary
 *          and disables street lights outside the configured interval.
 */
void set_alarm(void)
{
    /* Disable alarm matching while updating alarm registers. */
    AMR = 0xFF;

    if (check_boundary())
    {
        /* Schedule the next deactivation boundary. */
        ALHOUR = end_hour;
        ALMIN = end_min;
        alarm = 1;
    }
    else
    {
        /* Schedule the next activation boundary. */
        ALHOUR = start_hour;
        ALMIN = start_min;
        alarm = 0;

        /* Turn off all street lights outside the operating interval. */
        IOCLR1 = 0xF << STREET_LIGHTS;
    }

    /* Clear the pending alarm interrupt. */
    ILR = 0x02;

    /* Enable alarm matching only when the schedule is valid. */
    if (start_hour != end_hour ||
        start_min != end_min)
    {
        AMR = 0xF9;
    }

    flag = 0;
}

/**
 * @brief Initializes the RTC alarm using the configured schedule.
 *
 * @param[in] hour Retained for interface compatibility; unused.
 */
void init_alarm(unsigned int hour)
{
    (void)hour;
    set_alarm();
}

/**
 * @brief Placeholder for RTC date and time initialization.
 */
void init_time_set(void)
{
}

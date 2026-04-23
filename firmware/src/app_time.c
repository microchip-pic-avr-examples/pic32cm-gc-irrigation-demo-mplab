#include "app_time.h"
#include "peripheral/rtc/plib_rtc.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static volatile uint32_t secondsElapsed = 0;
static uint32_t offsetTime = 0;
static bool mustRedraw = false;

static volatile uint32_t secToNextDay = SECONDS_PER_DAY;
static CURRENT_DAY cDay = CURRENT_DAY_SUNDAY;

// Init the RTC Time
void AppTime_Init(void)
{
    uint8_t hours, minutes, seconds;
    char* idx_ptr = START_TIME;
    
    // Convert time digits
    hours = strtol(idx_ptr, &idx_ptr, 10);
    idx_ptr++;
    minutes = strtol(idx_ptr, &idx_ptr, 10);
    idx_ptr++;
    seconds = strtol(idx_ptr, &idx_ptr, 10);
    
    while (hours >= 24)
    {
        hours -= 24;
    }
    
    // Load count
    secondsElapsed = 0;
    offsetTime = (hours * SECONDS_PER_HOUR) + (minutes * SECONDS_PER_MIN) + seconds;
}

// Returns true if the offset changes
bool AppTime_MustRedraw(void)
{
    return mustRedraw;
}

// Clears the flag to redraw
void AppTime_ClearRedraw(void)
{
    mustRedraw = false;
}

// Sets the redraw flag
void AppTime_SetRedraw(void)
{
    mustRedraw = true;
}

// Set time offset
void AppTime_SetOffset(uint32_t seconds)
{
    offsetTime = seconds;
    
    // Calculate new time until day needs to be swapped
    current_time_t t;
    AppTime_clockGet(&t);
    
    RTC_Timer16Stop();
    secToNextDay = SECONDS_PER_DAY - ((t.hours * SECONDS_PER_HOUR) + (t.minutes * SECONDS_PER_MIN) + t.seconds);
    RTC_Timer16Start();
    
    mustRedraw = true;
}

// Returns true if exactly equal 
bool AppTime_isEqual(current_time_t* t1, current_time_t* t2)
{
    if ((t1->hours == t2->hours) && (t1->minutes == t2->minutes) && (t1->seconds == t2->seconds))
    {
        return true;
    }
    return false;
}
    
// Returns true if minutes and hours are equal
bool AppTime_isEqualMinHour(current_time_t* t1, current_time_t* t2)
{
    if ((t1->hours == t2->hours) && (t1->minutes == t2->minutes))
    {
        return true;
    }
    return false;
}

// Update the app time on tick
void AppTime_onTick(void)
{
    secondsElapsed++;
    
    // Logic for next day
    if (secToNextDay == 0)
    {
        secToNextDay = SECONDS_PER_DAY;
        if (cDay == CURRENT_DAY_SATURDAY)
        {
            cDay = CURRENT_DAY_SUNDAY;
        }
        else
        {
            cDay++;
        }
        mustRedraw = true;
    }
    else
    {
        secToNextDay--;
    }
}

// Has a minute elapsed since the reference?
bool AppTime_hasMinuteElapsed(uint32_t ref)
{
    // Time is in the future
    if (ref >= secondsElapsed)
    {
        return false;
    }
    
    if ((secondsElapsed - ref) >= SECONDS_PER_MIN)
    {
        return true;
    }
    return false;
}

// Has the specified delay lapsed?
bool AppTime_hasTimeElapsed(uint32_t ref, uint32_t length)
{
    // Time is in the future
    if (ref >= secondsElapsed)
    {
        return false;
    }
    
    if ((secondsElapsed - ref) >= length)
    {
        return true;
    }
    return false;
}

// Return the number of seconds since startup
uint32_t AppTime_runtimeGet(void)
{
    return secondsElapsed;
}

// Load the current time settings
void AppTime_clockGet(current_time_t* ptr)
{
    uint8_t hours = 0;
    uint8_t minutes = 0;
    uint32_t ticksCopy = (secondsElapsed + offsetTime);

    // Ensure we are under 24 hours
    while (ticksCopy >= SECONDS_PER_DAY)
    {
        ticksCopy -= SECONDS_PER_DAY;
    }

    while (ticksCopy >= SECONDS_PER_HOUR)
    {
        hours++;
        ticksCopy -= SECONDS_PER_HOUR;
    }

    while (ticksCopy >= SECONDS_PER_MIN)
    {
        minutes++;
        ticksCopy -= SECONDS_PER_MIN;
    }
    
    // Load Current Time Struct
    ptr->hours = hours;
    ptr->minutes = minutes;
    ptr->seconds = ticksCopy;
}

// Set the day offset
void AppTime_DaySet(CURRENT_DAY day)
{
    cDay = day;
    mustRedraw = true;
}

// Returns the current day
CURRENT_DAY AppTime_DayGet(void)
{
    return cDay;
}

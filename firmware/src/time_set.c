#include "time_set.h"
#include "app_time.h"
#include "disp_utility.h"
#include "gfx/legato/generated/screen/le_gen_screen_DemoRun.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

enum TIME_SET_STATE {
    TIME_SET_STATE_DAY = 0, TIME_SET_STATE_HOURS, TIME_SET_STATE_MINS, TIME_SET_STATE_AM_PM
};

static bool isEditing = false;
static enum TIME_SET_STATE timeState;
static uint32_t lastBlink;
static uint8_t hours, minutes;

static bool shouldBlink;
static bool redrawNeeded = false;
static bool isAM = true;
static CURRENT_DAY nDay = CURRENT_DAY_SUNDAY;
static int editPos;

static char editBuffer[TIME_SET_BUFFER_SIZE];

// Start time set
void Time_Set_StartEdit(void)
{
    isEditing = true;
    timeState = TIME_SET_STATE_DAY;
    lastBlink = AppTime_runtimeGet();
    shouldBlink = false;
    redrawNeeded = true;
    isAM = true;
    nDay = AppTime_DayGet();
    
    current_time_t cTime;
    AppTime_clockGet(&cTime);
    
    if (cTime.hours == 0)
    {
        cTime.hours = 12;
    }
    else if (cTime.hours > 12)
    {
        cTime.hours -= 12;
        isAM = false;
    }
    
    editPos = 0;
    hours = cTime.hours;
    minutes = cTime.minutes;
    
    // Init string buffer
    for (uint8_t i = 0; i < TIME_SET_BUFFER_SIZE; i++)
    {
        editBuffer[i] = '\0';
    }
    
    if (isAM)
    {
        sprintf(editBuffer, "%02d:%02d AM", hours, minutes);
    }
    else
    {
        sprintf(editBuffer, "%02d:%02d PM", hours, minutes);
    }
}

// Handle any button presses
void Time_Set_HandleButton(TOUCH_BUTTON button)
{
    if (button == TOUCH_BUTTON_YES)
    {
        // Advance state
        if (timeState == TIME_SET_STATE_AM_PM)
        {
            // Done!
            isEditing = false;
            
            uint32_t newOffset = 0;
            
            // Time Corrections
            if ((hours == 12) && (isAM))
            {
                // Midnight = 00:00
                hours -= 12;
            }
            else if (!isAM)
            {
                // PM = AM + 12
                hours += 12;
            }
            
            // Total time offset in seconds
            newOffset = (hours * SECONDS_PER_HOUR) + (minutes * SECONDS_PER_MIN);
            
            // Get seconds since boot
            uint32_t currentEpoch = AppTime_runtimeGet();
            
            if (newOffset >= currentEpoch)
            {
                // Remove any seconds that have passed
                newOffset -= currentEpoch;
            }
            else
            {
                // Offset = (SECONDS_PER_DAY - currentEpoch) + newOffset
                newOffset += (SECONDS_PER_DAY - currentEpoch);
            }
            AppTime_SetRedraw();
            AppTime_DaySet(nDay);
            AppTime_SetOffset(newOffset);
        }
        else
        {
            timeState++;
            editPos = 0;
        }
        
        shouldBlink = false;
        redrawNeeded = true;
        lastBlink = AppTime_runtimeGet();
        return;
    }
    if (button == TOUCH_BUTTON_NO)
    {
        if (timeState != TIME_SET_STATE_DAY)
        {
            timeState--;
            shouldBlink = false;
            redrawNeeded = true;
            lastBlink = AppTime_runtimeGet();
        }
        else
        {
            isEditing = false;
            redrawNeeded = true;
            shouldBlink = false;
            lastBlink = AppTime_runtimeGet();
            AppTime_SetRedraw();
        }
        return;
    }
    
    int key = Utility_TouchButtonToNumber(button);
    
    switch (timeState)
    {
    case TIME_SET_STATE_DAY:
    {
        if (nDay != CURRENT_DAY_SATURDAY)
        {
            nDay++;
        }
        else
        {
            nDay = CURRENT_DAY_SUNDAY;
        }
        lastBlink = AppTime_runtimeGet();
        shouldBlink = false;
        redrawNeeded = true;
        break;
    }
    case TIME_SET_STATE_HOURS:
    {
        if (editPos == 0)
        {
            if (key <= 1)
            {
                editBuffer[0] = key + '0';
                hours = (hours % 10) + (key * 10u);
            }
            else
            {
                editBuffer[0] = '0';
                editBuffer[1] = key + '0';
                hours = key;
            }
            lastBlink = AppTime_runtimeGet();
            shouldBlink = false;
            redrawNeeded = true;
            editPos = 1;
        }
        else if (editPos == 1)
        {
            if (hours < 10)
            {
                editBuffer[1] = key + '0';
                hours = key;
                editPos = 0;
                lastBlink = AppTime_runtimeGet();
                shouldBlink = false;
                redrawNeeded = true;
            }
            else
            {
                if (key <= 2)
                {
                    editBuffer[1] = key + '0';
                    hours += key;
                    editPos = 0;
                    lastBlink = AppTime_runtimeGet();
                    shouldBlink = false;
                    redrawNeeded = true;
                }
            }
        }
        break;
    }
    case TIME_SET_STATE_MINS:
    {
        if (editPos == 0)
        {
            if (key <= 5)
            {
                editBuffer[3] = '0' + key;
                minutes = (minutes % 10) + (key * 10);
            }
            else
            {
                editBuffer[3] = '0';
                editBuffer[4] = '0' + key;
                minutes = key;
            }
            lastBlink = AppTime_runtimeGet();
            shouldBlink = false;
            redrawNeeded = true;
            editPos = 1;
        }
        else if (editPos == 1)
        {
            editBuffer[4] = '0' + key;
            minutes = minutes - (minutes % 10) + key;
            lastBlink = AppTime_runtimeGet();
            shouldBlink = false;
            redrawNeeded = true;
            editPos = 0;
        }
        break;
    }
    case TIME_SET_STATE_AM_PM:
    {
        //00:00 AM
        isAM = !isAM;
        
        if (isAM)
        {
            editBuffer[6] = 'A';
        }
        else
        {
            editBuffer[6] = 'P';
        }
        lastBlink = AppTime_runtimeGet();
        shouldBlink = false;
        redrawNeeded = true;
        break;
    }
    }
}

// Returns true if editing the time
bool Time_Set_IsEditing(void)
{
    return isEditing;
}

// Returns true if a redraw is needed
bool Time_Set_RedrawNeeded(void)
{
    if (isEditing)
    {
        if (AppTime_hasTimeElapsed(lastBlink, 1u))
        {
            shouldBlink = !shouldBlink;
            redrawNeeded = false;
            lastBlink = AppTime_runtimeGet();
            return true;
        }
    }
    
    bool t = redrawNeeded;
    redrawNeeded = false;
    return t;
}

// Renders the current time
void Time_Set_RenderString(char* dst)
{
    sprintf(dst, "%s", editBuffer);
    
    if (!shouldBlink)
    {
        DemoRun_DayLabel->fn->setVisible(DemoRun_DayLabel, LE_TRUE);
        return;
    }
    
    uint8_t pos = editPos;
    
    if (timeState == TIME_SET_STATE_MINS)
    {
        pos += 3;
    }
    else if (timeState == TIME_SET_STATE_AM_PM)
    {
        // 00:00 AM
        
        dst[6] = ' ';
        dst[7] = ' ';
        return;
    }
    else if (timeState == TIME_SET_STATE_DAY)
    {
        DemoRun_DayLabel->fn->setVisible(DemoRun_DayLabel, LE_FALSE);
        return;
    }
    
    dst[pos] = '_';
}

CURRENT_DAY Time_Set_GetDay(void)
{
    return nDay;
}
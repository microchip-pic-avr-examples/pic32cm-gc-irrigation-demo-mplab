#include "disp_utility.h"

#include "app_time.h"

#include <stdio.h>

// Renders the current time to a specified character buffer
void Utility_RenderTimeString(current_time_t* t, char* dst)
{
    if (t->hours >= 12)
    {
        if (t->hours > 12)
        {
            t->hours -= 12;
        }

        sprintf(dst, "%d:%02d PM", t->hours, t->minutes);
    }
    else
    {
        if (t->hours == 0)
        {
            t->hours = 12;
        }
        sprintf(dst, "%d:%02d AM", t->hours, t->minutes);
    }
}

// Returns true if the touch button is a number
bool Utility_TouchButtonIsNumber(TOUCH_BUTTON button)
{
    if ((button == TOUCH_BUTTON_NO) || (button == TOUCH_BUTTON_YES) || 
            (button == TOUCH_BUTTON_INVALID))
    {
        return false;
    }
    return true;
}
    
// Returns the int value of the touch button
uint8_t Utility_TouchButtonToNumber(TOUCH_BUTTON button)
{
    uint8_t rtn = 0;
    if (Utility_TouchButtonIsNumber(button))
    {
        if (button == TOUCH_BUTTON_0)
        {
            rtn = 0;
        }
        else if ((button >= TOUCH_BUTTON_1) && (button <= TOUCH_BUTTON_9))
        {
            rtn = (button - TOUCH_BUTTON_1) + 1;
        }
    }
    
    return rtn;
}

#include "sprinkler_control.h"
#include "peripheral/port/plib_port.h"
#include "app_time.h"
#include "gfx/legato/generated/screen/le_gen_screen_DemoRun.h"
#include "disp_utility.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

enum EDIT_STATE {
    EDIT_STATE_HOURS = 0, EDIT_STATE_MINUTES, EDIT_STATE_AM_PM, EDIT_STATE_RUNTIME, EDIT_STATE_AUTO, EDIT_STATE_DONE
};

static SPRINKLER_SYSTEM_STATE sprinklerState = SPRINKLER_SYSTEM_STATE_OFF;
static SPRINKLER_VALVE_STATE sprinklerValveStates[NUM_SPRINKLERS];
static SPRINKLER_SYSTEM_STATE sys_state[NUM_SPRINKLERS];
static SPRINKLER_VALVE_ID editID = SPRINKLER_VALVE_NONE;
static current_time_t valve_onTime[NUM_SPRINKLERS];
static uint32_t valve_durations[NUM_SPRINKLERS];
static bool valve_scheduleEn[NUM_SPRINKLERS];
static uint32_t valve_lastRunTime[NUM_SPRINKLERS];

// Edit State machine elements
static enum EDIT_STATE editState = EDIT_STATE_HOURS;
static uint8_t editPos = 0;
static uint32_t last_blink = 0;
static bool shouldBlink = false;

// Redraw flags
static bool zone_redrawFlag[NUM_SPRINKLERS];

void Reset_Blink_Timing(void)
{
    last_blink = AppTime_runtimeGet();
    shouldBlink = false;
    zone_redrawFlag[editID] = true;
}

// Init the sprinkler parameters
void Sprinkler_Control_Init(void)
{
    valve_onTime[SPRINKLER_VALVE_1].hours = 0;
    valve_onTime[SPRINKLER_VALVE_1].minutes = 0;
    valve_onTime[SPRINKLER_VALVE_1].seconds = 0;
    valve_durations[SPRINKLER_VALVE_1] = 15;
    valve_scheduleEn[SPRINKLER_VALVE_1] = false;
    sprinklerValveStates[SPRINKLER_VALVE_1] = SPRINKLER_VALVE_STATE_CLOSED;
    sys_state[SPRINKLER_VALVE_1] = SPRINKLER_SYSTEM_STATE_OFF;
    
    valve_onTime[SPRINKLER_VALVE_2].hours = 0;
    valve_onTime[SPRINKLER_VALVE_2].minutes = 0;
    valve_onTime[SPRINKLER_VALVE_2].seconds = 0;
    valve_durations[SPRINKLER_VALVE_2] = 15;
    valve_scheduleEn[SPRINKLER_VALVE_2] = false;
    sprinklerValveStates[SPRINKLER_VALVE_2] = SPRINKLER_VALVE_STATE_CLOSED;
    sys_state[SPRINKLER_VALVE_2] = SPRINKLER_SYSTEM_STATE_OFF;
    
    valve_onTime[SPRINKLER_VALVE_3].hours = 0;
    valve_onTime[SPRINKLER_VALVE_3].minutes = 0;
    valve_onTime[SPRINKLER_VALVE_3].seconds = 0;
    valve_durations[SPRINKLER_VALVE_3] = 15;
    valve_scheduleEn[SPRINKLER_VALVE_3] = false;
    sprinklerValveStates[SPRINKLER_VALVE_3] = SPRINKLER_VALVE_STATE_CLOSED;
    sys_state[SPRINKLER_VALVE_3] = SPRINKLER_SYSTEM_STATE_OFF;
}

// Handle any system states and timer activities
void Sprinkler_Control_CheckTimers(void)
{
    current_time_t cTime;
    AppTime_clockGet(&cTime);
    for (uint8_t i = 0; i < NUM_SPRINKLERS; i++)
    {
        if ((valve_scheduleEn[i]) && (editID != i))
        {
            // Schedule Enabled
            if (sys_state[i] == SPRINKLER_SYSTEM_STATE_SCHEDULED)
            {
                if (AppTime_isEqualMinHour(&valve_onTime[i], &cTime))
                {
                    Sprinkler_Control_ZoneStateSet(i, SPRINKLER_SYSTEM_STATE_RUNNING);
                    valve_lastRunTime[i] = AppTime_runtimeGet();
                }
            }
            else if (sys_state[i] == SPRINKLER_SYSTEM_STATE_RUNNING)
            {
                if (AppTime_hasTimeElapsed(valve_lastRunTime[i], valve_durations[i]))
                {
                    // Time has elapsed, but we may need to wait to transition to the scheduled state
                    Sprinkler_Control_ZoneStateSet(i, SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT);
                }
            }
            else if (sys_state[i] == SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT)
            {
                if (!AppTime_isEqualMinHour(&valve_onTime[i], &cTime))
                {
                    Sprinkler_Control_ZoneStateSet(i, SPRINKLER_SYSTEM_STATE_SCHEDULED);
                }
            }
        }
    }
}

// Flags all elements to be redrawn on 1st draw
void Sprinkler_Control_OnShow(void)
{
    for (uint8_t i = 0; i < NUM_SPRINKLERS; i++)
    {
        zone_redrawFlag[i] = true;
    }
}

// Returns true if something is being edited
bool Sprinkler_Control_IsEditing(void)
{
    return (editID == SPRINKLER_VALVE_NONE) ? false : true;
}

// Call this function to start editing parameters
void Sprinkler_Control_StartEdit(SPRINKLER_VALVE_ID id)
{
    editID = id;
    
    // State machine parts
    editState = EDIT_STATE_HOURS;
    editPos = 0;
    zone_redrawFlag[editID] = true;
    shouldBlink = false;
    
    last_blink = AppTime_runtimeGet();
}

// Handles the state machine for editing the time parameters
void Sprinkler_Control_HandleKey_EditMode(TOUCH_BUTTON button)
{
    current_time_t* time_ptr;
    SPRINKLER_SYSTEM_STATE* state_ptr;
    
    if ((editID == SPRINKLER_VALVE_1) ||
        (editID == SPRINKLER_VALVE_2) ||
        (editID == SPRINKLER_VALVE_3))
    {
        time_ptr = &valve_onTime[editID];
        state_ptr = &sys_state[editID];
    }
    else
    {
        // Invalid?
        return;
    }
    
    if (button == TOUCH_BUTTON_YES)
    {
        Reset_Blink_Timing();
        if (editState >= EDIT_STATE_AUTO)
        {
            // Edit complete!
            Sprinkler_Control_EndEdit();
        }
        else
        {
            // Advance state
            editState++;
            editPos = 0;
        }
        return;
    }
    else if (button == TOUCH_BUTTON_NO)
    {
        if (editState != EDIT_STATE_HOURS)
        {
            editState--;
            editPos = 0;
            Reset_Blink_Timing();
        }
        else
        {
            Sprinkler_Control_EndEdit();
        }
        
        return;
    }
    
    switch (editState)
    {
    case EDIT_STATE_HOURS:
    {
        if (editPos == 0)
        {
            if (Utility_TouchButtonIsNumber(button))
            {
                uint8_t key = Utility_TouchButtonToNumber(button);
                if (key <= 1)
                {
                    time_ptr->hours = time_ptr->hours % 10 + (10 * key);
                    editPos++;
                    Reset_Blink_Timing();
                }
                else
                {
                    // Assume these are single digits (3 -> 03)
                    time_ptr->hours = key;
                    editPos = 1;
                    Reset_Blink_Timing();
                }
            }
        }
        else if (editPos == 1)
        {
            if (time_ptr->hours >= 10)
            {
                if (Utility_TouchButtonIsNumber(button))
                {
                    uint8_t key = Utility_TouchButtonToNumber(button);
                    
                    // Only 0, 1, 2 are valid in this case
                    if (key <= 2)
                    {
                        time_ptr->hours = time_ptr->hours - (time_ptr->hours % 10) + key;
                        editPos = 0;
                        Reset_Blink_Timing();
                    }
                    else
                    {
                        // Assume these are single digits (3 -> 03)
                        time_ptr->hours = key;
                        editPos = 0;
                        Reset_Blink_Timing();
                    }
                }
            }
            else
            {
                if (Utility_TouchButtonIsNumber(button))
                {
                    // All buttons are valid
                    uint8_t key = Utility_TouchButtonToNumber(button);
                    time_ptr->hours = time_ptr->hours - (time_ptr->hours % 10) + key;
                    editPos = 0;
                    
                }
            }
        }
        break;
    }
    case EDIT_STATE_MINUTES:
    {
        // Time in Minutes to Start (00 -> 59)
        if (editPos == 0)
        {
            
            if (Utility_TouchButtonIsNumber(button))
            {
                uint8_t key = Utility_TouchButtonToNumber(button);
                Reset_Blink_Timing();
                // 0 - 5
                if (key <= 5)
                {
                    time_ptr->minutes = (time_ptr->minutes % 10) + (key * 10u);
                    editPos++;
                }
                else
                {
                    // Treat these as single digits (e.g.: 5 -> 05)
                    editPos = 0;
                    time_ptr->minutes = key;
                }
            }
        }
        else if (editPos == 1)
        {
            // 0 - 9
            if (Utility_TouchButtonIsNumber(button))
            {
                uint8_t key = Utility_TouchButtonToNumber(button);
                Reset_Blink_Timing();
                time_ptr->minutes = time_ptr->minutes - (time_ptr->minutes % 10) + key;
                editPos = 0;
            }
        }
        break;
    }
    case EDIT_STATE_AM_PM:
    {
        // AM or PM?
        if (time_ptr->hours >= 12)
        {
            // PM -> AM
            time_ptr->hours -= 12;
            zone_redrawFlag[editID] = true;
            editPos = 0;
        }
        else
        {
            // AM -> PM
            time_ptr->hours += 12;
            zone_redrawFlag[editID] = true;
            editPos = 0;
        }
        break;
    }
    case EDIT_STATE_RUNTIME:
    {
        // Length of time to run for (seconds)
        if (editPos == 0)
        {
            // 0 - 9
            if (Utility_TouchButtonIsNumber(button))
            {
                uint8_t key = Utility_TouchButtonToNumber(button);
                valve_durations[editID] = (valve_durations[editID] % 10u) + (key * 10u);
                editPos++;
                Reset_Blink_Timing();
            }
        }
        else if (editPos == 1)
        {
            // 0 - 9
            if (Utility_TouchButtonIsNumber(button))
            {
                uint8_t key = Utility_TouchButtonToNumber(button);
                valve_durations[editID] = valve_durations[editID] - (valve_durations[editID] % 10u) + (key);
                editPos = 0;
                Reset_Blink_Timing();
            }
        }
        break;
    }
    case EDIT_STATE_AUTO:
    {
        // Enable / Disable Scheduling
        valve_scheduleEn[editID] = !valve_scheduleEn[editID];
        Reset_Blink_Timing();
        break;
    }
    }
}

// Returns true if a redraw is needed
bool Sprinkler_Control_EditParamsNeedRedraw(SPRINKLER_VALVE_ID id)
{
    if (editID == id)
    {
        // Force a redraw if a blink transition occurred
        if ((AppTime_hasTimeElapsed(last_blink, 1u) && (Sprinkler_Control_IsEditing())))
        {
            last_blink = AppTime_runtimeGet();
            shouldBlink = !shouldBlink;
            zone_redrawFlag[id] = false;
            return true;
        }
        
    }
    
    bool t = zone_redrawFlag[id];
    zone_redrawFlag[id] = false;
    return t;
}

// Call this function to complete editing
void Sprinkler_Control_EndEdit(void)
{
    if (valve_scheduleEn[editID])
    {
        // Set state to SCH
        Sprinkler_Control_ZoneStateSet(editID, SPRINKLER_SYSTEM_STATE_SCHEDULED);
    }
    else
    {
        // Set state to OFF
        Sprinkler_Control_ZoneStateSet(editID, SPRINKLER_SYSTEM_STATE_OFF);
    }
    
    zone_redrawFlag[editID] = true;
    editID = SPRINKLER_VALVE_NONE;
    editState = EDIT_STATE_HOURS;
    editPos = 0;
    shouldBlink = false;
    last_blink = AppTime_runtimeGet();
}

// Temp API to increment state
void Sprinkler_Control_IncrementState(void)
{
    if (sprinklerState != SPRINKLER_SYSTEM_STATE_TEST_ON)
    {
        sprinklerState++;
    }
    else
    {
        sprinklerState = SPRINKLER_SYSTEM_STATE_FAULT;
    }
}

// Sent the state of the sprinkler system
void Sprinkler_Control_StateSetGlobal(SPRINKLER_SYSTEM_STATE state)
{
    sprinklerState = state;
}

// Set a specific valve
void Sprinkler_Control_ValveStateSet(SPRINKLER_SYSTEM_STATE state, SPRINKLER_VALVE_ID valve)
{
    sys_state[valve] = state;
}
    
// Disables the zone test mode
void Sprinkler_Control_DisableZoneTest(SPRINKLER_VALVE_ID valve)
{
    if (sys_state[valve] == SPRINKLER_SYSTEM_STATE_TEST_ON)
    {
        if (valve_scheduleEn[valve])
        {
            Sprinkler_Control_ZoneStateSet(valve, SPRINKLER_SYSTEM_STATE_SCHEDULED);
        }
        else
        {
            Sprinkler_Control_ZoneStateSet(valve, SPRINKLER_SYSTEM_STATE_OFF);
        }
    }
}

// Get the state of a specific valve
SPRINKLER_SYSTEM_STATE Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_ID valve)
{
    if (valve == editID)
    {
        return SPRINKLER_SYSTEM_STATE_EDIT;
    }
    return sys_state[valve];
}

// Get the state of a specific valve
SPRINKLER_SYSTEM_STATE Sprinkler_Control_ZoneStateSet(SPRINKLER_VALVE_ID valve, SPRINKLER_SYSTEM_STATE state)
{
    sys_state[valve] = state;
    
    if ((sys_state[valve] == SPRINKLER_SYSTEM_STATE_RUNNING) || (sys_state[valve] == SPRINKLER_SYSTEM_STATE_TEST_ON))
    {
        Sprinkler_Control_ValveStateSetIO(valve, SPRINKLER_VALVE_STATE_OPEN);
    }
    else
    {
        Sprinkler_Control_ValveStateSetIO(valve, SPRINKLER_VALVE_STATE_CLOSED);
    }
}

// Returns true if a zone is scheduled
bool Sprinkler_Control_IsScheduled(SPRINKLER_VALVE_ID valve)
{
    return valve_scheduleEn[valve];
}

// Enables / disables a valve in scheduling
void Sprinkler_Control_SetScheduling(SPRINKLER_VALVE_ID valve, bool status)
{
    valve_scheduleEn[valve] = status;
    zone_redrawFlag[valve] = true;
}

// Returns the state of the current valve
SPRINKLER_VALVE_STATE Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_ID valve)
{
    SPRINKLER_VALVE_STATE valveState = SPRINKLER_VALVE_STATE_UNKNOWN;
    switch (valve)
    {
    case SPRINKLER_VALVE_1:
    {
        valveState = sprinklerValveStates[0];
        break;
    }
    case SPRINKLER_VALVE_2:
    {
        valveState = sprinklerValveStates[1];
        break;
    }
    case SPRINKLER_VALVE_3:
    {
        valveState = sprinklerValveStates[2];
        break;
    }
    }
    
    return valveState;
}

// Get the start time of a specific zone
void Sprinkler_Control_GetStartTime(SPRINKLER_VALVE_ID valve, current_time_t* ptr)
{
    if ((valve == SPRINKLER_VALVE_1) ||
        (valve == SPRINKLER_VALVE_2) ||
        (valve == SPRINKLER_VALVE_3))
    {
        ptr->hours = valve_onTime[valve].hours;
        ptr->minutes = valve_onTime[valve].minutes;
        ptr->seconds = valve_onTime[valve].seconds;
    }
    else
    {
        ptr->hours = 0;
        ptr->minutes = 0;
        ptr->seconds = 0;
    }
}

// Renders the start time being edited, with markers for edit position
void Sprinkler_Control_RenderStartTime(SPRINKLER_VALVE_ID valve, char* dst)
{
    current_time_t val;
    Sprinkler_Control_GetStartTime(valve, &val);
    
    if (val.hours >= 12)
    {
        if (val.hours > 12)
        {
            val.hours -= 12;
        }

        sprintf(dst, "%02d:%02d PM", val.hours, val.minutes);
    }
    else
    {
        if (val.hours == 0)
        {
            val.hours = 12;
        }
        sprintf(dst, "%02d:%02d AM", val.hours, val.minutes);
    }
    
    // Not being edited
    if (editID != valve)
    {
        return;
    }
        
    // Blink not active
    if (!shouldBlink)
    {
        return;
    }
    
    if ((editState == EDIT_STATE_HOURS) || (editState == EDIT_STATE_MINUTES))
    {
        // We need to add an "_" where the edit is
        uint8_t index = 0;
        while (dst[index] != ':')
        {
            index++;
        }
        
        if (editState == EDIT_STATE_HOURS)
        {
            // Shift back
            index = index + (editPos) - 2;
        }
        else
        {
            // Shift forward
            index = index + editPos + 1;
        }
        
        dst[index] = '_';
    }
    else if (editState == EDIT_STATE_AM_PM)
    {
        // Add a "<" at the end
        
        uint8_t index = 0;
        while (dst[index] != '\0')
        {
            index++;
        }
        dst[index] = '<';
        index++;
        dst[index] = '\0';
    }
}

// Renders the runtime of a specific valve, with edit position markers, if relevant
void Sprinkler_Control_RenderRunTime(SPRINKLER_VALVE_ID valve, char* dst)
{
    sprintf(dst, "%02d s", valve_durations[valve]);
    
    // Not being edited
    if ((editID != valve) || (editState != EDIT_STATE_RUNTIME))
    {
        return;
    }
        
    // Blink not active
    if (!shouldBlink)
    {
        return;
    }
    
    dst[editPos] = '_';
}

// Renders the auto status of a specific valve, with edit position markers, if relevant
void Sprinkler_Control_RenderAuto(SPRINKLER_VALVE_ID valve, char* dst)
{
    int offset = 0;
    
    // Not being edited or blink inactive
    if ((editID != valve) || (editState != EDIT_STATE_AUTO) || (!shouldBlink))
    {
        if (valve_scheduleEn[valve])
        {
            offset = sprintf(dst, "Yes");
        }
        else
        {
            offset = sprintf(dst, "No");
        }
        return;
    }

    if (valve_scheduleEn[valve])
    {
        offset = sprintf(dst, ">Yes<");
    }
    else
    {
        offset = sprintf(dst, ">No<");
    }
}

// Toggle the state of the specified valve
void Sprinkler_Control_ValveStateToggle(SPRINKLER_VALVE_ID valve)
{
    uint8_t id = (uint8_t) valve;
    
    if (sprinklerValveStates[id] == SPRINKLER_VALVE_STATE_CLOSED)
    {
        sprinklerValveStates[id] = SPRINKLER_VALVE_STATE_OPEN;
    }
    else
    {
        sprinklerValveStates[id] = SPRINKLER_VALVE_STATE_CLOSED;
    }
    
    if (sprinklerValveStates[id] == SPRINKLER_VALVE_STATE_OPEN)
    {
        if (valve == SPRINKLER_VALVE_1)
        {
            VALVE1_DRV_Set();
        }
        else if (valve == SPRINKLER_VALVE_2)
        {
            VALVE2_DRV_Set();
        }
        else if (valve == SPRINKLER_VALVE_3)
        {
            VALVE3_DRV_Set();
        }
    }
    else
    {
        if (valve == SPRINKLER_VALVE_1)
        {
            VALVE1_DRV_Clear();
        }
        else if (valve == SPRINKLER_VALVE_2)
        {
            VALVE2_DRV_Clear();
        }
        else if (valve == SPRINKLER_VALVE_3)
        {
            VALVE3_DRV_Clear();
        }
    }
}

// Set the state of a valve
void Sprinkler_Control_ValveStateSetIO(SPRINKLER_VALVE_ID valve, SPRINKLER_VALVE_STATE state)
{
    sprinklerValveStates[(uint8_t) valve] = state;
    
    if (sprinklerValveStates[(uint8_t) valve] == SPRINKLER_VALVE_STATE_OPEN)
    {
        if (valve == SPRINKLER_VALVE_1)
        {
            VALVE1_DRV_Set();
        }
        else if (valve == SPRINKLER_VALVE_2)
        {
            VALVE2_DRV_Set();
        }
        else if (valve == SPRINKLER_VALVE_3)
        {
            VALVE3_DRV_Set();
        }
    }
    else
    {
        if (valve == SPRINKLER_VALVE_1)
        {
            VALVE1_DRV_Clear();
        }
        else if (valve == SPRINKLER_VALVE_2)
        {
            VALVE2_DRV_Clear();
        }
        else if (valve == SPRINKLER_VALVE_3)
        {
            VALVE3_DRV_Clear();
        }
    }
    
    
}

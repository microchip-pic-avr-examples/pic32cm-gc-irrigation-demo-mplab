/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stdio.h>

#include "app.h"
#include "gfx/legato/generated/le_gen_scheme.h"
#include "gfx/legato/generated/le_gen_init.h"
#include "peripheral/adc/plib_adc.h"
#include "definitions.h"
#include "app_time.h"
#include "config/default/peripheral/wdt/plib_wdt.h"
#include "screensaver.h"
#include "touch_management.h"
#include "RNWF02.h"
#include "sprinkler_control.h"
#include "disp_utility.h"
#include "time_set.h"
#include "analog.h"

// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APP_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APP_DATA appData;

/*******************************************************************************
  Function:
    void APP_Initialize ( void )

  Remarks:
    See prototype in app.h.
 */

void APP_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    appData.state = APP_STATE_INIT;
}

enum BRIGHTNESS_ADJ_STATE {
    BRIGHTNESS_STABLE = 0, BRIGHTNESS_UP, BRIGHTNESS_DOWN
};

// XX:XX AM
#define MAX_STR_SIZE 16
#define CALIBRATE_HOLD_TIME 6u
#define CALIBRATION_MSG_TIME 5u

// System Time
static leFixedString timeStrStatic;
static leChar timeStrBuffer[MAX_STR_SIZE] = { 0 };
static char workingCharBuffer[MAX_STR_SIZE] = { 0 };

// Zone 1
static leFixedString zone1_startTimeStr, zone1_runtimeStr, zone1_autoStr;
static leChar zone1_startStrBuffer[MAX_STR_SIZE] = { 0 };
static leChar zone1_runtimeStrBuffer[MAX_STR_SIZE] = { 0 };
static leChar zone1_autoStrBuffer[MAX_STR_SIZE] = { 0 };

// Zone 2
static leFixedString zone2_startTimeStr, zone2_runtimeStr, zone2_autoStr;
static leChar zone2_startStrBuffer[MAX_STR_SIZE] = { 0 };
static leChar zone2_runtimeStrBuffer[MAX_STR_SIZE] = { 0 };
static leChar zone2_autoStrBuffer[MAX_STR_SIZE] = { 0 };

// Zone 3
static leFixedString zone3_startTimeStr, zone3_runtimeStr, zone3_autoStr;
static leChar zone3_startStrBuffer[MAX_STR_SIZE] = { 0 };
static leChar zone3_runtimeStrBuffer[MAX_STR_SIZE] = { 0 };
static leChar zone3_autoStrBuffer[MAX_STR_SIZE] = { 0 };

static volatile bool timeUpdate = false;
static volatile enum BRIGHTNESS_ADJ_STATE brightnessAdjState = BRIGHTNESS_STABLE;
static uint32_t lastTime_update = 0;
static volatile CURRENT_DAY lastDay = CURRENT_DAY_SUNDAY;
static volatile uint32_t SW0_press_startTime = 0;
static volatile uint32_t calibration_msg_startTime = 0;

//static SPRINKLER_SYSTEM_STATE lastSprinklerState = SPRINKLER_SYSTEM_STATE_OFF;
static SPRINKLER_SYSTEM_STATE lastState_zone[NUM_SPRINKLERS];
static SPRINKLER_VALVE_STATE lastState_valve1 = SPRINKLER_VALVE_STATE_CLOSED;
static SPRINKLER_VALVE_STATE lastState_valve2 = SPRINKLER_VALVE_STATE_CLOSED;
static SPRINKLER_VALVE_STATE lastState_valve3 = SPRINKLER_VALVE_STATE_CLOSED;
static bool wasEditing = false;

void App_onTick(RTC_TIMER16_INT_MASK intCause, uintptr_t ctx)
{
    AppTime_onTick();
}

// Called by SW0/EIC8 Falling Edge (EIC)
void App_onSW0Pressed(uintptr_t ctx)
{
    Screensaver_resetTimer();
    
    if (SW0_Get() == 0)
    {
        // Pressed
        if (brightnessAdjState == BRIGHTNESS_STABLE)
        {
            SW0_press_startTime = AppTime_runtimeGet();
            brightnessAdjState = BRIGHTNESS_UP;
            TCC1_Timer16bitCounterSet(0);
            TCC1_TimerStart();
        }
    }
    else
    {
        if (brightnessAdjState == BRIGHTNESS_UP)
        {
            brightnessAdjState = BRIGHTNESS_STABLE;
            TCC1_TimerStop();
        }
    }
    LED0_Toggle();
}

// Called by SW1 Falling Edge (EIC)
void App_onSW1Pressed(uintptr_t ctx)
{
    Screensaver_resetTimer();
    if (SW1_Get() == 0)
    {
        if (brightnessAdjState == BRIGHTNESS_STABLE)
        {
            brightnessAdjState = BRIGHTNESS_DOWN;
            TCC1_Timer16bitCounterSet(0);
            TCC1_TimerStart();
        }
    }
    else
    {
        if (brightnessAdjState == BRIGHTNESS_DOWN)
        {
            brightnessAdjState = BRIGHTNESS_STABLE;
            TCC1_TimerStop();
        }
    }
    LED1_Toggle();
}

#define PWM_STEP 25
#define MIN_BRIGHTNESS 100

// Called by TCC1 to adjust brightness
void App_adjustBrightness(uint32_t status, uintptr_t ctx)
{
    uint32_t duty = TCC3_REGS->TCC_CCBUF[0];
    
    if (brightnessAdjState == BRIGHTNESS_UP)
    {
        duty += PWM_STEP;
        if (duty > TCC3_PWM16bitPeriodGet())
        {
            duty = TCC3_PWM16bitPeriodGet();
        }
    }
    else if (brightnessAdjState == BRIGHTNESS_DOWN)
    {
        // Prevent underflows
        if ((PWM_STEP < duty) && ((duty - PWM_STEP) >= MIN_BRIGHTNESS))
        {
            duty -= PWM_STEP;
        }
        else
        {
            duty = MIN_BRIGHTNESS;
        }
    }
    
    TCC3_PWM16bitDutySet(TCC3_CHANNEL0, duty);
}

#define ACTIVITY_TIME 50
static volatile int activityLED = 0;

// Called by TCC3 to poll for touch
void App_pollTouch(uint32_t status, uintptr_t ctx)
{
    // Returns true if activity occurred
    if (Touch_Manager_RunTouch())
    {
        activityLED = ACTIVITY_TIME;
    }
    
    if (activityLED > 0)
    {
        activityLED--;
        KEYPAD_G_Clear();
    }
    else
    {
        KEYPAD_G_Set();
    }
}

void App_UpdateTime(void) // Call this function to update the clock displayed, if needed
{
    // Ensure we're updating the screen 
    if (Time_Set_RedrawNeeded())
    {
        if (!wasEditing)
        {
            DemoRun_TimeSetLabel->fn->setVisible(DemoRun_TimeSetLabel, LE_TRUE);
            wasEditing = true;
        }
        
        CURRENT_DAY day = Time_Set_GetDay();
        
        switch (day)
        {
        case CURRENT_DAY_SUNDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Sunday);
            break;
        }
        case CURRENT_DAY_MONDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Monday);
            break;
        }
        case CURRENT_DAY_TUESDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Tuesday);
            break;
        }
        case CURRENT_DAY_WEDNESDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Wednesday);
            break;
        }
        case CURRENT_DAY_THURSDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Thursday);
            break;
        }
        case CURRENT_DAY_FRIDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Friday);
            break;
        }
        case CURRENT_DAY_SATURDAY:
        {
            DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Saturday);
            break;
        }
        }
        
        Time_Set_RenderString(workingCharBuffer);
        
        if (timeStrStatic.fn->setFromCStr(&timeStrStatic, workingCharBuffer) == LE_SUCCESS)
        {
            if (DemoRun_timeLabel->fn->setString(DemoRun_timeLabel, (leString*) &timeStrStatic) != LE_SUCCESS)
            {
//                printf("Failed to update time string\r\n");
            }
        }
        
        lastTime_update = 0;
    }
    else if (((AppTime_hasTimeElapsed(lastTime_update, SECONDS_PER_MIN)) || (AppTime_MustRedraw())) && (!Time_Set_IsEditing()))
    {
//        printf("time\r\n");
        // Set Day
        
        CURRENT_DAY day = AppTime_DayGet();
        
        if ((lastDay != day) || (AppTime_MustRedraw()))
        {
            lastDay = day;
            switch (lastDay)
            {
            case CURRENT_DAY_SUNDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Sunday);
                break;
            }
            case CURRENT_DAY_MONDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Monday);
                break;
            }
            case CURRENT_DAY_TUESDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Tuesday);
                break;
            }
            case CURRENT_DAY_WEDNESDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Wednesday);
                break;
            }
            case CURRENT_DAY_THURSDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Thursday);
                break;
            }
            case CURRENT_DAY_FRIDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Friday);
                break;
            }
            case CURRENT_DAY_SATURDAY:
            {
                DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*) &string_Saturday);
                break;
            }
            }
        }
        
        
        if ((wasEditing) || (AppTime_MustRedraw()))
        {
            DemoRun_TimeSetLabel->fn->setVisible(DemoRun_TimeSetLabel, LE_FALSE);
            wasEditing = false;
        }
        
        AppTime_ClearRedraw();
        
        lastTime_update = AppTime_runtimeGet();
        
        current_time_t current_time;
        AppTime_clockGet(&current_time);
        
        // Render current time
        Utility_RenderTimeString(&current_time, workingCharBuffer);

        if (timeStrStatic.fn->setFromCStr(&timeStrStatic, workingCharBuffer) == LE_SUCCESS)
        {
            if (DemoRun_timeLabel->fn->setString(DemoRun_timeLabel, (leString*) &timeStrStatic) != LE_SUCCESS)
            {
                printf("Failed to update time string\r\n");
            }
        }
        
    }
}

static RNWF02_STATUS lastNetworkState = RNWF02_STATUS_INVALID;

void App_UpdateWifiStatus(void) // Call this function to update the Networking Icon, if needed
{
    // Check to see if the network changed
    if (lastNetworkState != RNWF02_StatusGet())
    {
        lastNetworkState = RNWF02_StatusGet();
        switch (lastNetworkState)
        {
        case RNWF02_STATUS_WIFI_ERR:
        case RNWF02_STATUS_WIFI_CONNECTING:
        case RNWF02_STATUS_INIT:
        {
            DemoRun_WifiStatus->fn->setImage(DemoRun_WifiStatus, (leImage*) &WifiOffline);
            break;
        }
        case RNWF02_STATUS_MQTT_ERR:
        case RNWF02_STATUS_MQTT_CONNECTING:
        case RNWF02_STATUS_WIFI_CONNECTED:
        {
            DemoRun_WifiStatus->fn->setImage(DemoRun_WifiStatus, (leImage*) &WifiReady);
            break;
        }
        case RNWF02_STATUS_MQTT_SUBSCRIBE:
        case RNWF02_STATUS_MQTT_READY:
        {
            DemoRun_WifiStatus->fn->setImage(DemoRun_WifiStatus, (leImage*) &WifiConnected);
            break;
        }
        case RNWF02_STATUS_INIT_FAILED:
        case RNWF02_STATUS_INVALID:
        {
            DemoRun_WifiStatus->fn->setImage(DemoRun_WifiStatus, (leImage*) &WifiError);
            break;
        }
        default:
        {
            // ??? 
            DemoRun_WifiStatus->fn->setImage(DemoRun_WifiStatus, (leImage*) &WifiError);
        }        
        }
    }
}

static bool adcRan = false;

#define SIGNAL_MAX 0x0FFFu
#define SIGNAL_MARGIN 10u

void App_OnADC(ADC_CORE_INT type, uintptr_t context)
{
    Analog_LoadResults();
}

void App_UpdateZoneStatus(void)
{
    if (lastState_zone[SPRINKLER_VALVE_1] != Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_1))
    {
        lastState_zone[SPRINKLER_VALVE_1] = Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_1);
        
        switch (lastState_zone[SPRINKLER_VALVE_1])
        {
        case SPRINKLER_SYSTEM_STATE_OFF:
        {
            DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_Off);
            DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerOff);
            DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerOff);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_EDIT:
        {
            DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_Set);
            DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerEdit);
            DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerEdit);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_SCHEDULED:
        case SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT:
        case SPRINKLER_SYSTEM_STATE_RUNNING:
        {
            if (Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_1) == SPRINKLER_VALVE_STATE_OPEN)
            {
                // Open
                DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_On);
                DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerOn);
                DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerOn);
            }
            else if (Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_1) == SPRINKLER_VALVE_STATE_CLOSED)
            {
                // Closed
                DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_Sch);
                DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerStdby);
                DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerStdby);
            }
            else
            {
                // Error
                DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_Err);
                DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerError);
                DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerError);
            }
            break;
        }
        case SPRINKLER_SYSTEM_STATE_TEST_ON:
        {
            // Test or Manual
            DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_ManualState);
            DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerOn);
            DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerOn);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_UNKNOWN:
        default:
        {
            // How did we get here?
            DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_Err);
            DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerError);
            DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerError);
        }
        }
    }
    else if (lastState_zone[SPRINKLER_VALVE_2] != Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_2))
    {
        lastState_zone[SPRINKLER_VALVE_2] = Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_2);
        
        switch (lastState_zone[SPRINKLER_VALVE_2])
        {
        case SPRINKLER_SYSTEM_STATE_OFF:
        {
            DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_Off);
            DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerOff);
            DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerOff);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_EDIT:
        {
            DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_Set);
            DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerEdit);
            DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerEdit);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_SCHEDULED:
        case SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT:
        case SPRINKLER_SYSTEM_STATE_RUNNING:
        {
            if (Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_2) == SPRINKLER_VALVE_STATE_OPEN)
            {
                // Open
                DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_On);
                DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerOn);
                DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerOn);
            }
            else if (Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_2) == SPRINKLER_VALVE_STATE_CLOSED)
            {
                // Closed
                DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_Sch);
                DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerStdby);
                DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerStdby);
            }
            else
            {
                // Error
                DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_Err);
                DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerError);
                DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerError);
            }
            break;
        }
        case SPRINKLER_SYSTEM_STATE_TEST_ON:
        {
            // Test or Manual
            DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_ManualState);
            DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerOn);
            DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerOn);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_UNKNOWN:
        default:
        {
            // How did we get here?
            DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_Err);
            DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerError);
            DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerError);
        }
        }
    }
    else if (lastState_zone[SPRINKLER_VALVE_3] != Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_3))
    {
        lastState_zone[SPRINKLER_VALVE_3] = Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_3);
        
        switch (lastState_zone[SPRINKLER_VALVE_3])
        {
        case SPRINKLER_SYSTEM_STATE_OFF:
        {
            DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_Off);
            DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerOff);
            DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerOff);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_EDIT:
        {
            DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_Set);
            DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerEdit);
            DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerEdit);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_SCHEDULED:
        case SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT:
        case SPRINKLER_SYSTEM_STATE_RUNNING:
        {
            if (Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_3) == SPRINKLER_VALVE_STATE_OPEN)
            {
                // Open
                DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_On);
                DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerOn);
                DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerOn);
            }
            else if (Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_3) == SPRINKLER_VALVE_STATE_CLOSED)
            {
                // Closed
                DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_Sch);
                DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerStdby);
                DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerStdby);
            }
            else
            {
                // Error
                DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_Err);
                DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerError);
                DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerError);
            }
            break;
        }
        case SPRINKLER_SYSTEM_STATE_TEST_ON:
        {
            // Test or Manual
            DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_ManualState);
            DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerOn);
            DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerOn);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_UNKNOWN:
        default:
        {
            // How did we get here?
            DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_Err);
            DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerError);
            DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerError);
        }
        }
    }

}

void DemoRun_OnHide(void)
{
    // Called when the screen is hidden
}

void DemoRun_OnShow(void)
{
    // Init the strings
    leFixedString_Constructor(&timeStrStatic, timeStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone1_startTimeStr, zone1_startStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone1_runtimeStr, zone1_runtimeStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone1_autoStr, zone1_autoStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone2_startTimeStr, zone2_startStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone2_runtimeStr, zone2_runtimeStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone2_autoStr, zone2_autoStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone3_startTimeStr, zone3_startStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone3_runtimeStr, zone3_runtimeStrBuffer, MAX_STR_SIZE);
    leFixedString_Constructor(&zone3_autoStr, zone3_autoStrBuffer, MAX_STR_SIZE);
    
    // Setup the Font Maps
    timeStrStatic.fn->setFont(&timeStrStatic, (leFont*) &TimeFont);
    zone1_startTimeStr.fn->setFont(&zone1_startTimeStr, (leFont*) &TimeFont);
    zone1_runtimeStr.fn->setFont(&zone1_runtimeStr, (leFont*) &TimeFont);
    zone1_autoStr.fn->setFont(&zone1_autoStr, (leFont*) &TimeFont);
    zone2_startTimeStr.fn->setFont(&zone2_startTimeStr, (leFont*) &TimeFont);
    zone2_runtimeStr.fn->setFont(&zone2_runtimeStr, (leFont*) &TimeFont);
    zone2_autoStr.fn->setFont(&zone2_autoStr, (leFont*) &TimeFont);
    zone3_startTimeStr.fn->setFont(&zone3_startTimeStr, (leFont*) &TimeFont);
    zone3_runtimeStr.fn->setFont(&zone3_runtimeStr, (leFont*) &TimeFont);
    zone3_autoStr.fn->setFont(&zone3_autoStr, (leFont*) &TimeFont);

    // Init place holder string
    for (uint8_t i = 0; i < MAX_STR_SIZE; i++)
    {
        workingCharBuffer[i] = '\0';
    }
    
    // Request redraw
    lastState_valve1 = SPRINKLER_VALVE_STATE_UNKNOWN;
    lastState_valve2 = SPRINKLER_VALVE_STATE_UNKNOWN;
    lastState_valve3 = SPRINKLER_VALVE_STATE_UNKNOWN;
    lastNetworkState = RNWF02_STATUS_INIT;
    lastState_zone[SPRINKLER_VALVE_1] = SPRINKLER_SYSTEM_STATE_UNKNOWN;
    lastState_zone[SPRINKLER_VALVE_2] = SPRINKLER_SYSTEM_STATE_UNKNOWN;
    lastState_zone[SPRINKLER_VALVE_3] = SPRINKLER_SYSTEM_STATE_UNKNOWN;
    lastTime_update = 0;
    
    // Request redraws of all UI elements
    Sprinkler_Control_OnShow();
}

// Screen Update
void Screensaver_OnUpdate(void)
{
    WDT_Clear();
    
    if (!Screensaver_isActive())
    {
        printf("Switching to demo run\r\n");
        legato_showScreen(screenID_DemoRun);
    }
    else
    {
        Screensaver_update();
    }
}

// Screen Update
void DemoRun_OnUpdate(void)
{    
    WDT_Clear();
    
    // Do we need to transition to screensaver mode?
    if (Screensaver_isActive())
    {
        printf("Switching to screensaver\r\n");
        legato_showScreen(screenID_Screensaver);
    }
    else
    {
        // Call this function to update the displayed items
        App_UpdateTime();
        App_UpdateWifiStatus();
        
        if (Sprinkler_Control_EditParamsNeedRedraw(SPRINKLER_VALVE_1))
        {
            // Start Time
            Sprinkler_Control_RenderStartTime(SPRINKLER_VALVE_1, workingCharBuffer);
            if (timeStrStatic.fn->setFromCStr(&zone1_startTimeStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone1_StartTimeLabel->fn->setString(DemoRun_Zone1_StartTimeLabel, (leString*) &zone1_startTimeStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }

            // Runtime / Duration
            Sprinkler_Control_RenderRunTime(SPRINKLER_VALVE_1, workingCharBuffer);
            if (zone1_runtimeStr.fn->setFromCStr(&zone1_runtimeStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone1_RuntimeLabel->fn->setString(DemoRun_Zone1_RuntimeLabel, (leString*) &zone1_runtimeStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }
            
            // Auto
            Sprinkler_Control_RenderAuto(SPRINKLER_VALVE_1, workingCharBuffer);
            if (zone1_autoStr.fn->setFromCStr(&zone1_autoStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone1_RunStatusLabel->fn->setString(DemoRun_Zone1_RunStatusLabel, (leString*) &zone1_autoStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }
        }
        
        if (Sprinkler_Control_EditParamsNeedRedraw(SPRINKLER_VALVE_2))
        {
            // Start Time
            Sprinkler_Control_RenderStartTime(SPRINKLER_VALVE_2, workingCharBuffer);
            if (timeStrStatic.fn->setFromCStr(&zone2_startTimeStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone2_StartTimeLabel->fn->setString(DemoRun_Zone2_StartTimeLabel, (leString*) &zone2_startTimeStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }

            // Runtime / Duration
            Sprinkler_Control_RenderRunTime(SPRINKLER_VALVE_2, workingCharBuffer);
            if (zone2_runtimeStr.fn->setFromCStr(&zone2_runtimeStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone2_RuntimeLabel->fn->setString(DemoRun_Zone2_RuntimeLabel, (leString*) &zone2_runtimeStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }
            
            // Auto
            Sprinkler_Control_RenderAuto(SPRINKLER_VALVE_2, workingCharBuffer);
            if (zone2_autoStr.fn->setFromCStr(&zone2_autoStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone2_RunStatusLabel->fn->setString(DemoRun_Zone2_RunStatusLabel, (leString*) &zone2_autoStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }
        }
        
        if (Sprinkler_Control_EditParamsNeedRedraw(SPRINKLER_VALVE_3))
        {
            // Start Time
            Sprinkler_Control_RenderStartTime(SPRINKLER_VALVE_3, workingCharBuffer);
            if (timeStrStatic.fn->setFromCStr(&zone3_startTimeStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone3_StartTimeLabel->fn->setString(DemoRun_Zone3_StartTimeLabel, (leString*) &zone3_startTimeStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }

            // Runtime / Duration
            Sprinkler_Control_RenderRunTime(SPRINKLER_VALVE_3, workingCharBuffer);
            if (zone3_runtimeStr.fn->setFromCStr(&zone3_runtimeStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone3_RuntimeLabel->fn->setString(DemoRun_Zone3_RuntimeLabel, (leString*) &zone3_runtimeStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }
            
            // Auto
            Sprinkler_Control_RenderAuto(SPRINKLER_VALVE_3, workingCharBuffer);
            if (zone3_autoStr.fn->setFromCStr(&zone3_autoStr, workingCharBuffer) == LE_SUCCESS)
            {
                if (DemoRun_Zone3_RunStatusLabel->fn->setString(DemoRun_Zone3_RunStatusLabel, (leString*) &zone3_autoStr) != LE_SUCCESS)
                {
//                    printf("Failed to update time string\r\n");
                }
            }
        }
        
        // Update zone status after servicing edit loop
        App_UpdateZoneStatus();
        
        // Check to see if we need to show the brightness calibration label
        if ((brightnessAdjState == BRIGHTNESS_UP) && 
            (AppTime_hasTimeElapsed(SW0_press_startTime, CALIBRATE_HOLD_TIME)))
        {
            calibration_msg_startTime = AppTime_runtimeGet();
            if (DemoRun_TouchCalLabel->fn->getVisible(DemoRun_TouchCalLabel) == LE_FALSE)
            {
                Touch_Manager_Recalibrate();
            }
            
            DemoRun_TouchCalLabel->fn->setVisible(DemoRun_TouchCalLabel, LE_TRUE);
        }
        
        if ((AppTime_hasTimeElapsed(calibration_msg_startTime, CALIBRATION_MSG_TIME)) && 
                (DemoRun_TouchCalLabel->fn->getVisible(DemoRun_TouchCalLabel) == LE_TRUE))
        {
            DemoRun_TouchCalLabel->fn->setVisible(DemoRun_TouchCalLabel, LE_FALSE);
        }

    }
}

void APP_Tasks ( void )
{
    /* Check the application's current state. */
    switch ( appData.state )
    {
        /* Application's initial state. */
        case APP_STATE_INIT:
        {
            if (!legato_isChangingScreens())
            {
                // Init Networking
                RNWF02_Init();
                
                /// Enable WDT
                WDT_Enable();

                legato_showScreen(screenID_DemoRun);
                Screensaver_resetTimer();
                
                appData.state = APP_STATE_SERVICE_TASKS;
           
            }
            break;
        }
        case APP_STATE_SERVICE_TASKS:
        {
            break;
        }
        case APP_STATE_DEMO_TASKS:
        {
            break;
        }
        default:
        {
            /* TODO: Handle error in application's state machine. */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */

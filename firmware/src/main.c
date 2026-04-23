/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"
#include "gfx/interface/drv_gfx_disp_intf.h"
#include "config/default/peripheral/wdt/plib_wdt.h"
#include "peripheral/ram/plib_ram.h"
#include "screensaver.h"
#include "touch_management.h"
#include "RNWF02.h"
#include "sprinkler_control.h"
#include "app_time.h"
#include "time_set.h"
#include "analog.h"

int main ( void )
{
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    
    Sprinkler_Control_Init();
    Touch_Manager_Init();
    AppTime_Init();
    Analog_Init();
    
    ADC_CORE0CallbackRegister(&App_OnADC, 0);
    RTC_Timer16CallbackRegister(&App_onTick, 0);
    
    // Init Free-Running Timers
    SYSTICK_TimerStart();    
    TCC0_TimerStart();  // SYS_TIME Service    
    TCC3_PWMStart();    // PWM Dimming
    TCC6_TimerStart();  // Touch Timer 
    RTC_Timer16Start(); // Start the RTC
        
    // Init Brightness Adjust Callback
    TCC1_TimerCallbackRegister(&App_adjustBrightness, 0);
    
    // Callback for Touch Polling
    TCC6_TimerCallbackRegister(&App_pollTouch, 0);
    
    // SW0 Callback
    EIC_CallbackRegister(EIC_PIN_8, &App_onSW0Pressed, 0);
    
    // SW1 Callback
    EIC_CallbackRegister(EIC_PIN_12, App_onSW1Pressed, 0);
    
    touch_queue_item_t touch_event;
    
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
        
        // Process networking tasks
        RNWF02_Tasks();
        
        // Process any sprinkler timing tasks
        Sprinkler_Control_CheckTimers();
        
        // Process pending touch events
        while (Touch_Manager_PendingEventCount() > 0)
        {
            Screensaver_resetTimer();
            
            Touch_Manager_GetEvent(&touch_event);
            
            if (touch_event.type == TOUCH_EVENT_INACTIVE)
            {
                // Adds too many events to the MQTT log, removed
//                RNWF02_QueueButtonRelease();
            }
            else
            {
                switch (legato_getCurrentScreen())
                {
                    case screenID_Boot:
                    {
                        break;
                    }
                    case screenID_Screensaver:
                    {
                        break;
                    }
                    case screenID_DemoRun:
                    {
                        RNWF02_QueueButtonPress(touch_event.button);
                        if (Sprinkler_Control_IsEditing())
                        {
                            // Editing values
                            Sprinkler_Control_HandleKey_EditMode(touch_event.button);
                        }
                        else if (Time_Set_IsEditing())
                        {
                            // Setting Time
                            Time_Set_HandleButton(touch_event.button);
                        }
                        else
                        {
                            switch (touch_event.button)
                            {   
                                case TOUCH_BUTTON_1:
                                {
                                    if (Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_1) == SPRINKLER_SYSTEM_STATE_TEST_ON)
                                    {
                                        Sprinkler_Control_DisableZoneTest(SPRINKLER_VALVE_1);
                                    }
                                    else if (!SW0_Get())
                                    {
                                        Sprinkler_Control_ZoneStateSet(SPRINKLER_VALVE_1, SPRINKLER_SYSTEM_STATE_TEST_ON);
                                    }
                                    else
                                    {
                                        Sprinkler_Control_StartEdit(SPRINKLER_VALVE_1);
                                    }
                                    break;
                                }
                                case TOUCH_BUTTON_2:
                                {
                                    if (Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_2) == SPRINKLER_SYSTEM_STATE_TEST_ON)
                                    {
                                        Sprinkler_Control_DisableZoneTest(SPRINKLER_VALVE_2);
                                    }
                                    else if (!SW0_Get())
                                    {
                                        Sprinkler_Control_ZoneStateSet(SPRINKLER_VALVE_2, SPRINKLER_SYSTEM_STATE_TEST_ON);
                                    }
                                    else
                                    {
                                        Sprinkler_Control_StartEdit(SPRINKLER_VALVE_2);
                                    }
                                    break;
                                }
                                case TOUCH_BUTTON_3:
                                {
                                    if (Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_3) == SPRINKLER_SYSTEM_STATE_TEST_ON)
                                    {
                                        Sprinkler_Control_DisableZoneTest(SPRINKLER_VALVE_3);
                                    }
                                    else if (!SW0_Get())
                                    {
                                        Sprinkler_Control_ZoneStateSet(SPRINKLER_VALVE_3, SPRINKLER_SYSTEM_STATE_TEST_ON);
                                    }
                                    else
                                    {
                                        Sprinkler_Control_StartEdit(SPRINKLER_VALVE_3);
                                    }
                                    break;
                                }
                                case TOUCH_BUTTON_NO:
                                {
                                    // Time set
                                    if (!SW0_Get())
                                    {
                                        Time_Set_StartEdit();
                                    }
                                    
                                    break;
                                }
                                default:
                                {
                                    // Ignore these button presses
                                }
                            }

                        }
                        break;
                    }
                }
            }
        }
        
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/


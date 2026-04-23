/*******************************************************************************
* Copyright (C)  Microchip Technology Inc. and its subsidiaries.
*
* Subject to your compliance with these terms, you may use Microchip software
* and any derivatives exclusively with Microchip products. It is your
* responsibility to comply with third party license terms applicable to your
* use of third party software (including open source software) that may
* accompany Microchip software.
*
* THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
* EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
* WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
* PARTICULAR PURPOSE.
*
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
* INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
* WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
* BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
* FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
* ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
* THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/

#ifndef SPRINKLER_CONTROL_H
#define	SPRINKLER_CONTROL_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
#include <stdint.h>
#include <stdbool.h>

#include "touch_management.h"
#include "app_time.h"
    
    typedef enum {
        SPRINKLER_SYSTEM_STATE_FAULT = -1, SPRINKLER_SYSTEM_STATE_UNKNOWN, SPRINKLER_SYSTEM_STATE_OFF,
        SPRINKLER_SYSTEM_STATE_SCHEDULED, SPRINKLER_SYSTEM_STATE_RUNNING, SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT, SPRINKLER_SYSTEM_STATE_TEST_ON, SPRINKLER_SYSTEM_STATE_EDIT
    } SPRINKLER_SYSTEM_STATE;
    
    typedef enum {
        SPRINKLER_VALVE_STATE_UNKNOWN = -1, SPRINKLER_VALVE_STATE_OPEN,
        SPRINKLER_VALVE_STATE_CLOSED
    } SPRINKLER_VALVE_STATE;

    typedef enum {
        SPRINKLER_VALVE_NONE = -1, SPRINKLER_VALVE_1 = 0, SPRINKLER_VALVE_2, SPRINKLER_VALVE_3
    } SPRINKLER_VALVE_ID;
    
    typedef enum {
        UI_PARAMETER_START_TIME, UI_PARAMETER_RUNTIME, UI_PARAMETER_AUTO
    } UI_PARAMETER;
    
#define NUM_SPRINKLERS 3u
        
    // Init the sprinkler parameters
    void Sprinkler_Control_Init(void);
    
    // Handle any system states and timer activities
    void Sprinkler_Control_CheckTimers(void);
    
    // Flags all elements to be redrawn on 1st draw
    void Sprinkler_Control_OnShow(void);
    
    // Returns true if something is being edited
    bool Sprinkler_Control_IsEditing(void);
    
    // Call this function to start editing parameters
    void Sprinkler_Control_StartEdit(SPRINKLER_VALVE_ID id);
    
    // Handles the state machine for editing the time parameters
    void Sprinkler_Control_HandleKey_EditMode(TOUCH_BUTTON button);
    
    // Returns true if a redraw is needed
    bool Sprinkler_Control_EditParamsNeedRedraw(SPRINKLER_VALVE_ID id);
    
    // Call this function to complete editing
    void Sprinkler_Control_EndEdit(void);
    
    // Sent the state of the sprinkler system
    void Sprinkler_Control_StateSetGlobal(SPRINKLER_SYSTEM_STATE state);
    
    // Set a specific valve
    void Sprinkler_Control_ValveStateSet(SPRINKLER_SYSTEM_STATE state, SPRINKLER_VALVE_ID valve);
    
    // Disables the zone test mode
    void Sprinkler_Control_DisableZoneTest(SPRINKLER_VALVE_ID valve);
    
    // Get the state of a specific valve
    SPRINKLER_SYSTEM_STATE Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_ID valve);
    
    // Get the state of a specific valve
    SPRINKLER_SYSTEM_STATE Sprinkler_Control_ZoneStateSet(SPRINKLER_VALVE_ID valve, SPRINKLER_SYSTEM_STATE state);
    
    // Returns true if a zone is scheduled
    bool Sprinkler_Control_IsScheduled(SPRINKLER_VALVE_ID valve);
    
    // Enables / disables a valve in scheduling
    void Sprinkler_Control_SetScheduling(SPRINKLER_VALVE_ID valve, bool status);
    
    // Returns the state of the current valve
    SPRINKLER_VALVE_STATE Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_ID valve);
    
    // Get the start time of a specific zone
    void Sprinkler_Control_GetStartTime(SPRINKLER_VALVE_ID valve, current_time_t* ptr);
    
    // Renders the start time of a specific valve, with edit position markers, if relevant
    void Sprinkler_Control_RenderStartTime(SPRINKLER_VALVE_ID valve, char* dst); 
    
    // Renders the runtime of a specific valve, with edit position markers, if relevant
    void Sprinkler_Control_RenderRunTime(SPRINKLER_VALVE_ID valve, char* dst); 
    
    // Renders the auto status of a specific valve, with edit position markers, if relevant
    void Sprinkler_Control_RenderAuto(SPRINKLER_VALVE_ID valve, char* dst); 
    
    // Toggle the state of the specified valve
    void Sprinkler_Control_ValveStateToggle(SPRINKLER_VALVE_ID valve);
        
    // Set the state of a valve (MQTT Only)
    void Sprinkler_Control_ValveStateSetIO(SPRINKLER_VALVE_ID valve, SPRINKLER_VALVE_STATE state);

#ifdef	__cplusplus
}
#endif

#endif	/* SPRINKLER_CONTROL_H */


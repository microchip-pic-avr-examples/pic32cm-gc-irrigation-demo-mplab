#include "touch_management.h"
#include "gfx/legato/core/legato_input.h"
#include "touch/touch_api_ptc.h"
#include "screensaver.h"
#include "touch/touch.h"
#include "peripheral/port/plib_port.h"

#include <stdint.h>
#include <stdio.h>

static volatile TOUCH_EVENT lastState[NUM_TOUCH_BUTTONS];
static volatile touch_queue_item_t queue[TOUCH_MANAGER_QUEUE_SIZE];
static volatile uint8_t queueSize;

void Touch_Manager_QueueEvent(TOUCH_BUTTON button, TOUCH_EVENT event)
{
//    printf("Event for BUTTON_%d\r\n", button);
    for (uint8_t i = 0; i < TOUCH_MANAGER_QUEUE_SIZE; i++)
    {
        if (queue[i].type == TOUCH_EVENT_INVALID)
        {
            queue[i].type = event;
            queue[i].button = button;
            queueSize++;
            return;
        }
    }
}

static inline bool HandleButton(TOUCH_BUTTON button)
{
    bool activity = false;
    uint8_t key_status = 0;
    key_status = get_sensor_state(button) & KEY_TOUCHED_MASK;
    if (0u != key_status) {
        //Touch detect
        if (lastState[button] != TOUCH_EVENT_ACTIVE)
        {
            Touch_Manager_QueueEvent(button, TOUCH_EVENT_ACTIVE);
            lastState[button] = TOUCH_EVENT_ACTIVE;
            activity = true;
        }
    } else {
        //Touch No detect
        if (lastState[button] != TOUCH_EVENT_INACTIVE)
        {
            Touch_Manager_QueueEvent(button, TOUCH_EVENT_INACTIVE);
            lastState[button] = TOUCH_EVENT_INACTIVE;
        }
    }
    return activity;
}

// Init the touch management queues
void Touch_Manager_Init(void)
{
    // Flush and init the event queue
    Touch_Manager_Flush();
    
    // Setup the state machine
    for (uint8_t i = 0; i < NUM_TOUCH_BUTTONS; i++)
    {
        lastState[i] = TOUCH_EVENT_INACTIVE;
    }
}

// Run the touch process and handle any button press events
bool Touch_Manager_RunTouch(void)
{
    bool activity = false;
        
    // Call the touch library
    touch_process();
    
    // If a measurement is ready
    if (measurement_done_touch == 1u)
    {
        measurement_done_touch = 0u;
                
        for (uint8_t i = 0; i < NUM_TOUCH_BUTTONS; i++)
        {
            activity |= HandleButton((TOUCH_BUTTON) i);
        }
    }

    return activity;
}

// Recalibrate the cap touch
void Touch_Manager_Recalibrate(void)
{
    printf("Recalibrating touch...\r\n");
    for (uint8_t i = 0; i < NUM_TOUCH_BUTTONS; i++)
    {
        calibrate_node(i);
    }
}

// Returns the number of pending touch events
uint8_t Touch_Manager_PendingEventCount(void)
{
    return queueSize;
}

// Returns the first event in the queue, and clears it
void Touch_Manager_GetEvent(touch_queue_item_t* ptr)
{
    ptr->button = TOUCH_BUTTON_INVALID;
    ptr->type = TOUCH_EVENT_INVALID;
    if (queueSize == 0)
        return;
    
    for (uint8_t i = 0; i < TOUCH_MANAGER_QUEUE_SIZE; i++)
    {
        if (queue[i].type != TOUCH_EVENT_INVALID)
        {
            ptr->button = queue[i].button;
            ptr->type = queue[i].type;
            
            queue[i].button = TOUCH_BUTTON_INVALID;
            queue[i].type = TOUCH_EVENT_INVALID;
            queueSize--;
            return;
        }
    }
}

// Clear queue touch queue
void Touch_Manager_Flush(void)
{
    queueSize = 0;
    for (uint8_t i = 0; i < TOUCH_MANAGER_QUEUE_SIZE; i++)
    {
        queue[i].type = TOUCH_EVENT_INVALID;
        queue[i].button = TOUCH_BUTTON_INVALID;
    }
}

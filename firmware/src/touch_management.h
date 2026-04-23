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

#ifndef TOUCH_MANAGEMENT_H
#define	TOUCH_MANAGEMENT_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
#include <stdbool.h>
#include <stdint.h>
    
#define NUM_TOUCH_BUTTONS 12
    
// Number of pending touch events
#define TOUCH_MANAGER_QUEUE_SIZE 32
    
    typedef enum {
        TOUCH_EVENT_INVALID = -1, TOUCH_EVENT_INACTIVE = 0, TOUCH_EVENT_ACTIVE
    } TOUCH_EVENT;
    
    typedef enum {
        TOUCH_BUTTON_INVALID = -1, TOUCH_BUTTON_1 = 0, TOUCH_BUTTON_2, TOUCH_BUTTON_3, TOUCH_BUTTON_4,
        TOUCH_BUTTON_5, TOUCH_BUTTON_6, TOUCH_BUTTON_7, TOUCH_BUTTON_8,
        TOUCH_BUTTON_9, TOUCH_BUTTON_NO, TOUCH_BUTTON_0, TOUCH_BUTTON_YES
    } TOUCH_BUTTON;
    
    typedef struct {
        TOUCH_BUTTON button;
        TOUCH_EVENT type;
    } touch_queue_item_t;
    
    // Init the touch management queues
    void Touch_Manager_Init(void);
    
    // Run the touch process and handle any button press events
    bool Touch_Manager_RunTouch(void);
    
    // Recalibrate the cap touch
    void Touch_Manager_Recalibrate(void);
    
    // Returns the number of pending touch events
    uint8_t Touch_Manager_PendingEventCount(void);
    
    // Returns the first event in the queue, and clears it
    void Touch_Manager_GetEvent(touch_queue_item_t* ptr);

    // Adds an event to the queue
    void Touch_Manager_QueueEvent(TOUCH_BUTTON button, TOUCH_EVENT event);
    
    // Clear queue touch queue
    void Touch_Manager_Flush(void);
    
#ifdef	__cplusplus
}
#endif

#endif	/* TOUCH_MANAGEMENT_H */


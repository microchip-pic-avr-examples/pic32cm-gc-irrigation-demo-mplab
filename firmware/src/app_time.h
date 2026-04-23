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

#ifndef APP_TIME_H
#define	APP_TIME_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
// Time Macros
#define SECONDS_PER_MIN 60u
#define SECONDS_PER_HOUR (SECONDS_PER_MIN * 60u)
#define SECONDS_PER_HALF_DAY (SECONDS_PER_HOUR * 12u)
#define SECONDS_PER_DAY (SECONDS_PER_HOUR * 24u)
    
#define CUSTOM_TIME
    
// Macro to load compile time (or custom) in on startup
#ifdef CUSTOM_TIME
#define START_TIME "00:00:00"
#else
#define START_TIME __TIME__
#endif
    
#include <stdbool.h>
#include <stdint.h>
    
    typedef struct {
        uint8_t hours;
        uint8_t minutes;
        uint8_t seconds;
    } current_time_t;
    
    typedef enum {
        CURRENT_DAY_SUNDAY = 0, CURRENT_DAY_MONDAY, CURRENT_DAY_TUESDAY, CURRENT_DAY_WEDNESDAY,
        CURRENT_DAY_THURSDAY, CURRENT_DAY_FRIDAY, CURRENT_DAY_SATURDAY
    } CURRENT_DAY;
    
    // Init the RTC Time
    void AppTime_Init(void);
    
    // Returns true if the offset changes
    bool AppTime_MustRedraw(void);
    
    // Clears the flag to redraw
    void AppTime_ClearRedraw(void);
    
    // Sets the redraw flag
    void AppTime_SetRedraw(void);
    
    // Set time offset
    void AppTime_SetOffset(uint32_t seconds);

    // Update the app time on tick
    void AppTime_onTick(void);
    
    // Returns true if exactly equal 
    bool AppTime_isEqual(current_time_t* t1, current_time_t* t2);
    
    // Returns true if minutes and hours are equal
    bool AppTime_isEqualMinHour(current_time_t* t1, current_time_t* t2);
    
    // Has a minute elapsed since the reference?
    bool AppTime_hasMinuteElapsed(uint32_t ref);
    
    // Has the specified delay lapsed?
    bool AppTime_hasTimeElapsed(uint32_t ref, uint32_t length);
    
    // Return the number of seconds since startup
    uint32_t AppTime_runtimeGet(void);
    
    // Load the current time settings
    void AppTime_clockGet(current_time_t* ptr);
    
    // Set the day offset
    void AppTime_DaySet(CURRENT_DAY day);
    
    // Returns the current day
    CURRENT_DAY AppTime_DayGet(void);
    
#ifdef	__cplusplus
}
#endif

#endif	/* APP_TIME_H */


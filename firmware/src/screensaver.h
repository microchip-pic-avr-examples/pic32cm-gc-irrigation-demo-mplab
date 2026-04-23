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

#ifndef SCREENSAVER_H
#define	SCREENSAVER_H

#ifdef	__cplusplus
extern "C"
{
#endif

#include <stdbool.h>
    
#define STANDBY_BRIGHTNESS  450u
    
// Inactivity Timeout (seconds)
#define SCREENSAVER_TIME    180u
    
    // Returns whether the screensaver should be active
    bool Screensaver_isActive(void);
    
    // Resets the counter for the screensaver
    void Screensaver_resetTimer(void);
    
    // Sets a flag indicating we should enable the screensaver
    void Screensaver_switchToIdle(void);

    // Sets a flag indicating we should disable the screensaver
    void Screensaver_switchToActive(void);
    
    // Update the MCHP logo position
    void Screensaver_update(void);

#ifdef	__cplusplus
}
#endif

#endif	/* SCREENSAVER_H */


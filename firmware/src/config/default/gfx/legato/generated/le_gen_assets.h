/*******************************************************************************
 Module for Microchip Legato Graphics Library

  Company:
    Microchip Technology Inc.

  File Name:
    le_gen_assets.h

  Summary:
    Header file containing a list of asset specifications for use with the
    Legato Graphics Stack.


  Description:
    Header file containing a list of asset specifications for use with the
    Legato Graphics Stack.

*******************************************************************************/


// DOM-IGNORE-BEGIN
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

// DOM-IGNORE-END

#ifndef LE_GEN_ASSETS_H
#define LE_GEN_ASSETS_H

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility
extern "C" {
#endif
// DOM-IGNORE-END

#include "gfx/legato/legato.h"

extern const lePalette leGlobalPalette;

/*****************************************************************************
 * Legato Graphics Image Assets
 *****************************************************************************/
/*********************************
 * Legato Image Asset
 * Name:   mchpLogo_small
 * Size:   120x28 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage mchpLogo_small;

/*********************************
 * Legato Image Asset
 * Name:   WifiOffline
 * Size:   40x40 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage WifiOffline;

/*********************************
 * Legato Image Asset
 * Name:   WifiConnected
 * Size:   40x40 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage WifiConnected;

/*********************************
 * Legato Image Asset
 * Name:   WifiError
 * Size:   40x40 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage WifiError;

/*********************************
 * Legato Image Asset
 * Name:   WifiReady
 * Size:   40x40 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage WifiReady;

/*********************************
 * Legato Image Asset
 * Name:   mchpLogo_big
 * Size:   300x70 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage mchpLogo_big;

/*********************************
 * Legato Image Asset
 * Name:   Arrow
 * Size:   19x36 pixels
 * Type:   RGB Data
 * Format: RGB_565
 ***********************************/
extern leImage Arrow;

/*****************************************************************************
 * Legato Graphics Font Assets
 *****************************************************************************/
/*********************************
 * Legato Font Asset
 * Name:         NotoSans_Regular
 * Height:       21
 * Baseline:     22
 * Style:        Antialias
 * Glyph Count:  95
 * Range Count:  16
 * Glyph Ranges: 0x20-0x7E
***********************************/
extern leRasterFont NotoSans_Regular;

/*********************************
 * Legato Font Asset
 * Name:         BigText
 * Height:       21
 * Baseline:     25
 * Style:        Antialias
 * Glyph Count:  95
 * Range Count:  1
 * Glyph Ranges: 0x20-0x7E
***********************************/
extern leRasterFont BigText;

/*********************************
 * Legato Font Asset
 * Name:         TimeFont
 * Height:       37
 * Baseline:     16
 * Style:        Antialias
 * Glyph Count:  95
 * Range Count:  20
 * Glyph Ranges: 0x20-0x7E
***********************************/
extern leRasterFont TimeFont;

/*****************************************************************************
 * Legato String Table
 * Encoding        ASCII
 * Language Count: 1
 * String Count:   39
 *****************************************************************************/

// language IDs
#define language_Default    0

// string IDs
#define stringID_Sprinkler3    0
#define stringID_StartTimeString    1
#define stringID_OffTime    2
#define stringID_Tuesday    3
#define stringID_LengthPlateholderString    4
#define stringID_Set    5
#define stringID_TouchRecal    6
#define stringID_Sch    7
#define stringID_Saturday    8
#define stringID_Schedule    9
#define stringID_Friday    10
#define stringID_On    11
#define stringID_Monday    12
#define stringID_RunImmediate    13
#define stringID_Yes    14
#define stringID_Diagnostics    15
#define stringID_Watering    16
#define stringID_DemoTitle    17
#define stringID_Sprinkler1    18
#define stringID_No    19
#define stringID_ManualState    20
#define stringID_OnTime    21
#define stringID_Thursday    22
#define stringID_Off    23
#define stringID_Standby    24
#define stringID_IdleString    25
#define stringID_TimePlaceHolder    26
#define stringID_Error    27
#define stringID_State    28
#define stringID_TimeRangePlaceHolder    29
#define stringID_LengthString    30
#define stringID_Err    31
#define stringID_RunQuestionString    32
#define stringID_Sprinkler2    33
#define stringID_FinishDemo    34
#define stringID_Sunday    35
#define stringID_Wednesday    36
#define stringID_ProductName    37
#define stringID_BootString    38

extern const leStringTable stringTable;


// string list
extern leTableString string_Sprinkler3;
extern leTableString string_StartTimeString;
extern leTableString string_OffTime;
extern leTableString string_Tuesday;
extern leTableString string_LengthPlateholderString;
extern leTableString string_Set;
extern leTableString string_TouchRecal;
extern leTableString string_Sch;
extern leTableString string_Saturday;
extern leTableString string_Schedule;
extern leTableString string_Friday;
extern leTableString string_On;
extern leTableString string_Monday;
extern leTableString string_RunImmediate;
extern leTableString string_Yes;
extern leTableString string_Diagnostics;
extern leTableString string_Watering;
extern leTableString string_DemoTitle;
extern leTableString string_Sprinkler1;
extern leTableString string_No;
extern leTableString string_ManualState;
extern leTableString string_OnTime;
extern leTableString string_Thursday;
extern leTableString string_Off;
extern leTableString string_Standby;
extern leTableString string_IdleString;
extern leTableString string_TimePlaceHolder;
extern leTableString string_Error;
extern leTableString string_State;
extern leTableString string_TimeRangePlaceHolder;
extern leTableString string_LengthString;
extern leTableString string_Err;
extern leTableString string_RunQuestionString;
extern leTableString string_Sprinkler2;
extern leTableString string_FinishDemo;
extern leTableString string_Sunday;
extern leTableString string_Wednesday;
extern leTableString string_ProductName;
extern leTableString string_BootString;

void initializeStrings(void);
//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* LE_GEN_ASSETS_H */

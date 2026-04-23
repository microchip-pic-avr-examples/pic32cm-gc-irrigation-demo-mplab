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

#ifndef RNWF02_H
#define	RNWF02_H

#ifdef	__cplusplus
extern "C"
{
#endif

#include <stdint.h>
#include <stdbool.h>

#include "touch_management.h"

// Internal string buffers
#define RNWF02_WORKING_BUFFER_SIZE  128u    
#define RNWF02_TRANSMIT_QUEUE       128u
    
// Max wait time for a connection attempt
#define WIFI_CONNECT_TIMEOUT 60u
    
// How long after losing a connection to wait before a retry?
#define RNWF02_WIFI_RETRY_TIME  15u
#define RNWF02_MQTT_RETRY_TIME  15u
  
// Print all commands and responses
// Note: This is a security risk, as sensitive data is exposed to the log UART
//#define RNWF02_DEBUG_PRINTF
        
    typedef enum {
        RNWF02_STATUS_INVALID = -1, RNWF02_STATUS_INIT, RNWF02_STATUS_INIT_FAILED, RNWF02_STATUS_WIFI_CONNECTING, 
        RNWF02_STATUS_WIFI_CONNECTED, RNWF02_STATUS_WIFI_ERR, 
        RNWF02_STATUS_MQTT_CONNECTING, RNWF02_STATUS_MQTT_SUBSCRIBE, RNWF02_STATUS_MQTT_READY,
        RNWF02_STATUS_MQTT_ERR
    } RNWF02_STATUS;
    
    typedef enum {
        RNWF02_CMD_RESP_NONE = 0, RNWF02_CMD_RESP_ERR, RNWF02_CMD_RESP_OK
    } RNWF02_CMD_RESP;
    
    typedef enum {
        MQTT_TOPIC_VALVE1 = 0, MQTT_TOPIC_VALVE2, MQTT_TOPIC_VALVE3, MQTT_TOPIC_STATE1, 
                MQTT_TOPIC_STATE2, MQTT_TOPIC_STATE3, MQTT_TOPIC_KEYPAD, MQTT_TOPIC_DONE
    } MQTT_TOPIC;
    
    // Init the RNWF02 Networking Interface
    void RNWF02_Init(void);
    
    // Clears the receive buffer
    void RNWF02_FlushRecieveBuffer(void);
    
    // Run any pending networking tasks
    void RNWF02_Tasks(void);
    
    // Request to send a button press event
    void RNWF02_QueueButtonPress(TOUCH_BUTTON button);
    
    // Request to send a button release event
    void RNWF02_QueueButtonRelease(void);
        
    // Return the current state of the RNWF02 Module
    RNWF02_STATUS RNWF02_StatusGet(void);
    
    // Receive handler
    void SERCOM3_CharacterReceived(void);

#ifdef	__cplusplus
}
#endif

#endif	/* RNWF02_H */


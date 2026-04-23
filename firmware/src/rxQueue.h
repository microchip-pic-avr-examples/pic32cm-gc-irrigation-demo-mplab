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

#ifndef RXQUEUE_H
#define	RXQUEUE_H

#ifdef	__cplusplus
extern "C"
{
#endif

#include <stdint.h>
#include <stdbool.h>
    
#define RX_QUEUE_SIZE   1024u
    
    // Flush the receive queue
    void RX_QUEUE_Flush(void);

    // Copy a character into the buffer
    void RX_QUEUE_LoadChar(char c);
    
    // Pop a character out of the queue
    char RX_QUEUE_PopChar(void);
    
    // Peek at the next character in the queue
    char RX_QUEUE_PeekChar(void);
    
    // Return the length of data waiting
    uint16_t RX_QUEUE_LengthGet(void);
    
    // Returns true if there is data to read
    bool RX_QUEUE_CanRead(void);

#ifdef	__cplusplus
}
#endif

#endif	/* RXQUEUE_H */


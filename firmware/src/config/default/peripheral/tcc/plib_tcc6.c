/*******************************************************************************
  Timer/Counter(TCC6) PLIB

  Company
    Microchip Technology Inc.

  File Name
    plib_tcc6.c

  Summary
    TCC6 PLIB Implementation File.

  Description
    This file defines the interface to the TCC peripheral library. This
    library provides access to and control of the associated peripheral
    instance.

  Remarks:
    None.

*******************************************************************************/

// DOM-IGNORE-BEGIN
/*******************************************************************************
* Copyright (C) 2018 Microchip Technology Inc. and its subsidiaries.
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

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************
/* This section lists the other files that are included in this file.
*/

#include "interrupts.h"
#include "plib_tcc6.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data
// *****************************************************************************
// *****************************************************************************

static volatile TCC_CALLBACK_OBJECT TCC6_CallbackObject;

// *****************************************************************************
// *****************************************************************************
// Section: TCC6 Implementation
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Initialize the TCC module in Timer mode */
void TCC6_TimerInitialize( void )
{
    /* Reset TCC */
    TCC6_REGS->TCC_CTRLA = TCC_CTRLA_SWRST_Msk;

    while((TCC6_REGS->TCC_SYNCBUSY & TCC_SYNCBUSY_SWRST_Msk) == TCC_SYNCBUSY_SWRST_Msk)
    {
        /* Wait for Write Synchronization */
    }

    /* Configure counter mode & prescaler */
    TCC6_REGS->TCC_CTRLA = TCC_CTRLA_PRESCALER_DIV16 ;
    /* Configure in Match Frequency Mode */
    TCC6_REGS->TCC_WAVE = TCC_WAVE_WAVEGEN_NFRQ;

    /* Configure timer period */
    TCC6_REGS->TCC_PER = 2249U;

    /* Clear all interrupt flags */
    TCC6_REGS->TCC_INTFLAG = TCC_INTFLAG_Msk;

    TCC6_CallbackObject.callback_fn = NULL;
    /* Enable interrupt*/
    TCC6_REGS->TCC_INTENSET = (TCC_INTENSET_OVF_Msk);


    while((TCC6_REGS->TCC_SYNCBUSY) != 0U)
    {
        /* Wait for Write Synchronization */
    }
}

/* Enable the TCC counter */
void TCC6_TimerStart( void )
{
    TCC6_REGS->TCC_CTRLA |= TCC_CTRLA_ENABLE_Msk;
    while((TCC6_REGS->TCC_SYNCBUSY & TCC_SYNCBUSY_ENABLE_Msk) == TCC_SYNCBUSY_ENABLE_Msk)
    {
        /* Wait for Write Synchronization */
    }
}

/* Disable the TCC counter */
void TCC6_TimerStop( void )
{
    TCC6_REGS->TCC_CTRLA &= ~TCC_CTRLA_ENABLE_Msk;
    while((TCC6_REGS->TCC_SYNCBUSY & TCC_SYNCBUSY_ENABLE_Msk) == TCC_SYNCBUSY_ENABLE_Msk)
    {
        /* Wait for Write Synchronization */
    }
}

uint32_t TCC6_TimerFrequencyGet( void )
{
    return (uint32_t)(2250000U);
}

void TCC6_TimerCommandSet(TCC_COMMAND command)
{
    TCC6_REGS->TCC_CTRLBSET = (uint8_t)((uint32_t)command << TCC_CTRLBSET_CMD_Pos);
    while((TCC6_REGS->TCC_SYNCBUSY) != 0U)
    {
        /* Wait for Write Synchronization */
    }
}

/* Get the current timer counter value */
uint16_t TCC6_Timer16bitCounterGet( void )
{
    /* Write command to force COUNT register read synchronization */
    TCC6_REGS->TCC_CTRLBSET |= (uint8_t)TCC_CTRLBSET_CMD_READSYNC;

    while((TCC6_REGS->TCC_SYNCBUSY & TCC_SYNCBUSY_CTRLB_Msk) == TCC_SYNCBUSY_CTRLB_Msk)
    {
        /* Wait for Write Synchronization */
    }

    while((TCC6_REGS->TCC_CTRLBSET & TCC_CTRLBSET_CMD_Msk) != 0U)
    {
        /* Wait for CMD to become zero */
    }

    /* Read current count value */
    return (uint16_t)TCC6_REGS->TCC_COUNT;
}

/* Configure timer counter value */
void TCC6_Timer16bitCounterSet( uint16_t countVal )
{
    TCC6_REGS->TCC_COUNT = countVal;

    while((TCC6_REGS->TCC_SYNCBUSY & TCC_SYNCBUSY_COUNT_Msk) == TCC_SYNCBUSY_COUNT_Msk)
    {
        /* Wait for Write Synchronization */
    }
}

/* Configure timer period */
void TCC6_Timer16bitPeriodSet( uint16_t period )
{
    TCC6_REGS->TCC_PER = period;
    while((TCC6_REGS->TCC_SYNCBUSY & TCC_SYNCBUSY_PER_Msk) == TCC_SYNCBUSY_PER_Msk)
    {
        /* Wait for Write Synchronization */
    }
}

/* Read the timer period value */
uint16_t TCC6_Timer16bitPeriodGet( void )
{
    return (uint16_t)TCC6_REGS->TCC_PER;
}



/* Register callback function */
void TCC6_TimerCallbackRegister( TCC_CALLBACK callback, uintptr_t context )
{
    TCC6_CallbackObject.callback_fn = callback;

    TCC6_CallbackObject.context = context;
}

void __attribute__((used)) TCC6_DFS_InterruptHandler( void )
{
    uint32_t status;
    /* Additional local variable to prevent MISRA C violations (Rule 13.x) */
    uintptr_t context;
    context = TCC6_CallbackObject.context;
    status = (TCC6_REGS->TCC_INTFLAG & 0xFFFFU);
    /* Clear interrupt flags */
    TCC6_REGS->TCC_INTFLAG = 0xFFFFU;
    (void)TCC6_REGS->TCC_INTFLAG;
    if( TCC6_CallbackObject.callback_fn != NULL)
    {
        TCC6_CallbackObject.callback_fn(status, context);
    }
}

  



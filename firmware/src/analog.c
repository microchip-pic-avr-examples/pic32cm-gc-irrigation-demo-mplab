#include "analog.h"
#include "peripheral/adc/plib_adc.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static volatile bool newDataReady = false;
static volatile uint16_t potReading;

// Init analog systems
void Analog_Init(void)
{
    // Last ADC readings
    potReading = 0;
}

// Returns true if new data is ready
bool Analog_NewDataReady(void)
{
    bool t = newDataReady;
    newDataReady = false;
    return t;
}

// Store copies of the ADC measurements - called from ISR
void Analog_LoadResults(void)
{
    uint16_t temp = ADC_ResultGet(ADC_CH11);
    int16_t delta = temp - potReading;
    
    delta = abs(delta);
    
    if ((delta >= RESEND_THRESHOLD) || ((temp == 0xFFF) && (potReading != 0xFFF)) 
            || ((temp == 0x00) && (potReading != 0x00)))
    {
        potReading = ADC_ResultGet(ADC_CH11);
        newDataReady = true;
    }
}

// Return the value from the potentiometer
uint16_t Analog_GetPotValue(void)
{
    return potReading;
}

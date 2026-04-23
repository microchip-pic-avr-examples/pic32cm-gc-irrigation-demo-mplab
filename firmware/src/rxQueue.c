#include "rxQueue.h"

#include <stdint.h>
#include <stdbool.h>

static volatile char buffer[RX_QUEUE_SIZE];
static volatile uint16_t readPos = 0;
static volatile uint16_t writePos = 0;

// Flush the receive queue
void RX_QUEUE_Flush(void)
{
    readPos = 0;
    writePos = 0;
}

// Copy a character into the buffer
void RX_QUEUE_LoadChar(char c)
{
    if (writePos < RX_QUEUE_SIZE)
    {
        buffer[writePos] = c;
        writePos++;
    }
    
    if (writePos >= RX_QUEUE_SIZE)
    {
        writePos = 0;
    }
}

// Pop a character out of the queue
char RX_QUEUE_PopChar(void)
{
    // No data to read!
    if (writePos == readPos)
    {
        return '\0';
    }
    
    char c;
    
    
    if (readPos < RX_QUEUE_SIZE)
    {
        c = buffer[readPos];
        readPos++;
    }
    
    if (readPos >= RX_QUEUE_SIZE)
    {
        readPos = 0;
    }
    
    return c;
}

// Peek at the next character in the queue
char RX_QUEUE_PeekChar(void)
{
    // No data to read!
    if (writePos == readPos)
    {
        return '\0';
    }
    
    char c;
    
    
    if (readPos < RX_QUEUE_SIZE)
    {
        c = buffer[readPos];
    }
    
    if (readPos >= RX_QUEUE_SIZE)
    {
        readPos = 0;
    }
    
    return c;
}

// Return the length of data waiting
uint16_t RX_QUEUE_LengthGet(void)
{
    if (readPos > writePos)
    {
        // Buffer rolled over
        return ((RX_QUEUE_SIZE - readPos) + writePos);
    }
    
    return (writePos - readPos);
}

// Returns true if there is data to read
bool RX_QUEUE_CanRead(void)
{
    return ((RX_QUEUE_LengthGet() > 0) ? true : false);
}
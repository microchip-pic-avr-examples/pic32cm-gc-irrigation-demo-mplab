#include "screensaver.h"
#include "gfx/legato/generated/screen/le_gen_screen_Screensaver.h"
#include "peripheral/tcc/plib_tcc6.h"
#include "peripheral/tcc/plib_tcc3.h"
#include "app_time.h"

#include <stdbool.h>
#include <stdio.h>

static int16_t velocityX = 5, velocityY = 6;
static volatile bool screenSaverOn = false;
static volatile uint32_t lastEvent = 0;
static uint16_t prevBrightness = 0;

// Returns whether the screensaver should be active
bool Screensaver_isActive(void)
{
    if (AppTime_hasTimeElapsed(lastEvent, SCREENSAVER_TIME))
    {
        Screensaver_switchToIdle();
    }
    return screenSaverOn;
}

// Resets the counter for the screensaver
void Screensaver_resetTimer(void)
{
    lastEvent = AppTime_runtimeGet();
    if (screenSaverOn == true)
    {
        Screensaver_switchToActive();
    }
}

// Sets a flag indicating we should enable the screensaver
void Screensaver_switchToIdle(void)
{
    if (screenSaverOn)
        return;
    
    printf("Enabling screensaver\r\n");
    screenSaverOn = true;
    prevBrightness = TCC3_REGS->TCC_CCBUF[0];
    TCC3_PWM16bitDutySet(TCC3_CHANNEL0, STANDBY_BRIGHTNESS);
}

// Sets a flag indicating we should disable the screensaver
void Screensaver_switchToActive(void)
{
    if (!screenSaverOn)
        return;
    
    printf("Disabling screensaver\r\n");
    TCC3_PWM16bitDutySet(TCC3_CHANNEL0, prevBrightness);
    screenSaverOn = false;
    lastEvent = AppTime_runtimeGet();
}


// Update the MCHP logo position
void Screensaver_update(void)
{
    int16_t posX = Screensaver_MCHPLogoWidget->fn->getX(Screensaver_MCHPLogoWidget);
    int16_t posY = Screensaver_MCHPLogoWidget->fn->getY(Screensaver_MCHPLogoWidget);
    uint16_t width = Screensaver_MCHPLogoWidget->fn->getWidth(Screensaver_MCHPLogoWidget);
    uint16_t height = Screensaver_MCHPLogoWidget->fn->getHeight(Screensaver_MCHPLogoWidget);
    
    if ((posX + velocityX) <= 0)
    {
        // This is a bounce on the left
        velocityX *= -1;
        posX = 0;
    }
    else if ((posX + width + velocityX) >= LE_DEFAULT_SCREEN_WIDTH)
    {
        velocityX *= -1;
        posX = LE_DEFAULT_SCREEN_WIDTH - width;
    }
    
    if ((posY + velocityY) <= 0)
    {
        // This is a bounce on the top
        velocityY *= -1;
    }
    else if ((posY + height + velocityY) >= LE_DEFAULT_SCREEN_HEIGHT)
    {
        velocityY *= -1;
        posY = LE_DEFAULT_SCREEN_HEIGHT - height;
    }
    
    posX += velocityX;
    posY += velocityY;
    Screensaver_MCHPLogoWidget->fn->setPosition(Screensaver_MCHPLogoWidget, posX, posY);
}

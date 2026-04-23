#include "gfx/legato/generated/le_gen_init.h"

static int32_t currentScreen;
static int32_t changingToScreen;

void legato_initializeScreenState(void)
{
    leSetStringTable(&stringTable);

    initializeStrings();

    screenInit_DemoRun();
    screenInit_Boot();
    screenInit_Screensaver();

    currentScreen = -1;
    changingToScreen = -1;

    legato_showScreen(screenID_Boot);
}

uint32_t legato_getCurrentScreen(void)
{
    return currentScreen;
}

static void legato_hideCurrentScreen(void)
{
    switch(currentScreen)
    {
        case screenID_DemoRun:
        {
            screenHide_DemoRun();
            currentScreen = 0;
            break;
        }
        case screenID_Boot:
        {
            screenHide_Boot();
            currentScreen = 0;
            break;
        }
        case screenID_Screensaver:
        {
            screenHide_Screensaver();
            currentScreen = 0;
            break;
        }
    }
}

void legato_showScreen(uint32_t id)
{
    if(changingToScreen >= 0)
        return;

    changingToScreen = id;
}

void legato_updateScreenState(void)
{
    if(leIsDrawing() == LE_TRUE)
        return;

    if(changingToScreen >= 0)
    {
        legato_hideCurrentScreen();

        leEvent_ClearList();

        switch(changingToScreen)
        {
            case screenID_DemoRun:
            {
                screenShow_DemoRun();
                break;
            }
            case screenID_Boot:
            {
                screenShow_Boot();
                break;
            }
            case screenID_Screensaver:
            {
                screenShow_Screensaver();
                break;
            }
        }

        currentScreen = changingToScreen;
        changingToScreen = -1;
    }

    switch(currentScreen)
    {
        case screenID_DemoRun:
        {
            screenUpdate_DemoRun();
            break;
        }
        case screenID_Boot:
        {
            screenUpdate_Boot();
            break;
        }
        case screenID_Screensaver:
        {
            screenUpdate_Screensaver();
            break;
        }
    }
}

leBool legato_isChangingScreens(void)
{
    return changingToScreen != -1;
}


#include "gfx/legato/generated/screen/le_gen_screen_Screensaver.h"

// screen member widget declarations
static leWidget* root0;

leWidget* Screensaver_Panel_0;
leLabelWidget* Screensaver_InteractWidget;
leImageWidget* Screensaver_MCHPLogoWidget;

static leBool initialized = LE_FALSE;
static leBool showing = LE_FALSE;

leResult screenInit_Screensaver(void)
{
    if(initialized == LE_TRUE)
        return LE_FAILURE;

    initialized = LE_TRUE;

    return LE_SUCCESS;
}

leResult screenShow_Screensaver(void)
{
    if(showing == LE_TRUE)
        return LE_FAILURE;

    // layer 0
    root0 = leWidget_New();
    root0->fn->setSize(root0, LE_DEFAULT_SCREEN_WIDTH, LE_DEFAULT_SCREEN_HEIGHT);
    root0->fn->setBackgroundType(root0, LE_WIDGET_BACKGROUND_NONE);
    root0->fn->setMargins(root0, 0, 0, 0, 0);
    root0->flags |= LE_WIDGET_IGNOREEVENTS;
    root0->flags |= LE_WIDGET_IGNOREPICK;

    Screensaver_Panel_0 = leWidget_New();
    Screensaver_Panel_0->fn->setPosition(Screensaver_Panel_0, 0, 0);
    Screensaver_Panel_0->fn->setSize(Screensaver_Panel_0, 320, 480);
    Screensaver_Panel_0->fn->setScheme(Screensaver_Panel_0, &ScreenSaverScheme);
    root0->fn->addChild(root0, (leWidget*)Screensaver_Panel_0);

    Screensaver_InteractWidget = leLabelWidget_New();
    Screensaver_InteractWidget->fn->setPosition(Screensaver_InteractWidget, 1, 189);
    Screensaver_InteractWidget->fn->setSize(Screensaver_InteractWidget, 319, 87);
    Screensaver_InteractWidget->fn->setScheme(Screensaver_InteractWidget, &ScreenSaverScheme);
    Screensaver_InteractWidget->fn->setBackgroundType(Screensaver_InteractWidget, LE_WIDGET_BACKGROUND_NONE);
    Screensaver_InteractWidget->fn->setHAlignment(Screensaver_InteractWidget, LE_HALIGN_CENTER);
    Screensaver_InteractWidget->fn->setString(Screensaver_InteractWidget, (leString*)&string_IdleString);
    root0->fn->addChild(root0, (leWidget*)Screensaver_InteractWidget);

    Screensaver_MCHPLogoWidget = leImageWidget_New();
    Screensaver_MCHPLogoWidget->fn->setPosition(Screensaver_MCHPLogoWidget, 0, 119);
    Screensaver_MCHPLogoWidget->fn->setSize(Screensaver_MCHPLogoWidget, 124, 28);
    Screensaver_MCHPLogoWidget->fn->setBackgroundType(Screensaver_MCHPLogoWidget, LE_WIDGET_BACKGROUND_NONE);
    Screensaver_MCHPLogoWidget->fn->setBorderType(Screensaver_MCHPLogoWidget, LE_WIDGET_BORDER_NONE);
    Screensaver_MCHPLogoWidget->fn->setImage(Screensaver_MCHPLogoWidget, (leImage*)&mchpLogo_small);
    root0->fn->addChild(root0, (leWidget*)Screensaver_MCHPLogoWidget);

    leAddRootWidget(root0, 0);
    leSetLayerColorMode(0, LE_COLOR_MODE_RGB_565);

    showing = LE_TRUE;

    return LE_SUCCESS;
}

void screenUpdate_Screensaver(void)
{
    root0->fn->setSize(root0, root0->rect.width, root0->rect.height);

    Screensaver_OnUpdate(); // raise event
}

void screenHide_Screensaver(void)
{

    leRemoveRootWidget(root0, 0);
    leWidget_Delete(root0);
    root0 = NULL;

    Screensaver_Panel_0 = NULL;
    Screensaver_InteractWidget = NULL;
    Screensaver_MCHPLogoWidget = NULL;


    showing = LE_FALSE;
}

void screenDestroy_Screensaver(void)
{
    if(initialized == LE_FALSE)
        return;

    initialized = LE_FALSE;
}

leWidget* screenGetRoot_Screensaver(uint32_t lyrIdx)
{
    if(lyrIdx >= LE_LAYER_COUNT)
        return NULL;

    switch(lyrIdx)
    {
        case 0:
        {
            return root0;
        }
        default:
        {
            return NULL;
        }
    }
}


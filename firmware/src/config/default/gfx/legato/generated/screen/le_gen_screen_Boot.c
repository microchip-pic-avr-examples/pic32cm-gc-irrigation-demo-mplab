#include "gfx/legato/generated/screen/le_gen_screen_Boot.h"

// screen member widget declarations
static leWidget* root0;

leWidget* Boot_Panel_0;
leImageWidget* Boot_ImageWidget_0;
leLabelWidget* Boot_LabelWidget_0;

static leBool initialized = LE_FALSE;
static leBool showing = LE_FALSE;

leResult screenInit_Boot(void)
{
    if(initialized == LE_TRUE)
        return LE_FAILURE;

    initialized = LE_TRUE;

    return LE_SUCCESS;
}

leResult screenShow_Boot(void)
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

    Boot_Panel_0 = leWidget_New();
    Boot_Panel_0->fn->setPosition(Boot_Panel_0, 0, 0);
    Boot_Panel_0->fn->setSize(Boot_Panel_0, 320, 480);
    Boot_Panel_0->fn->setScheme(Boot_Panel_0, &ScreenSaverScheme);
    root0->fn->addChild(root0, (leWidget*)Boot_Panel_0);

    Boot_ImageWidget_0 = leImageWidget_New();
    Boot_ImageWidget_0->fn->setPosition(Boot_ImageWidget_0, 0, 170);
    Boot_ImageWidget_0->fn->setSize(Boot_ImageWidget_0, 320, 100);
    Boot_ImageWidget_0->fn->setBackgroundType(Boot_ImageWidget_0, LE_WIDGET_BACKGROUND_NONE);
    Boot_ImageWidget_0->fn->setBorderType(Boot_ImageWidget_0, LE_WIDGET_BORDER_NONE);
    Boot_ImageWidget_0->fn->setImage(Boot_ImageWidget_0, (leImage*)&mchpLogo_big);
    root0->fn->addChild(root0, (leWidget*)Boot_ImageWidget_0);

    Boot_LabelWidget_0 = leLabelWidget_New();
    Boot_LabelWidget_0->fn->setPosition(Boot_LabelWidget_0, 0, 315);
    Boot_LabelWidget_0->fn->setSize(Boot_LabelWidget_0, 320, 33);
    Boot_LabelWidget_0->fn->setScheme(Boot_LabelWidget_0, &ScreenSaverScheme);
    Boot_LabelWidget_0->fn->setBackgroundType(Boot_LabelWidget_0, LE_WIDGET_BACKGROUND_NONE);
    Boot_LabelWidget_0->fn->setHAlignment(Boot_LabelWidget_0, LE_HALIGN_CENTER);
    Boot_LabelWidget_0->fn->setString(Boot_LabelWidget_0, (leString*)&string_BootString);
    root0->fn->addChild(root0, (leWidget*)Boot_LabelWidget_0);

    leAddRootWidget(root0, 0);
    leSetLayerColorMode(0, LE_COLOR_MODE_RGB_565);

    showing = LE_TRUE;

    return LE_SUCCESS;
}

void screenUpdate_Boot(void)
{
    root0->fn->setSize(root0, root0->rect.width, root0->rect.height);
}

void screenHide_Boot(void)
{

    leRemoveRootWidget(root0, 0);
    leWidget_Delete(root0);
    root0 = NULL;

    Boot_Panel_0 = NULL;
    Boot_ImageWidget_0 = NULL;
    Boot_LabelWidget_0 = NULL;


    showing = LE_FALSE;
}

void screenDestroy_Boot(void)
{
    if(initialized == LE_FALSE)
        return;

    initialized = LE_FALSE;
}

leWidget* screenGetRoot_Boot(uint32_t lyrIdx)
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


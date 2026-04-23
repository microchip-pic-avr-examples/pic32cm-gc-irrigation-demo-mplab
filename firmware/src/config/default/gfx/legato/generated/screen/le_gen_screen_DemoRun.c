#include "gfx/legato/generated/screen/le_gen_screen_DemoRun.h"

// screen member widget declarations
static leWidget* root0;

leWidget* DemoRun_PanelWidget_0;
leWidget* DemoRun_Panel_0;
leLabelWidget* DemoRun_timeLabel;
leLabelWidget* DemoRun_DeviceFamilyLabel;
leImageWidget* DemoRun_MCHP_Logo;
leLabelWidget* DemoRun_DemoLabel;
leImageWidget* DemoRun_WifiStatus;
leLabelWidget* DemoRun_Sprinkler1Label;
leLabelWidget* DemoRun_Sprinkler1StatusLabel;
leLabelWidget* DemoRun_Sprinkler2Label;
leLabelWidget* DemoRun_Sprinkler2StatusLabel;
leLabelWidget* DemoRun_Sprinkler3Label;
leLabelWidget* DemoRun_Sprinkler3StatusLabel;
leLabelWidget* DemoRun_TouchCalLabel;
leLabelWidget* DemoRun_Zone1_StartTimeLabel;
leLabelWidget* DemoRun_Zone1_RuntimeTitleLabel;
leLabelWidget* DemoRun_Zone1_RuntimeLabel;
leLabelWidget* DemoRun_Zone1_RunTitleLabel;
leLabelWidget* DemoRun_Zone1_RunStatusLabel;
leLabelWidget* DemoRun_Zone1_StartTitle;
leLabelWidget* DemoRun_Zone2_StartTitle;
leLabelWidget* DemoRun_Zone2_StartTimeLabel;
leLabelWidget* DemoRun_Zone2_RuntimeTitleLabel;
leLabelWidget* DemoRun_Zone2_RuntimeLabel;
leLabelWidget* DemoRun_Zone2_RunTitleLabel;
leLabelWidget* DemoRun_Zone2_RunStatusLabel;
leLabelWidget* DemoRun_Zone3_StartTitle;
leLabelWidget* DemoRun_Zone3_StartTimeLabel;
leLabelWidget* DemoRun_Zone3_RuntimeTitleLabel;
leLabelWidget* DemoRun_Zone3_RuntimeLabel;
leLabelWidget* DemoRun_Zone3_RunTitleLabel;
leLabelWidget* DemoRun_Zone3_RunStatusLabel;
leLabelWidget* DemoRun_TimeSetLabel;
leLabelWidget* DemoRun_DayLabel;

static leBool initialized = LE_FALSE;
static leBool showing = LE_FALSE;

leResult screenInit_DemoRun(void)
{
    if(initialized == LE_TRUE)
        return LE_FAILURE;

    initialized = LE_TRUE;

    return LE_SUCCESS;
}

leResult screenShow_DemoRun(void)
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

    DemoRun_PanelWidget_0 = leWidget_New();
    DemoRun_PanelWidget_0->fn->setPosition(DemoRun_PanelWidget_0, 0, 0);
    DemoRun_PanelWidget_0->fn->setSize(DemoRun_PanelWidget_0, 320, 480);
    DemoRun_PanelWidget_0->fn->setScheme(DemoRun_PanelWidget_0, &ScreenSaverScheme);
    root0->fn->addChild(root0, (leWidget*)DemoRun_PanelWidget_0);

    DemoRun_Panel_0 = leWidget_New();
    DemoRun_Panel_0->fn->setPosition(DemoRun_Panel_0, 0, 393);
    DemoRun_Panel_0->fn->setSize(DemoRun_Panel_0, 320, 87);
    DemoRun_Panel_0->fn->setScheme(DemoRun_Panel_0, &WhiteScheme);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Panel_0);

    DemoRun_timeLabel = leLabelWidget_New();
    DemoRun_timeLabel->fn->setPosition(DemoRun_timeLabel, 212, 450);
    DemoRun_timeLabel->fn->setSize(DemoRun_timeLabel, 109, 30);
    DemoRun_timeLabel->fn->setBackgroundType(DemoRun_timeLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_timeLabel->fn->setHAlignment(DemoRun_timeLabel, LE_HALIGN_RIGHT);
    DemoRun_timeLabel->fn->setString(DemoRun_timeLabel, (leString*)&string_TimePlaceHolder);
    root0->fn->addChild(root0, (leWidget*)DemoRun_timeLabel);

    DemoRun_DeviceFamilyLabel = leLabelWidget_New();
    DemoRun_DeviceFamilyLabel->fn->setPosition(DemoRun_DeviceFamilyLabel, 0, 432);
    DemoRun_DeviceFamilyLabel->fn->setSize(DemoRun_DeviceFamilyLabel, 320, 20);
    DemoRun_DeviceFamilyLabel->fn->setBackgroundType(DemoRun_DeviceFamilyLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_DeviceFamilyLabel->fn->setHAlignment(DemoRun_DeviceFamilyLabel, LE_HALIGN_CENTER);
    DemoRun_DeviceFamilyLabel->fn->setString(DemoRun_DeviceFamilyLabel, (leString*)&string_ProductName);
    root0->fn->addChild(root0, (leWidget*)DemoRun_DeviceFamilyLabel);

    DemoRun_MCHP_Logo = leImageWidget_New();
    DemoRun_MCHP_Logo->fn->setPosition(DemoRun_MCHP_Logo, 0, 393);
    DemoRun_MCHP_Logo->fn->setSize(DemoRun_MCHP_Logo, 320, 40);
    DemoRun_MCHP_Logo->fn->setScheme(DemoRun_MCHP_Logo, &WhiteScheme);
    DemoRun_MCHP_Logo->fn->setBackgroundType(DemoRun_MCHP_Logo, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_MCHP_Logo->fn->setBorderType(DemoRun_MCHP_Logo, LE_WIDGET_BORDER_NONE);
    DemoRun_MCHP_Logo->fn->setImage(DemoRun_MCHP_Logo, (leImage*)&mchpLogo_small);
    root0->fn->addChild(root0, (leWidget*)DemoRun_MCHP_Logo);

    DemoRun_DemoLabel = leLabelWidget_New();
    DemoRun_DemoLabel->fn->setPosition(DemoRun_DemoLabel, 0, 3);
    DemoRun_DemoLabel->fn->setSize(DemoRun_DemoLabel, 273, 40);
    DemoRun_DemoLabel->fn->setScheme(DemoRun_DemoLabel, &ScreenSaverScheme);
    DemoRun_DemoLabel->fn->setBackgroundType(DemoRun_DemoLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_DemoLabel->fn->setHAlignment(DemoRun_DemoLabel, LE_HALIGN_CENTER);
    DemoRun_DemoLabel->fn->setString(DemoRun_DemoLabel, (leString*)&string_DemoTitle);
    root0->fn->addChild(root0, (leWidget*)DemoRun_DemoLabel);

    DemoRun_WifiStatus = leImageWidget_New();
    DemoRun_WifiStatus->fn->setPosition(DemoRun_WifiStatus, 275, 3);
    DemoRun_WifiStatus->fn->setSize(DemoRun_WifiStatus, 40, 40);
    DemoRun_WifiStatus->fn->setBackgroundType(DemoRun_WifiStatus, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_WifiStatus->fn->setBorderType(DemoRun_WifiStatus, LE_WIDGET_BORDER_NONE);
    DemoRun_WifiStatus->fn->setImage(DemoRun_WifiStatus, (leImage*)&WifiOffline);
    root0->fn->addChild(root0, (leWidget*)DemoRun_WifiStatus);

    DemoRun_Sprinkler1Label = leLabelWidget_New();
    DemoRun_Sprinkler1Label->fn->setPosition(DemoRun_Sprinkler1Label, 0, 54);
    DemoRun_Sprinkler1Label->fn->setSize(DemoRun_Sprinkler1Label, 257, 32);
    DemoRun_Sprinkler1Label->fn->setScheme(DemoRun_Sprinkler1Label, &SprinklerOff);
    DemoRun_Sprinkler1Label->fn->setString(DemoRun_Sprinkler1Label, (leString*)&string_Sprinkler1);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Sprinkler1Label);

    DemoRun_Sprinkler1StatusLabel = leLabelWidget_New();
    DemoRun_Sprinkler1StatusLabel->fn->setPosition(DemoRun_Sprinkler1StatusLabel, 257, 54);
    DemoRun_Sprinkler1StatusLabel->fn->setSize(DemoRun_Sprinkler1StatusLabel, 63, 32);
    DemoRun_Sprinkler1StatusLabel->fn->setScheme(DemoRun_Sprinkler1StatusLabel, &SprinklerOff);
    DemoRun_Sprinkler1StatusLabel->fn->setHAlignment(DemoRun_Sprinkler1StatusLabel, LE_HALIGN_RIGHT);
    DemoRun_Sprinkler1StatusLabel->fn->setString(DemoRun_Sprinkler1StatusLabel, (leString*)&string_Off);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Sprinkler1StatusLabel);

    DemoRun_Sprinkler2Label = leLabelWidget_New();
    DemoRun_Sprinkler2Label->fn->setPosition(DemoRun_Sprinkler2Label, 0, 163);
    DemoRun_Sprinkler2Label->fn->setSize(DemoRun_Sprinkler2Label, 257, 32);
    DemoRun_Sprinkler2Label->fn->setScheme(DemoRun_Sprinkler2Label, &SprinklerOff);
    DemoRun_Sprinkler2Label->fn->setString(DemoRun_Sprinkler2Label, (leString*)&string_Sprinkler2);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Sprinkler2Label);

    DemoRun_Sprinkler2StatusLabel = leLabelWidget_New();
    DemoRun_Sprinkler2StatusLabel->fn->setPosition(DemoRun_Sprinkler2StatusLabel, 257, 163);
    DemoRun_Sprinkler2StatusLabel->fn->setSize(DemoRun_Sprinkler2StatusLabel, 63, 32);
    DemoRun_Sprinkler2StatusLabel->fn->setScheme(DemoRun_Sprinkler2StatusLabel, &SprinklerOff);
    DemoRun_Sprinkler2StatusLabel->fn->setHAlignment(DemoRun_Sprinkler2StatusLabel, LE_HALIGN_RIGHT);
    DemoRun_Sprinkler2StatusLabel->fn->setString(DemoRun_Sprinkler2StatusLabel, (leString*)&string_Off);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Sprinkler2StatusLabel);

    DemoRun_Sprinkler3Label = leLabelWidget_New();
    DemoRun_Sprinkler3Label->fn->setPosition(DemoRun_Sprinkler3Label, 0, 270);
    DemoRun_Sprinkler3Label->fn->setSize(DemoRun_Sprinkler3Label, 257, 32);
    DemoRun_Sprinkler3Label->fn->setScheme(DemoRun_Sprinkler3Label, &SprinklerOff);
    DemoRun_Sprinkler3Label->fn->setString(DemoRun_Sprinkler3Label, (leString*)&string_Sprinkler3);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Sprinkler3Label);

    DemoRun_Sprinkler3StatusLabel = leLabelWidget_New();
    DemoRun_Sprinkler3StatusLabel->fn->setPosition(DemoRun_Sprinkler3StatusLabel, 257, 270);
    DemoRun_Sprinkler3StatusLabel->fn->setSize(DemoRun_Sprinkler3StatusLabel, 63, 32);
    DemoRun_Sprinkler3StatusLabel->fn->setScheme(DemoRun_Sprinkler3StatusLabel, &SprinklerOff);
    DemoRun_Sprinkler3StatusLabel->fn->setHAlignment(DemoRun_Sprinkler3StatusLabel, LE_HALIGN_RIGHT);
    DemoRun_Sprinkler3StatusLabel->fn->setString(DemoRun_Sprinkler3StatusLabel, (leString*)&string_Off);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Sprinkler3StatusLabel);

    DemoRun_TouchCalLabel = leLabelWidget_New();
    DemoRun_TouchCalLabel->fn->setPosition(DemoRun_TouchCalLabel, 0, 366);
    DemoRun_TouchCalLabel->fn->setSize(DemoRun_TouchCalLabel, 320, 25);
    DemoRun_TouchCalLabel->fn->setVisible(DemoRun_TouchCalLabel, LE_FALSE);
    DemoRun_TouchCalLabel->fn->setScheme(DemoRun_TouchCalLabel, &ScreenSaverScheme);
    DemoRun_TouchCalLabel->fn->setBackgroundType(DemoRun_TouchCalLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_TouchCalLabel->fn->setHAlignment(DemoRun_TouchCalLabel, LE_HALIGN_CENTER);
    DemoRun_TouchCalLabel->fn->setString(DemoRun_TouchCalLabel, (leString*)&string_TouchRecal);
    root0->fn->addChild(root0, (leWidget*)DemoRun_TouchCalLabel);

    DemoRun_Zone1_StartTimeLabel = leLabelWidget_New();
    DemoRun_Zone1_StartTimeLabel->fn->setPosition(DemoRun_Zone1_StartTimeLabel, 75, 93);
    DemoRun_Zone1_StartTimeLabel->fn->setSize(DemoRun_Zone1_StartTimeLabel, 140, 25);
    DemoRun_Zone1_StartTimeLabel->fn->setScheme(DemoRun_Zone1_StartTimeLabel, &ScreenSaverScheme);
    DemoRun_Zone1_StartTimeLabel->fn->setString(DemoRun_Zone1_StartTimeLabel, (leString*)&string_TimePlaceHolder);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone1_StartTimeLabel);

    DemoRun_Zone1_RuntimeTitleLabel = leLabelWidget_New();
    DemoRun_Zone1_RuntimeTitleLabel->fn->setPosition(DemoRun_Zone1_RuntimeTitleLabel, 0, 120);
    DemoRun_Zone1_RuntimeTitleLabel->fn->setSize(DemoRun_Zone1_RuntimeTitleLabel, 114, 28);
    DemoRun_Zone1_RuntimeTitleLabel->fn->setScheme(DemoRun_Zone1_RuntimeTitleLabel, &ScreenSaverScheme);
    DemoRun_Zone1_RuntimeTitleLabel->fn->setString(DemoRun_Zone1_RuntimeTitleLabel, (leString*)&string_LengthString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone1_RuntimeTitleLabel);

    DemoRun_Zone1_RuntimeLabel = leLabelWidget_New();
    DemoRun_Zone1_RuntimeLabel->fn->setPosition(DemoRun_Zone1_RuntimeLabel, 128, 123);
    DemoRun_Zone1_RuntimeLabel->fn->setSize(DemoRun_Zone1_RuntimeLabel, 107, 25);
    DemoRun_Zone1_RuntimeLabel->fn->setScheme(DemoRun_Zone1_RuntimeLabel, &ScreenSaverScheme);
    DemoRun_Zone1_RuntimeLabel->fn->setString(DemoRun_Zone1_RuntimeLabel, (leString*)&string_LengthPlateholderString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone1_RuntimeLabel);

    DemoRun_Zone1_RunTitleLabel = leLabelWidget_New();
    DemoRun_Zone1_RunTitleLabel->fn->setPosition(DemoRun_Zone1_RunTitleLabel, 225, 95);
    DemoRun_Zone1_RunTitleLabel->fn->setSize(DemoRun_Zone1_RunTitleLabel, 84, 25);
    DemoRun_Zone1_RunTitleLabel->fn->setScheme(DemoRun_Zone1_RunTitleLabel, &ScreenSaverScheme);
    DemoRun_Zone1_RunTitleLabel->fn->setBackgroundType(DemoRun_Zone1_RunTitleLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_Zone1_RunTitleLabel->fn->setString(DemoRun_Zone1_RunTitleLabel, (leString*)&string_RunQuestionString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone1_RunTitleLabel);

    DemoRun_Zone1_RunStatusLabel = leLabelWidget_New();
    DemoRun_Zone1_RunStatusLabel->fn->setPosition(DemoRun_Zone1_RunStatusLabel, 225, 120);
    DemoRun_Zone1_RunStatusLabel->fn->setSize(DemoRun_Zone1_RunStatusLabel, 84, 25);
    DemoRun_Zone1_RunStatusLabel->fn->setScheme(DemoRun_Zone1_RunStatusLabel, &ScreenSaverScheme);
    DemoRun_Zone1_RunStatusLabel->fn->setHAlignment(DemoRun_Zone1_RunStatusLabel, LE_HALIGN_CENTER);
    DemoRun_Zone1_RunStatusLabel->fn->setString(DemoRun_Zone1_RunStatusLabel, (leString*)&string_No);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone1_RunStatusLabel);

    DemoRun_Zone1_StartTitle = leLabelWidget_New();
    DemoRun_Zone1_StartTitle->fn->setPosition(DemoRun_Zone1_StartTitle, 0, 86);
    DemoRun_Zone1_StartTitle->fn->setSize(DemoRun_Zone1_StartTitle, 75, 37);
    DemoRun_Zone1_StartTitle->fn->setScheme(DemoRun_Zone1_StartTitle, &ScreenSaverScheme);
    DemoRun_Zone1_StartTitle->fn->setBackgroundType(DemoRun_Zone1_StartTitle, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_Zone1_StartTitle->fn->setString(DemoRun_Zone1_StartTitle, (leString*)&string_StartTimeString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone1_StartTitle);

    DemoRun_Zone2_StartTitle = leLabelWidget_New();
    DemoRun_Zone2_StartTitle->fn->setPosition(DemoRun_Zone2_StartTitle, 0, 195);
    DemoRun_Zone2_StartTitle->fn->setSize(DemoRun_Zone2_StartTitle, 75, 37);
    DemoRun_Zone2_StartTitle->fn->setScheme(DemoRun_Zone2_StartTitle, &ScreenSaverScheme);
    DemoRun_Zone2_StartTitle->fn->setBackgroundType(DemoRun_Zone2_StartTitle, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_Zone2_StartTitle->fn->setString(DemoRun_Zone2_StartTitle, (leString*)&string_StartTimeString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone2_StartTitle);

    DemoRun_Zone2_StartTimeLabel = leLabelWidget_New();
    DemoRun_Zone2_StartTimeLabel->fn->setPosition(DemoRun_Zone2_StartTimeLabel, 75, 202);
    DemoRun_Zone2_StartTimeLabel->fn->setSize(DemoRun_Zone2_StartTimeLabel, 140, 25);
    DemoRun_Zone2_StartTimeLabel->fn->setScheme(DemoRun_Zone2_StartTimeLabel, &ScreenSaverScheme);
    DemoRun_Zone2_StartTimeLabel->fn->setString(DemoRun_Zone2_StartTimeLabel, (leString*)&string_TimePlaceHolder);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone2_StartTimeLabel);

    DemoRun_Zone2_RuntimeTitleLabel = leLabelWidget_New();
    DemoRun_Zone2_RuntimeTitleLabel->fn->setPosition(DemoRun_Zone2_RuntimeTitleLabel, 0, 229);
    DemoRun_Zone2_RuntimeTitleLabel->fn->setSize(DemoRun_Zone2_RuntimeTitleLabel, 114, 28);
    DemoRun_Zone2_RuntimeTitleLabel->fn->setScheme(DemoRun_Zone2_RuntimeTitleLabel, &ScreenSaverScheme);
    DemoRun_Zone2_RuntimeTitleLabel->fn->setString(DemoRun_Zone2_RuntimeTitleLabel, (leString*)&string_LengthString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone2_RuntimeTitleLabel);

    DemoRun_Zone2_RuntimeLabel = leLabelWidget_New();
    DemoRun_Zone2_RuntimeLabel->fn->setPosition(DemoRun_Zone2_RuntimeLabel, 128, 232);
    DemoRun_Zone2_RuntimeLabel->fn->setSize(DemoRun_Zone2_RuntimeLabel, 107, 25);
    DemoRun_Zone2_RuntimeLabel->fn->setScheme(DemoRun_Zone2_RuntimeLabel, &ScreenSaverScheme);
    DemoRun_Zone2_RuntimeLabel->fn->setString(DemoRun_Zone2_RuntimeLabel, (leString*)&string_LengthPlateholderString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone2_RuntimeLabel);

    DemoRun_Zone2_RunTitleLabel = leLabelWidget_New();
    DemoRun_Zone2_RunTitleLabel->fn->setPosition(DemoRun_Zone2_RunTitleLabel, 225, 204);
    DemoRun_Zone2_RunTitleLabel->fn->setSize(DemoRun_Zone2_RunTitleLabel, 84, 25);
    DemoRun_Zone2_RunTitleLabel->fn->setScheme(DemoRun_Zone2_RunTitleLabel, &ScreenSaverScheme);
    DemoRun_Zone2_RunTitleLabel->fn->setBackgroundType(DemoRun_Zone2_RunTitleLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_Zone2_RunTitleLabel->fn->setString(DemoRun_Zone2_RunTitleLabel, (leString*)&string_RunQuestionString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone2_RunTitleLabel);

    DemoRun_Zone2_RunStatusLabel = leLabelWidget_New();
    DemoRun_Zone2_RunStatusLabel->fn->setPosition(DemoRun_Zone2_RunStatusLabel, 225, 229);
    DemoRun_Zone2_RunStatusLabel->fn->setSize(DemoRun_Zone2_RunStatusLabel, 84, 25);
    DemoRun_Zone2_RunStatusLabel->fn->setScheme(DemoRun_Zone2_RunStatusLabel, &ScreenSaverScheme);
    DemoRun_Zone2_RunStatusLabel->fn->setHAlignment(DemoRun_Zone2_RunStatusLabel, LE_HALIGN_CENTER);
    DemoRun_Zone2_RunStatusLabel->fn->setString(DemoRun_Zone2_RunStatusLabel, (leString*)&string_No);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone2_RunStatusLabel);

    DemoRun_Zone3_StartTitle = leLabelWidget_New();
    DemoRun_Zone3_StartTitle->fn->setPosition(DemoRun_Zone3_StartTitle, 0, 302);
    DemoRun_Zone3_StartTitle->fn->setSize(DemoRun_Zone3_StartTitle, 75, 37);
    DemoRun_Zone3_StartTitle->fn->setScheme(DemoRun_Zone3_StartTitle, &ScreenSaverScheme);
    DemoRun_Zone3_StartTitle->fn->setBackgroundType(DemoRun_Zone3_StartTitle, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_Zone3_StartTitle->fn->setString(DemoRun_Zone3_StartTitle, (leString*)&string_StartTimeString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone3_StartTitle);

    DemoRun_Zone3_StartTimeLabel = leLabelWidget_New();
    DemoRun_Zone3_StartTimeLabel->fn->setPosition(DemoRun_Zone3_StartTimeLabel, 75, 309);
    DemoRun_Zone3_StartTimeLabel->fn->setSize(DemoRun_Zone3_StartTimeLabel, 140, 25);
    DemoRun_Zone3_StartTimeLabel->fn->setScheme(DemoRun_Zone3_StartTimeLabel, &ScreenSaverScheme);
    DemoRun_Zone3_StartTimeLabel->fn->setString(DemoRun_Zone3_StartTimeLabel, (leString*)&string_TimePlaceHolder);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone3_StartTimeLabel);

    DemoRun_Zone3_RuntimeTitleLabel = leLabelWidget_New();
    DemoRun_Zone3_RuntimeTitleLabel->fn->setPosition(DemoRun_Zone3_RuntimeTitleLabel, 0, 336);
    DemoRun_Zone3_RuntimeTitleLabel->fn->setSize(DemoRun_Zone3_RuntimeTitleLabel, 114, 28);
    DemoRun_Zone3_RuntimeTitleLabel->fn->setScheme(DemoRun_Zone3_RuntimeTitleLabel, &ScreenSaverScheme);
    DemoRun_Zone3_RuntimeTitleLabel->fn->setString(DemoRun_Zone3_RuntimeTitleLabel, (leString*)&string_LengthString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone3_RuntimeTitleLabel);

    DemoRun_Zone3_RuntimeLabel = leLabelWidget_New();
    DemoRun_Zone3_RuntimeLabel->fn->setPosition(DemoRun_Zone3_RuntimeLabel, 128, 339);
    DemoRun_Zone3_RuntimeLabel->fn->setSize(DemoRun_Zone3_RuntimeLabel, 107, 25);
    DemoRun_Zone3_RuntimeLabel->fn->setScheme(DemoRun_Zone3_RuntimeLabel, &ScreenSaverScheme);
    DemoRun_Zone3_RuntimeLabel->fn->setString(DemoRun_Zone3_RuntimeLabel, (leString*)&string_LengthPlateholderString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone3_RuntimeLabel);

    DemoRun_Zone3_RunTitleLabel = leLabelWidget_New();
    DemoRun_Zone3_RunTitleLabel->fn->setPosition(DemoRun_Zone3_RunTitleLabel, 225, 311);
    DemoRun_Zone3_RunTitleLabel->fn->setSize(DemoRun_Zone3_RunTitleLabel, 84, 25);
    DemoRun_Zone3_RunTitleLabel->fn->setScheme(DemoRun_Zone3_RunTitleLabel, &ScreenSaverScheme);
    DemoRun_Zone3_RunTitleLabel->fn->setBackgroundType(DemoRun_Zone3_RunTitleLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_Zone3_RunTitleLabel->fn->setString(DemoRun_Zone3_RunTitleLabel, (leString*)&string_RunQuestionString);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone3_RunTitleLabel);

    DemoRun_Zone3_RunStatusLabel = leLabelWidget_New();
    DemoRun_Zone3_RunStatusLabel->fn->setPosition(DemoRun_Zone3_RunStatusLabel, 225, 336);
    DemoRun_Zone3_RunStatusLabel->fn->setSize(DemoRun_Zone3_RunStatusLabel, 84, 25);
    DemoRun_Zone3_RunStatusLabel->fn->setScheme(DemoRun_Zone3_RunStatusLabel, &ScreenSaverScheme);
    DemoRun_Zone3_RunStatusLabel->fn->setHAlignment(DemoRun_Zone3_RunStatusLabel, LE_HALIGN_CENTER);
    DemoRun_Zone3_RunStatusLabel->fn->setString(DemoRun_Zone3_RunStatusLabel, (leString*)&string_No);
    root0->fn->addChild(root0, (leWidget*)DemoRun_Zone3_RunStatusLabel);

    DemoRun_TimeSetLabel = leLabelWidget_New();
    DemoRun_TimeSetLabel->fn->setPosition(DemoRun_TimeSetLabel, 236, 398);
    DemoRun_TimeSetLabel->fn->setSize(DemoRun_TimeSetLabel, 79, 29);
    DemoRun_TimeSetLabel->fn->setVisible(DemoRun_TimeSetLabel, LE_FALSE);
    DemoRun_TimeSetLabel->fn->setHAlignment(DemoRun_TimeSetLabel, LE_HALIGN_CENTER);
    DemoRun_TimeSetLabel->fn->setString(DemoRun_TimeSetLabel, (leString*)&string_Set);
    root0->fn->addChild(root0, (leWidget*)DemoRun_TimeSetLabel);

    DemoRun_DayLabel = leLabelWidget_New();
    DemoRun_DayLabel->fn->setPosition(DemoRun_DayLabel, 0, 450);
    DemoRun_DayLabel->fn->setSize(DemoRun_DayLabel, 180, 30);
    DemoRun_DayLabel->fn->setScheme(DemoRun_DayLabel, &WhiteScheme);
    DemoRun_DayLabel->fn->setBackgroundType(DemoRun_DayLabel, LE_WIDGET_BACKGROUND_NONE);
    DemoRun_DayLabel->fn->setString(DemoRun_DayLabel, (leString*)&string_Sunday);
    root0->fn->addChild(root0, (leWidget*)DemoRun_DayLabel);

    leAddRootWidget(root0, 0);
    leSetLayerColorMode(0, LE_COLOR_MODE_RGB_565);

    DemoRun_OnShow(); // raise event

    showing = LE_TRUE;

    return LE_SUCCESS;
}

void screenUpdate_DemoRun(void)
{
    root0->fn->setSize(root0, root0->rect.width, root0->rect.height);

    DemoRun_OnUpdate(); // raise event
}

void screenHide_DemoRun(void)
{
    DemoRun_OnHide(); // raise event


    leRemoveRootWidget(root0, 0);
    leWidget_Delete(root0);
    root0 = NULL;

    DemoRun_PanelWidget_0 = NULL;
    DemoRun_Panel_0 = NULL;
    DemoRun_timeLabel = NULL;
    DemoRun_DeviceFamilyLabel = NULL;
    DemoRun_MCHP_Logo = NULL;
    DemoRun_DemoLabel = NULL;
    DemoRun_WifiStatus = NULL;
    DemoRun_Sprinkler1Label = NULL;
    DemoRun_Sprinkler1StatusLabel = NULL;
    DemoRun_Sprinkler2Label = NULL;
    DemoRun_Sprinkler2StatusLabel = NULL;
    DemoRun_Sprinkler3Label = NULL;
    DemoRun_Sprinkler3StatusLabel = NULL;
    DemoRun_TouchCalLabel = NULL;
    DemoRun_Zone1_StartTimeLabel = NULL;
    DemoRun_Zone1_RuntimeTitleLabel = NULL;
    DemoRun_Zone1_RuntimeLabel = NULL;
    DemoRun_Zone1_RunTitleLabel = NULL;
    DemoRun_Zone1_RunStatusLabel = NULL;
    DemoRun_Zone1_StartTitle = NULL;
    DemoRun_Zone2_StartTitle = NULL;
    DemoRun_Zone2_StartTimeLabel = NULL;
    DemoRun_Zone2_RuntimeTitleLabel = NULL;
    DemoRun_Zone2_RuntimeLabel = NULL;
    DemoRun_Zone2_RunTitleLabel = NULL;
    DemoRun_Zone2_RunStatusLabel = NULL;
    DemoRun_Zone3_StartTitle = NULL;
    DemoRun_Zone3_StartTimeLabel = NULL;
    DemoRun_Zone3_RuntimeTitleLabel = NULL;
    DemoRun_Zone3_RuntimeLabel = NULL;
    DemoRun_Zone3_RunTitleLabel = NULL;
    DemoRun_Zone3_RunStatusLabel = NULL;
    DemoRun_TimeSetLabel = NULL;
    DemoRun_DayLabel = NULL;


    showing = LE_FALSE;
}

void screenDestroy_DemoRun(void)
{
    if(initialized == LE_FALSE)
        return;

    initialized = LE_FALSE;
}

leWidget* screenGetRoot_DemoRun(uint32_t lyrIdx)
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


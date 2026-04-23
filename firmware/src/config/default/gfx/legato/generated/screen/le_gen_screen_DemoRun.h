#ifndef LE_GEN_SCREEN_DEMORUN_H
#define LE_GEN_SCREEN_DEMORUN_H

#include "gfx/legato/legato.h"

#include "gfx/legato/generated/le_gen_scheme.h"
#include "gfx/legato/generated/le_gen_assets.h"

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility
extern "C" {
#endif
// DOM-IGNORE-END

// screen member widget declarations
extern leWidget* DemoRun_PanelWidget_0;
extern leWidget* DemoRun_Panel_0;
extern leLabelWidget* DemoRun_timeLabel;
extern leLabelWidget* DemoRun_DeviceFamilyLabel;
extern leImageWidget* DemoRun_MCHP_Logo;
extern leLabelWidget* DemoRun_DemoLabel;
extern leImageWidget* DemoRun_WifiStatus;
extern leLabelWidget* DemoRun_Sprinkler1Label;
extern leLabelWidget* DemoRun_Sprinkler1StatusLabel;
extern leLabelWidget* DemoRun_Sprinkler2Label;
extern leLabelWidget* DemoRun_Sprinkler2StatusLabel;
extern leLabelWidget* DemoRun_Sprinkler3Label;
extern leLabelWidget* DemoRun_Sprinkler3StatusLabel;
extern leLabelWidget* DemoRun_TouchCalLabel;
extern leLabelWidget* DemoRun_Zone1_StartTimeLabel;
extern leLabelWidget* DemoRun_Zone1_RuntimeTitleLabel;
extern leLabelWidget* DemoRun_Zone1_RuntimeLabel;
extern leLabelWidget* DemoRun_Zone1_RunTitleLabel;
extern leLabelWidget* DemoRun_Zone1_RunStatusLabel;
extern leLabelWidget* DemoRun_Zone1_StartTitle;
extern leLabelWidget* DemoRun_Zone2_StartTitle;
extern leLabelWidget* DemoRun_Zone2_StartTimeLabel;
extern leLabelWidget* DemoRun_Zone2_RuntimeTitleLabel;
extern leLabelWidget* DemoRun_Zone2_RuntimeLabel;
extern leLabelWidget* DemoRun_Zone2_RunTitleLabel;
extern leLabelWidget* DemoRun_Zone2_RunStatusLabel;
extern leLabelWidget* DemoRun_Zone3_StartTitle;
extern leLabelWidget* DemoRun_Zone3_StartTimeLabel;
extern leLabelWidget* DemoRun_Zone3_RuntimeTitleLabel;
extern leLabelWidget* DemoRun_Zone3_RuntimeLabel;
extern leLabelWidget* DemoRun_Zone3_RunTitleLabel;
extern leLabelWidget* DemoRun_Zone3_RunStatusLabel;
extern leLabelWidget* DemoRun_TimeSetLabel;
extern leLabelWidget* DemoRun_DayLabel;

// screen lifecycle functions
// DO NOT CALL THESE DIRECTLY
leResult screenInit_DemoRun(void); // called when Legato is initialized
leResult screenShow_DemoRun(void); // called when screen is shown
void screenHide_DemoRun(void); // called when screen is hidden
void screenDestroy_DemoRun(void); // called when Legato is destroyed
void screenUpdate_DemoRun(void); // called when Legato is updating

leWidget* screenGetRoot_DemoRun(uint32_t lyrIdx); // gets a root widget for this screen

// Screen Events:
void DemoRun_OnShow(void); // called when this screen is shown
void DemoRun_OnHide(void); // called when this screen is hidden
void DemoRun_OnUpdate(void); // called when this screen is updated

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif // LE_GEN_SCREEN_DEMORUN_H

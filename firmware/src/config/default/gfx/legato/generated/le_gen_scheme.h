#ifndef LEGATO_INIT_SCHEME_H
#define LEGATO_INIT_SCHEME_H

#include "gfx/legato/legato.h"

extern const leScheme WhiteScheme;
extern const leScheme RedScheme;
extern const leScheme GreenScheme;
extern const leScheme BlueScheme;
extern const leScheme ScreenSaverScheme;
extern const leScheme YellowScheme;
extern const leScheme GrayScheme;
extern const leScheme SprinklerOn;
extern const leScheme SprinklerStdby;
extern const leScheme SprinklerOff;
extern const leScheme SprinklerError;
extern const leScheme SprinklerEdit;
extern const leScheme SprinklerManual;

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility
extern "C" {
#endif
// DOM-IGNORE-END

void legato_initialize_schemes(void);

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif // LEGATO_INIT_SCHEME_H

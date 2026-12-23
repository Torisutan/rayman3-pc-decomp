#ifndef __GAM_CAPS_H__
#define __GAM_CAPS_H__

struct tdstEngineObject_;

unsigned int fn_ulGetCapabilities(struct tdstEngineObject_* _p_stObject);
void fn_vAddCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);
void fn_vChangeCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities, int lValue);
void fn_vSubCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);
void fn_vSetCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);

#endif

#ifndef __GAM_HITPTS_H__
#define __GAM_HITPTS_H__

struct tdstEngineObject_;

unsigned char fn_ucGetHitPointsMax(struct tdstEngineObject_* _p_stObject);
unsigned char fn_ucSubHitPoints(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
unsigned char fn_ucSubHitPointsMax(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
void fn_vAddHitPoints(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
void fn_vAddHitPointsMax(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
void fn_vSetHitPoints(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
void fn_vSetHitPointsInit(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
void fn_vSetHitPointsMax(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue);
void fn_vSetHitPointsMaxToMaxValue(struct tdstEngineObject_* _p_stObject);
void fn_vSetHitPointsToMaxValue(struct tdstEngineObject_* _p_stObject);
unsigned char fn_ucGetHitPoints(struct tdstEngineObject_* _p_stObject);

#endif

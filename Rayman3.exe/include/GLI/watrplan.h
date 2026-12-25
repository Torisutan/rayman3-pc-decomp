#ifndef __GLI_WATRPLAN_H__
#define __GLI_WATRPLAN_H__

struct MTH3D_tdstVector_;

extern char g_cSinusEffectState;

void GLI_vRestoreSinusContext(void);
void GLI_vSaveSinusContext(void);
void GLI_vSetSinEffetBase(float);
char GLI_fn_SinusEffect_vGetFlag(void);
void GLI_fn_SinusEffect_vSetAmplitude(struct MTH3D_tdstVector_* _p_stAmpVector);
void GLI_fn_SinusEffect_vSetFlag(char _cFlag);
void GLI_fn_SinusEffect_vSetState(char _cState);
void GLI_vSetSinusEffectOnRLIAmp(float xRed, float xGreen, float xBlue);
void GLI_vSetSinusEffectOnRLIBase(float xRed, float xGreen, float xBlue);
void GLI_vUpdateEffectData(unsigned int _ulDeltaT);
void GLI_vInitWaterplaneModule(void);
char GLI_fn_SinusEffect_cIsSecondViewportAffected(void);
char GLI_fn_SinusEffect_vGetState(void);

#define C_SinusEffect_cAffectSecondViewPort	1
#define C_SinusEffect_cUseZFactor			2

#endif

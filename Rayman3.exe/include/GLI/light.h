#ifndef __GLI_LIGHT_H__
#define __GLI_LIGHT_H__

#include "GEO/color.h"

struct GEO_tdstColor_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstLight_;
struct MAT_tdstTransformation_;

struct tdstFogParams_ {
    float xDepthStart;
    float xDepthEnd;
    float xInfinite;
    float xBlendStart;
    float xBlendEnd;
    struct GEO_tdstColor_ stColor;
};

extern char GLI_cGlobalFogIsOn;
extern unsigned char GLI_g_bSaveFog;
extern struct tdstFogParams_ GLI_g_stSaveFog;
extern struct GEO_tdstColor_ GLI_stFogColor;
extern float GLI_xFogBlendFar;
extern float GLI_xFogBlendNear;
extern float GLI_xFogFar;
extern float GLI_xFogInfinite;
extern float GLI_xFogNear;

void GLI_vSetLightNearFar(struct GLI_tdstLight_*, float, float);
void GLI_xSetLightColor(struct GLI_tdstLight_*, struct GEO_tdstColor_*);
void GLI_xSetLightState(struct GLI_tdstLight_* p_stLight, long lOnOff);
unsigned short GLI_lGetLightType(struct GLI_tdstLight_* p_stLight);
void GLI_vCopyLight(struct GLI_tdstLight_* p_stDest, struct GLI_tdstLight_* p_stSrc);
void GLI_vGetLightAlphas(struct GLI_tdstLight_* p_stLight, float* p_xLittleAlpha, float* p_xBigAlpha);
void GLI_vRemoveLightForInit(struct GLI_tdstLight_* p_stLight, unsigned int eUserFlags);
void GLI_vSetLightAlphas(struct GLI_tdstLight_* p_stLight, float xLittleAlpha, float xBigAlpha);
void GLI_vStoreLightForInit(struct GLI_tdstLight_* p_stLight, unsigned int eUserFlags);
void GLI_xCreateLight(struct GLI_tdstLight_** h_stLight, int lTypeOfLight);
void GLI_xSetLightMatrix(struct GLI_tdstLight_* p_stLight, struct MAT_tdstTransformation_* p_stMatrix);
void GLI_xGetLightBackgroundColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
float GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetNear(struct GLI_tdstLight_* p_stLight);
unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_* p_stLight);
void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_* p_stVpt, struct GLI_tdstLight_* p_stLight);
void GLI_vClearListOfLightInViewport(void);
void GLI_vFogOff(void);
void GLI_vFogOn(void);
void GLI_vPopLightsInViewport(int lUnused, unsigned int lNbLightsToPop);
void GLI_vResetTableOfActiveLightsForChar(char _cValue);
void GLI_vSetFog2(float xBlendNear, float xNear, float xBlendFar, float xFar, float xInfinite, struct GEO_tdstColor_* p_stColor);
void GLI_xGetLightColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
void GLI_xSetViewportLightsOnOff(unsigned char bOnOff);

#define GLI_C_lAmbientLight					4
#define GLI_C_lFogLight 6
#define GLI_C_lHotSpotLight					3
#define GLI_C_lMaxFog 16
#define GLI_C_lParallelLight				1
#define GLI_C_lParallelLight_With_Limit		5
#define GLI_C_lSphericalLight				2

#endif

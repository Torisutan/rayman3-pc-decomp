#ifndef __SCT_SECTDRAW_H__
#define __SCT_SECTDRAW_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"
#include "AI/AIGame/Procedur.h"

struct GEO_tdstColor_;
struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct GLI_tdstZBufferForLight_ {
    int lSizeX;
    int lSizeY;
    float fCoefX;
    float fCoefY;
    int p_stZBufferMap;
    int p_stMiddleZBufferMap;
};

struct GLI_tdstLight_ {
    char b_lOnOff;
    long bThisLightIsZBuffered;
    short lTypeOfLight;
    float xFar;
    float xNear;
    float xLittleAlpha;
    float xBigAlpha;
    float xLittleTangent;
    float xBigTangent;
    float a3_xAttenuation[3];
    struct MAT_tdstTransformation_ stMatrix;
    struct GLI_tdstZBufferForLight_ stZBuffer;
    struct GEO_tdstColor_ stColor;
    long lUnknown_AC;
    unsigned char bValid;
    unsigned char ucObjectLighted;
    unsigned char bIsPainting;
    unsigned char ucIsAlpha;
    struct MTH3D_tdstVector_ xInter_Min_Pos;
    struct MTH3D_tdstVector_ xExter_Min_Pos;
    struct MTH3D_tdstVector_ xInter_Max_Pos;
    struct MTH3D_tdstVector_ xExter_Max_Pos;
    struct MTH3D_tdstVector_ xCenterBox;
    float xRadius;
    float xIntensity_Min;
    float xIntensity_Max;
    struct GEO_tdstColor_ stBackgroundColor;
    long bCreatesShadows;
};

struct SECT_tdstListOfStaticLights_ {
    struct GLI_tdstLight_* hStaticLights;
    struct SECT_tdstListOfStaticLights_* hNextBrotherSLk;
};

extern unsigned short SECT_g_uwActiveSectorList_NumberOfElements;
extern unsigned int g_bDisplayingActors;
extern struct HIE_tdstSuperObject_* g_pActorBeingDisplayed;

unsigned short GLI_lGetLightType(struct GLI_tdstLight_* p_stLight);
void GLIPS2_vPrepareDisplay(struct GLD_tdstViewportAttributes_* p_stVpt);
float GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetNear(struct GLI_tdstLight_* p_stLight);
unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_* p_stLight);
void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_* p_stVpt, struct GLI_tdstLight_* p_stLight);
void GLI_vResetTableOfActiveLightsForChar(char _cValue);
void GLI_vSetFog2(float xBlendNear, float xNear, float xBlendFar, float xFar, float xInfinite, struct GEO_tdstColor_* p_stColor);
void GLI_xGetLightColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
int SCT_fn_lSendSectorToViewportStatic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);
void SCT_fn_vSendSectorToViewportDynamic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask, int _lCullingResult);
void SCT_vClearCop0Register24(void);
void SCT_vClearCop0Register24Sync(void);
void SECT_fn_vAddSectorInList(struct HIE_tdstSuperObject_* _hSectorSO);
void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector);
void SECT_fn_vSendDynamicLightsOfASector();
void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector);

#endif

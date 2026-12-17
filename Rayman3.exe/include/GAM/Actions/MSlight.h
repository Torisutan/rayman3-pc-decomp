#ifndef __GAM_ACTIONS_MSLIGHT_H__
#define __GAM_ACTIONS_MSLIGHT_H__

#include "MTH/MTH3d.h"
#include "Mat/matsprot.h"
#include "AI/AIGame/Procedur.h"
#include "GAM/Objinit.h"

struct GEO_tdstColor_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct SECT_tdstListOfDNMLights_;
struct tdstEngineObject_;

struct GLI_tdstZBufferForLight_ {
    int lSizeX;
    int lSizeY;
    float fCoefX;
    float fCoefY;
    int p_stZBufferMap;
    int p_stMiddleZBufferMap;
};

struct GLI_tdstLight_ {
    int b_lOnOff;
    int bThisLightIsZBuffered;
    int lTypeOfLight;
    float xFar;
    float xNear;
    float xLittleAlpha;
    float xBigAlpha;
    float xLittleTangent;
    float xBigTangent;
    struct MAT_tdstTransformation_ stMatrix;
    struct GEO_tdstColor_ stColor;
    float SqNear;
    float SqFar;
    float OOSqDiv;
    struct GLI_tdstZBufferForLight_ stZBuffer;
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
    int bCreatesShadows;
};

struct tdstMSLight_ {
    unsigned char bLocalLight;
    unsigned char bOnlyLocalLight;
    unsigned char bGiroPhare;
    unsigned char bPulsing;
    struct MTH3D_tdstVector_ stOffsetVect;
    struct MTH3D_tdstVector_ stAngle;
    float xStepGiro;
    float xStepPulse;
    float xMaxRangePulse;
    float xGiroAngle;
    struct GLI_tdstLight_* p_stLight;
    struct GEO_tdstGeometricObject_* p_stVisuLight;
    struct SECT_tdstListOfDNMLights_* hLightInSector;
    unsigned char ucNbRLIUse;
    unsigned char ucFirstRLI;
    unsigned char ucSecondRLI;
    float ucBlendPercent;
};

extern unsigned char g_bShowLight;

float atanf(float);
void GLI_xSetMaterialColor(struct GLI_tdstMaterial_* hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_vCopyLight(struct GLI_tdstLight_* p_stDest, struct GLI_tdstLight_* p_stSrc);
void GLI_vGetLightAlphas(struct GLI_tdstLight_* p_stLight, float* p_xLittleAlpha, float* p_xBigAlpha);
void GLI_vRemoveLightForInit(struct GLI_tdstLight_* p_stLight, unsigned short eUserFlags);
void GLI_vSetLightAlphas(struct GLI_tdstLight_* p_stLight, float xLittleAlpha, float xBigAlpha);
void GLI_vSetLightNearFar(struct GLI_tdstLight_* p_stLight, float xNear, float xFar);
void GLI_vStoreLightForInit(struct GLI_tdstLight_* p_stLight, unsigned int eUserFlags);
void GLI_xCreateLight(struct GLI_tdstLight_** h_stLight, int lTypeOfLight);
void GLI_xSetLightColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
void GLI_xSetLightMatrix(struct GLI_tdstLight_* p_stLight, struct MAT_tdstTransformation_* p_stMatrix);
struct GLI_tdstLight_* HIE_fn_hGetSuperObjectLight(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_bMSLightGetGiroPhare(struct tdstMSLight_* h_MSLight);
unsigned char fn_bMSLightGetLocalLight(struct tdstMSLight_* h_MSLight);
unsigned char fn_bMSLightGetOnlyLocalLight(struct tdstMSLight_* h_MSLight);
unsigned char fn_bMSLightGetPulse(struct tdstMSLight_* h_MSLight);
int fn_hMSLightGetLightNodeInSector(struct tdstMSLight_* _hMSLight);
struct GEO_tdstGeometricObject_* fn_pCreateCone(float xS, float yS, float zS, float xRadius);
struct GLI_tdstLight_* fn_p_stMSLightGetLight(struct tdstMSLight_* h_MSLight);
unsigned char fn_ucGetNumberOfRLIFromCharacter(struct HIE_tdstSuperObject_* hSprObj, unsigned char* p_ucIndex1, unsigned char* p_ucIndex2, float* p_xPercent);
unsigned char fn_ucMSLightGetOnOff(struct tdstMSLight_* h_MSLight);
unsigned int fn_ulDynamSizeOf(void);
unsigned int fn_ulLightSizeOf(void);
void fn_vLightAlloc(struct tdstEngineObject_* p_stObject);
void fn_vLightCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vLightDesinit(struct tdstEngineObject_* p_stObject);
void fn_vLightFree(struct tdstEngineObject_* p_stObject);
void fn_vLightInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMSLightSetBigAlpha(struct tdstMSLight_* h_MSLight, float xBigAlpha);
void fn_vMSLightSetColorRGBA(struct tdstMSLight_* h_MSLight, float xR, float xG, float xB, float xA);
void fn_vMSLightSetGiroPhare(struct tdstMSLight_* h_MSLight, unsigned char bOnOff, float xStep);
void fn_vMSLightSetLittleAlpha(struct tdstMSLight_* h_MSLight, float xLittleAlpha);
void fn_vMSLightSetLocalLight(struct tdstMSLight_* h_MSLight, unsigned char bLocalLight);
void fn_vMSLightSetNearFar(struct tdstMSLight_* h_MSLight, float xNear, float xFar);
void fn_vMSLightSetOnOff(struct tdstMSLight_* h_MSLight, unsigned char ucOnOff);
void fn_vMSLightSetOnlyLocalLight(struct tdstMSLight_* h_MSLight, unsigned char bOnlyLocalLight);
void fn_vMSLightSetPulse(struct tdstMSLight_* h_MSLight, unsigned char bOnOff, float xStep, float xMaxRange);
void fn_vMSLightSetRLIParameter(struct tdstMSLight_* hMSLight, int lNbRLI, int lIndex1, int lIndex2, int lPercent);
void fn_vMSLightSetTypeOfLight(struct tdstMSLight_* h_MSLight, unsigned short lTypeOfLight);
void fn_vUpdateLight(struct HIE_tdstSuperObject_* hSupObject);
float fn_xComputeAngleOfPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso);

#endif

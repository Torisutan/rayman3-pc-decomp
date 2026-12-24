#ifndef __GLI_SPECIF_LIGHT_ST_H__
#define __GLI_SPECIF_LIGHT_ST_H__

#include "GEO/color.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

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
    unsigned short lTypeOfLight;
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

#endif

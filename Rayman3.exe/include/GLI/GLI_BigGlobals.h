#ifndef __GLI_GLI_BIGGLOBALS_H__
#define __GLI_GLI_BIGGLOBALS_H__

#include "GEO/color.h"
#include "GLI/proj.h"
#include "MTH/MTH3d.h"
#include "MAT/matsprot.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct tdstFogParams_;

#define GLI_C_lMaxVertexPerObject 5000

struct GLI_tdstAligned2DVector_ {
    float xX;
    float xY;
    float xOoZ;
    unsigned int ulPackedColor;
};

struct GLI_tdst2DUVValues_ {
    float xU;
    float xV;
};

struct GLI_tdstInternalGlobalValuesFor3dEngine_ {
    struct GLD_tdstViewportAttributes_* p_stVpt;
    struct GEO_tdstGeometricObject_* p_stObj;
    int lDrawModeMask;
    int lCurrentDrawMask;
    int GLD_RenderingCounter;
    int lClippingModeMask;
    struct MTH3D_tdstVector_ stCenterOfCurrentBoundingSphere;
    float stRadiusOfCurrentBoundingSphere;

    struct GLI_tdstAligned3DVector_ GLI_TurnedScaledDisplecedPoint[GLI_C_lMaxVertexPerObject];
    struct GLI_tdstAligned2DVector_ GLI_ScreenPoint[GLI_C_lMaxVertexPerObject];
    float GLI_aDEF_xWaterPlaneDepth[(GLI_C_lMaxVertexPerObject >> 1) - 8];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLID[GLI_C_lMaxVertexPerObject];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLIS[GLI_C_lMaxVertexPerObject];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLIA;
    struct GLI_tdst2DUVValues_ GLI_aDEF_stEnvUV[GLI_C_lMaxVertexPerObject];

    struct GEO_tdstColor_ GLI_stColorsAdd;
    struct GEO_tdstColor_ GLI_stColorsMul;
    void* pvUnknown_5A588;
    struct GLI_tdstTexture_* p_stUnknown_5A58C;
    void* pvUnknown_5A590;
    void* pvUnknown_5A594;
    struct MAT_tdstTransformation_* gs_st_CameraMatrix;
    struct MAT_tdstTransformation_* gs_st_CurrentMatrix;
    struct MAT_tdstTransformation_ gs_st_CurrentMatrixInverted;
    struct MAT_tdstTransformation_ gs_st_CurrentMatrixMultiplyedWithCameraMatrix;

    struct GLI_tdstMaterial_* hCurrentMaterial;
    struct GLI_tdstCamera_* p_stCurrentCamera;
    int xWaterPlaneDistance;
    struct GLI_tdstAligned3DVector_ stWaterPlanNormale;
    unsigned int ulColorInitForSprite;
    void* pvUnknown_5A668;
    void* pvUnknown_5A66C;
    void* pvUnknown_5A670;
    float a4_a4_fUnknown_5A674[4][4];

    struct tdstFogParams_* p_stActiveFog;
    struct tdstFogParams_* p_stLastComputedFog;
    int xFogIsOn;
    int xTextureDontAcceptFog;

    int lAMirrorIsDetected;
    int bDrawMirrorSymetric;
    int lDisplayMenuIsDetected;

    float xGlobalAlpha;
    int lUnknown_5A6D4;
    int lUnknown_5A6D8;
    short wUnknown_5A6DC;
    int lUnknown_5A6E0;
    int lUnknown_5A6E4;
};

extern struct GLI_tdstInternalGlobalValuesFor3dEngine_* GLI_BIG_GLOBALS;

#endif

#ifndef __GLI_CAMERA_H__
#define __GLI_CAMERA_H__

#include "GLI/vertex.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct GLD_tdstViewportAttributes_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GLI_tdstCamera_ {
    int lCameraMode;
    struct MAT_tdstTransformation_ stMatrix;
    float xAlphaX;
    float xAlphaY;
    float xNear;
    float xFar;
    float xScreen;
    struct GLI_tdst2DVertex_ stScale;
    struct GLI_tdst2DVertex_ stTrans;
    float xXProjectionRatio;
    float xYProjectionRatio;
    struct MTH3D_tdstVector_ stNormPlaneLeft;
    float xDistPlaneLeft;
    struct MTH3D_tdstVector_ stNormPlaneRight;
    float xDistPlaneRight;
    struct MTH3D_tdstVector_ stNormPlaneUp;
    float xDistPlaneUp;
    struct MTH3D_tdstVector_ stNormPlaneDown;
    float xDistPlaneDown;
    float xRatio;
    unsigned char ucCameraTransparency;
    float xTranspDist;
    unsigned char bCameraIsMirrored;
};

void GLI_vGet3DVertexFromScreenPos(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stPos3D, float xRatioX, float xRatioY, float xSize);
void GLI_xAdjustCameraToViewport(short hDev, short hVP, struct GLI_tdstCamera_* p_stCamera);
void GLI_xCreateCamera(struct GLI_tdstCamera_** p_stCam, int lSize);
void GLI_xGetCameraMatrix(struct GLI_tdstCamera_* pCam, struct MAT_tdstTransformation_* pMat);
void GLI_xGetViewportCamera(short hDev, short hVP, struct GLI_tdstCamera_** p_stCamera);
void GLI_xSetCameraAspectAndRatio(struct GLI_tdstCamera_* p_stCam, float fAspect, float fRatio);
void GLI_xSetCameraMatrix(struct GLI_tdstCamera_* pCam, struct MAT_tdstTransformation_* pMat);
void GLI_xSetCameraNearFar(struct GLI_tdstCamera_* p_stCam, float fNear, float fFar);
void GLI_xSetCameraRatio(struct GLI_tdstCamera_* p_stCamera, float fRatio);
void GLI_xSetViewportCamera(short hDev, short hVP, struct GLI_tdstCamera_* p_stCamera);
void GLI_xGetCameraAspectAndRatio(struct GLI_tdstCamera_* p_stCam, float* p_xAlphaX, float* p_xRatio);

#define GLI_C_lIsoCamWithDistorsion     100
#define GLI_C_lIsoCamWithoutDistorsion  101
#define GLI_C_lPersCamWithDistorsion    102
#define GLI_C_lPersCamWithoutDistorsion 103

#endif

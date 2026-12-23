#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "GLI.h"
#include "IPT.h"

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneNear;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneDown;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneUp;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneRight;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneLeft;

#define M_Min(a, b) (((a) < (b)) ? (a) : (b))

#define M_Max(a, b) (((a) > (b)) ? (a) : (b))

__inline unsigned char MAT_M_bTransformHasScale(struct MAT_tdstTransformation_* _hTransform)
{
    return _hTransform->eType == MAT_eTransform_Scale || _hTransform->eType == MAT_eTransform_Zoom
        || _hTransform->eType == MAT_eTransform_RotationScale || _hTransform->eType == MAT_eTransform_RotationZoom
        || _hTransform->eType == MAT_eTransform_ComplexRotationScale;
}

void GEO_xInitGEOError(void)
{
    if (g_ucGEOModuleId == 255)
        g_ucGEOModuleId = Erm_fn_ucInitErrMsg();
    GLI_vSignalCurrentMemoryChannel(255);
}

void GEO_vSetZFar(float _xZ)
{
    GEO_g_xZFar = _xZ;
}

float GEO_xGetZFarTransparencyZone(void)
{
    return GEO_g_xZFarTransparencyZone;
}

void GEO_vSetZFarTransparencyZone(float _xZ)
{
    GEO_g_xZFarTransparencyZone = _xZ;
    if (_xZ)
        GEO_g_xOoZFarTransparencyZone = 1.0f / _xZ;
}

float GEO_xGetZFarTransparencyLevel(void)
{
    return GEO_g_xZFarTransparencyLevel;
}

void GEO_xReinitZFarTransparencyLevel(void)
{
    GEO_g_xZFarTransparencyLevel = 1.0f;
}

void GEO_fn_vComputeCameraParametersForCulling(struct GLD_tdstViewportAttributes_* p_stVpt, float _xZFar)
{
    struct GLI_tdstCamera_* hCamera;
    struct MAT_tdstTransformation_ stMatrixInverse;

    hCamera = *(struct GLI_tdstCamera_**)p_stVpt->p_vSpecificToXD;

    MAT_fn_vInvertRotation(&stMatrixInverse, &hCamera->stMatrix);

    gs_stCameraPosInGlobal.xX = 0.0f; gs_stCameraPosInGlobal.xY = 0.0f; gs_stCameraPosInGlobal.xZ = -1.0f;
    MAT_fn_vApplyOnVector(&gs_stGlobalNormPlaneNear, &stMatrixInverse, &gs_stCameraPosInGlobal);

    MTH3D_M_vCopyVector(&gs_stCameraPosInGlobal, &stMatrixInverse.stTransformMatrix.stCol_3);

    MAT_fn_vApplyOnVector(&gs_stGlobalNormPlaneLeft, &stMatrixInverse, &hCamera->stNormPlaneRight);

    MAT_fn_vApplyOnVector(&gs_stGlobalNormPlaneRight, &stMatrixInverse, &hCamera->stNormPlaneLeft);

    MAT_fn_vApplyOnVector(&gs_stGlobalNormPlaneUp, &stMatrixInverse, &hCamera->stNormPlaneUp);

    MAT_fn_vApplyOnVector(&gs_stGlobalNormPlaneDown, &stMatrixInverse, &hCamera->stNormPlaneDown);

    GEO_g_xZFar = _xZFar;
}

long GEO_lCullingSphereNoMMM(
    struct GLD_tdstViewportAttributes_ *p_stVpt,
    struct MTH3D_tdstVector_        *p_stShereCenter,
    MTH_tdxReal              xRadius,
    struct MAT_tdstTransformation_ *p_stMatrix,
    long                     _lCullingresult)
{
    return GEO_lMainCullingSphere(
        p_stVpt, p_stShereCenter, xRadius,
        HIE_hRetrieveCurrentMatrix(), p_stMatrix, _lCullingresult);
}

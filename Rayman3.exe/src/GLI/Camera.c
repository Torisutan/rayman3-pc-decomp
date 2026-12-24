#include "GLI.h"
#include "GAM.h"
#include "GEO.h"
#include "GLD.h"

void GLI_xAdjustCameraToViewport2 ( struct GLD_tdstDeviceAttributes_ *p_stDev, struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstCamera_ *p_stCam ) ;
static struct GLI_tdstCamera_ *p_stCamAntiBug;

void GLI_xCreateCamera(struct GLI_tdstCamera_ **p_stCam, int lCameraMode)
{
    *p_stCam = (struct GLI_tdstCamera_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstCamera_), 0);
    if (*p_stCam != NULL)
    {
        (*p_stCam)->lCameraMode = lCameraMode;
        switch ((*p_stCam)->lCameraMode)
        {
            case GLI_C_lIsoCamWithDistorsion:
            case GLI_C_lIsoCamWithoutDistorsion:
                (*p_stCam)->xAlphaX = 1.0f;
                (*p_stCam)->xAlphaY = 1.0f;
                break;
            case GLI_C_lPersCamWithDistorsion:
            case GLI_C_lPersCamWithoutDistorsion:
                (*p_stCam)->xAlphaX = 0.7853982f;
                (*p_stCam)->xAlphaY = 0.7853982f;
                break;
        }
        (*p_stCam)->xNear = 0.25f;
        (*p_stCam)->xFar = 10000.0f;
        (*p_stCam)->xRatio = (*p_stCam)->xAlphaY / (*p_stCam)->xAlphaX;
    }
}

void GLI_xAdjustCameraToViewport( GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, struct GLI_tdstCamera_ *p_stCam )
{
	struct GLD_tdstDeviceAttributes_        stDevAttrib;
	struct GLD_tdstViewportAttributes_ stViewAttrib;

	if ( !GLD_bGetDeviceAttributes( hDevice, &stDevAttrib ) )
		return;

	if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
		return;

	if( p_stCam == NULL )
		p_stCam = p_stCamAntiBug;
	else
		p_stCamAntiBug = p_stCam;

	GLI_xAdjustCameraToViewport2( &stDevAttrib, &stViewAttrib, p_stCam );
}

void FUN_0047c1c0(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stResult, float xX, float xY, float xDepth)
{
    struct MAT_tdstTransformation_ stMatrix;
    struct MAT_tdstTransformation_ stInvMatrix;
    struct MTH3D_tdstVector_ stVertex;
    struct GLI_tdst2DVertex_ stScreen;
    struct GLI_tdstCamera_ *p_stCam;
    float xWidth, xRatio, xScreen, xInvDepth;

    xWidth = (float)p_stVpt->dwWidth;
    xRatio = xWidth / 640.0f;
    stScreen.xX = xX * 640.0f;
    stScreen.xY = xY * 480.0f;
    p_stCam = ((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam;
    switch (p_stCam->lCameraMode)
    {
    case GLI_C_lIsoCamWithDistorsion:
    case GLI_C_lIsoCamWithoutDistorsion:
        xScreen = 0.1f;
        break;
    case GLI_C_lPersCamWithDistorsion:
    case GLI_C_lPersCamWithoutDistorsion:
        xScreen = xWidth * p_stCam->xScreen / 640.0f;
        break;
    default:
        p_stResult->xX = p_stResult->xY = p_stResult->xZ = MTH_C_ZERO;
        return;
    }
    if (xDepth != 0.0)
    {
        xInvDepth = 1.0f / xDepth;
        stVertex.xX = (stScreen.xX - 320.0f) / p_stCam->stScale.xX * xInvDepth;
        stVertex.xY = (stScreen.xY - 240.0f) / p_stCam->stScale.xY * xInvDepth;
        stVertex.xZ = (xDepth + 1.0f) * xInvDepth * xScreen / (xRatio * xRatio);
    }
    else
    {
        stVertex.xX = (stScreen.xX - 320.0f) / p_stCam->stScale.xX;
        stVertex.xY = (stScreen.xY - 240.0f) / p_stCam->stScale.xY;
        stVertex.xZ = 0.0f;
    }
    GLI_xGetCameraMatrix(p_stCam, &stMatrix);
    MAT_fn_vInvert(&stInvMatrix, &stMatrix);
    MAT_fn_vApplyOnVertex(p_stResult, &stInvMatrix, &stVertex);
}

void GLI_vCopyCamera ( struct GLI_tdstCamera_ *p_stCamDest ,struct GLI_tdstCamera_ *p_stCamSource )
{
    memcpy(p_stCamDest, p_stCamSource, sizeof(struct GLI_tdstCamera_));
}

void GLI_xSetCameraNearFar(struct GLI_tdstCamera_* p_stCam, float xNear, float xFar)
{
    p_stCam->xNear = 0.25f;
    if (xFar == 0.0f)
        p_stCam->xFar = 100000.0f;
    else
        p_stCam->xFar = xFar;
}

void __cdecl GLI_xGetCameraMatrix(struct GLI_tdstCamera_ *p_stCam, struct MAT_tdstTransformation_ *p_stMatrix)
{

    *p_stMatrix = p_stCam -> stMatrix ;
}

void __cdecl GLI_xSetCameraMatrix(struct GLI_tdstCamera_ *p_stCam, struct MAT_tdstTransformation_ *p_stMatrix)
{

    p_stCam -> stMatrix = *p_stMatrix ;
}

void GLI_xSetCameraAspectAndRatio(struct GLI_tdstCamera_* p_stCam, float xAlphaX, float xRatio)
{
    p_stCam->xAlphaX = xAlphaX;
    p_stCam->xRatio = xRatio;
    p_stCam->xAlphaY = xAlphaX * xRatio;
}

void __cdecl GLI_xGetCameraAspectAndRatio(struct GLI_tdstCamera_ *p_stCam, float *p_xAlphaX, float *p_xRatio)
{
    *p_xAlphaX = p_stCam -> xAlphaX ;
    *p_xRatio  = p_stCam -> xRatio ;
}

void GLI_xSetCameraRatio(struct GLI_tdstCamera_* p_stCam, float xRatio)
{
    p_stCam->xRatio = xRatio;
    p_stCam->xAlphaY = MTH_M_xMul ( p_stCam->xAlphaX , xRatio );
}

void __cdecl GLI_xSetViewportCamera ( GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, struct GLI_tdstCamera_ *p_stCam )
{
    struct GLD_tdstViewportAttributes_      stViewAttrib;
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecAttrib3D;

    if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
        return;
    p_stSpecAttrib3D = (struct GLI_tdstSpecificAttributesFor3D_ *)stViewAttrib.p_vSpecificToXD;

    if ( p_stCam != p_stSpecAttrib3D->p_stCam )
    {
        p_stSpecAttrib3D->p_stCam = p_stCam;
        GLI_xAdjustCameraToViewport ( hDevice, hViewport, p_stCam );
    }
}

void GLI_xGetViewportCamera(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, struct GLI_tdstCamera_ **p_stCam)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecAttrib3D;

    if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
        return;

    p_stSpecAttrib3D = (struct GLI_tdstSpecificAttributesFor3D_ *)stViewAttrib.p_vSpecificToXD;
    (*p_stCam) = p_stSpecAttrib3D->p_stCam;
}

void GLI_fn_vSetCameraMirrorMode(struct GLI_tdstCamera_* p_stCam, unsigned char _bMirrorMode)
{
    p_stCam->bCameraIsMirrored = _bMirrorMode;
}

#include "GLI.h"
#include "GAM.h"
#include "GEO.h"
#include "GLD.h"

void GLI_xSetCameraNearFar(struct GLI_tdstCamera_* p_stCam, float xNear, float xFar)
{
    p_stCam->xNear = 0.25f;
    if (xFar == 0.0f)
        p_stCam->xFar = 100000.0f;
    else
        p_stCam->xFar = xFar;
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

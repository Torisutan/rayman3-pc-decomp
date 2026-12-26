#include "GLI.h"
#include "GAM.h"
#include "GEO.h"
#include "GLD.h"

#include "MTH.h"
#include "AI.h"

void GLI_xSerialLinearOp(long lNbPoints, struct MTH3D_tdstVector_* a_stSource, struct GLI_tdstAligned3DVector_* a_stDest, void* p_stMatrix);
void GLI_xSerialProjection(struct GLI_tdstCamera_ *p_stCam, long lNbOfVertex, struct GLI_tdstAligned3DVector_ *p_stSource, struct GLI_tdstAligned2DVector_ *p_stDest);

static struct GLI_tdstCamera_ *p_stCamAntiBug;

void GLI_xAdjustCameraToViewport2 ( struct GLD_tdstDeviceAttributes_ *p_stDev, struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstCamera_ *p_stCam );
void __cdecl GLI_xGetCameraMatrix(struct GLI_tdstCamera_ *p_stCam, struct MAT_tdstTransformation_ *p_stMatrix);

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

void GLI_vGet3DVertexFromScreenPos(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stResult, float xX, float xY, float xDepth)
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

void GLI_xAdjustCameraToViewport2 ( struct GLD_tdstDeviceAttributes_ *p_stDev,
                               struct GLD_tdstViewportAttributes_ *p_stVpt,
                               struct GLI_tdstCamera_ *p_stCam )
{
    MTH_tdxReal xHeightForAlphaY;
    MTH_tdxReal xVptWidthInPix, xVptHeightInPix;
    MTH_tdxReal xVptWidthInMeters, xVptHeightInMeters;
    MTH_tdxReal xVptRatio;

    xVptWidthInPix = MTH_M_xLongToReal(p_stVpt->dwWidth);
    xVptWidthInMeters = MTH_M_xMul(xVptWidthInPix, p_stDev->xPixelDimensionX);
    xVptHeightInPix = MTH_M_xLongToReal(p_stVpt->dwHeight);
    xVptHeightInMeters = MTH_M_xMul(xVptHeightInPix, p_stDev->xPixelDimensionY);

    xVptRatio = MTH_M_xDiv(xVptHeightInMeters, xVptWidthInMeters);
    p_stCam->stTrans.xX = MTH_M_xAdd(p_stVpt->iOffsetPosX, MTH_M_xMul(xVptWidthInPix, MTH_C_Inv2));
    p_stCam->stTrans.xY = MTH_M_xAdd(p_stVpt->iOffsetPosY, MTH_M_xMul(xVptHeightInPix, MTH_C_Inv2));

    switch (p_stCam->lCameraMode)
    {
        case GLI_C_lPersCamWithoutDistorsion :
        {
            MTH_tdxReal xDist, xNorm, xPos;

            if (xVptRatio >= 0.75f)
            {
                p_stCam->xXProjectionRatio = (float)(1.0 / tan(MTH_M_xMul(p_stCam->xAlphaX, MTH_C_Inv2)));
                p_stCam->xYProjectionRatio = MTH_M_xMul((float)(1.0 / tan(MTH_M_xMul(p_stCam->xAlphaY, MTH_C_Inv2))), MTH_M_xDiv(0.75f, xVptRatio));
            }
            else
            {
                p_stCam->xXProjectionRatio = MTH_M_xMul(MTH_M_xMul((float)(1.0 / tan(MTH_M_xMul(p_stCam->xAlphaX, MTH_C_Inv2))), xVptRatio), (4.0f / 3.0f));
                p_stCam->xYProjectionRatio = (float)(1.0 / tan(MTH_M_xMul(p_stCam->xAlphaY, MTH_C_Inv2)));
            }

            p_stCam->xScreen = MTH_M_xMul(MTH_M_xMul(xVptWidthInMeters, MTH_C_Inv2), p_stCam->xXProjectionRatio);
            p_stCam->stScale.xX = MTH_M_xNeg(MTH_M_xInv(p_stDev->xPixelDimensionX));
            xHeightForAlphaY = MTH_M_xDiv(MTH_M_xMul(MTH_C_2, p_stCam->xScreen), p_stCam->xYProjectionRatio);
            p_stCam->stScale.xY = MTH_M_xNeg(MTH_M_xDiv(xVptHeightInPix, xHeightForAlphaY));

            xPos = MTH_M_xLongToReal((long)(p_stVpt->dwClipRightInPix - p_stVpt->iOffsetPosX - p_stVpt->dwWidth / 2));
            if (xVptRatio >= 0.75f)
                xDist = (float)((float)(p_stVpt->dwWidth / 2) / tan(MTH_M_xMul(p_stCam->xAlphaX, MTH_C_Inv2)));
            else
                xDist = MTH_M_xDiv(MTH_M_xLongToReal(p_stVpt->dwWidth / 2), tan(MTH_M_xMul(MTH_M_xMul(MTH_M_xDiv(0.75f, xVptRatio), p_stCam->xAlphaX), MTH_C_Inv2)));
            xNorm = MTH_M_xSqrAddSqr(xPos, xDist);
            xNorm = MTH_M_xInvSqrt(xNorm);
            p_stCam->stNormPlaneLeft.xX = -xDist * xNorm;
            p_stCam->stNormPlaneLeft.xY = MTH_C_ZERO;
            p_stCam->stNormPlaneLeft.xZ = -xPos * xNorm;

            xPos = MTH_M_xLongToReal((long)(p_stVpt->dwWidth / 2 - (p_stVpt->dwClipLeftInPix - p_stVpt->iOffsetPosX)));
            xNorm = MTH_M_xSqrAddSqr(xPos, xDist);
            xNorm = MTH_M_xInvSqrt(xNorm);
            p_stCam->stNormPlaneRight.xX = MTH_M_xMul(xDist, xNorm);
            p_stCam->stNormPlaneRight.xY = MTH_C_ZERO;
            p_stCam->stNormPlaneRight.xZ = -xPos * xNorm;

            xPos = MTH_M_xLongToReal((long)(p_stVpt->dwClipBottomInPix - p_stVpt->iOffsetPosY - p_stVpt->dwHeight / 2));
            if (xVptRatio >= 0.75f)
                xDist = MTH_M_xDiv(MTH_M_xLongToReal(p_stVpt->dwHeight / 2), tan(MTH_M_xMul(xVptRatio * p_stCam->xAlphaY * (4.0f / 3.0f), MTH_C_Inv2)));
            else
                xDist = MTH_M_xDiv(MTH_M_xLongToReal(p_stVpt->dwHeight / 2), tan(MTH_M_xMul(p_stCam->xAlphaY, MTH_C_Inv2)));
            xNorm = MTH_M_xSqrAddSqr(xPos, xDist);
            xNorm = MTH_M_xInvSqrt(xNorm);
            p_stCam->stNormPlaneDown.xX = MTH_C_ZERO;
            p_stCam->stNormPlaneDown.xY = -xDist * xNorm;
            p_stCam->stNormPlaneDown.xZ = -xPos * xNorm;

            xPos = MTH_M_xLongToReal((long)(p_stVpt->dwHeight / 2 - (p_stVpt->dwClipTopInPix - p_stVpt->iOffsetPosY)));
            xNorm = MTH_M_xSqrAddSqr(xPos, xDist);
            xNorm = MTH_M_xInvSqrt(xNorm);
            p_stCam->stNormPlaneUp.xX = MTH_C_ZERO;
            p_stCam->stNormPlaneUp.xY = MTH_M_xMul(xDist, xNorm);
            p_stCam->stNormPlaneUp.xZ = -xPos * xNorm;

            p_stCam->xDistPlaneUp = MTH_C_ZERO;
            p_stCam->xDistPlaneDown = MTH_C_ZERO;
            p_stCam->xDistPlaneRight = MTH_C_ZERO;
            p_stCam->xDistPlaneLeft = MTH_C_ZERO;
            break;
        }
    }
}

ACP_tdxBool GLI_vAdjustCameraToMirror(
                        ACP_tdxHandleOfObject hHandleOfGometricMirror,
                        struct MAT_tdstTransformation_ * hGlobalMatrixOfMirror,
                        struct MAT_tdstTransformation_ * hGlobalMatrixOfCamera,
                        struct GLI_tdstCamera_ *pstCamera,
                        struct GLD_tdstViewportAttributes_ *p_stVpt,
                        long lDrawModeMask)
{
    struct MTH3D_tdstVector_         a4_stPoint[4];
    struct GLI_tdstAligned3DVector_  a4_stCamPoint[4];
    struct GLI_tdstAligned3DVector_  a5_stClipPoint[5];
    struct GLI_tdstAligned2DVector_  a5_stProjPoint[5];
    struct MAT_tdstTransformation_   stMatrix;
    char                     a4_cIsBehind[4];
    ACP_tdxBool              bAllInFront;
    MTH_tdxReal              xClipLeft, xClipRight, xClipTop, xClipBottom;
    MTH_tdxReal              xMinX, xMaxX, xMinY, xMaxY;
    MTH_tdxReal              xZMin, xNear, xRatio;
    short                    xPointIndex, xNbPoints, i, j;

    bAllInFront = TRUE;
    xClipLeft   = (MTH_tdxReal)p_stVpt->dwClipLeftInPix;
    xClipRight  = (MTH_tdxReal)p_stVpt->dwClipRightInPix;
    xClipTop    = (MTH_tdxReal)p_stVpt->dwClipTopInPix;
    xClipBottom = (MTH_tdxReal)p_stVpt->dwClipBottomInPix;

    xPointIndex = hHandleOfGometricMirror->xNbPoints;
    for ( i = 0 ; i < 4 ; i++ )
    {
        xPointIndex--;
        GEO_vGetPointOfObject(hHandleOfGometricMirror, &a4_stPoint[i], xPointIndex);
    }
    MAT_fn_vCompose(&stMatrix, hGlobalMatrixOfCamera, hGlobalMatrixOfMirror);
    GLI_xSerialLinearOp(4, a4_stPoint, a4_stCamPoint, &stMatrix);

    xZMin = pstCamera->xFar;
    for ( i = 0 ; i < 4 ; i++ )
    {
        if ( ( (g_cSinusEffectState == 1) && !(lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
             ( (g_cSinusEffectState == 2) && (lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
             (g_cSinusEffectState == 3) )
            GLI_vSinusEffetOn3DVertex((struct MTH3D_tdstVector_ *)&a4_stCamPoint[i], (struct MTH3D_tdstVector_ *)&a4_stCamPoint[i]);
        xZMin = MTH_M_xMin(xZMin, a4_stCamPoint[i].xZ);
        if ( MTH_M_bLess(a4_stCamPoint[i].xZ, pstCamera->xNear) )
            a4_cIsBehind[i] = 1;
        else
            a4_cIsBehind[i] = 0;
    }
    pstCamera->xNear = MTH_M_xMax(xZMin, pstCamera->xNear);
    xNear = pstCamera->xNear;

    if ( a4_cIsBehind[0] || a4_cIsBehind[1] || a4_cIsBehind[2] || a4_cIsBehind[3] )
        bAllInFront = FALSE;

    if ( bAllInFront )
    {
        GLI_xSerialProjection(pstCamera, 4, a4_stCamPoint, a5_stProjPoint);
        xMinX = xClipRight;
        xMaxX = xClipLeft;
        xMinY = xClipBottom;
        xMaxY = xClipLeft;
        for ( i = 0 ; i < 4 ; i++ )
        {
            if ( MTH_M_bLess(a5_stProjPoint[i].xX, xMinX) )    xMinX = a5_stProjPoint[i].xX;
            if ( MTH_M_bGreater(a5_stProjPoint[i].xX, xMaxX) ) xMaxX = a5_stProjPoint[i].xX;
            if ( MTH_M_bLess(a5_stProjPoint[i].xY, xMinY) )    xMinY = a5_stProjPoint[i].xY;
            if ( MTH_M_bGreater(a5_stProjPoint[i].xY, xMaxY) ) xMaxY = a5_stProjPoint[i].xY;
        }
    }
    else
    {
        if ( a4_cIsBehind[0] && a4_cIsBehind[1] && a4_cIsBehind[2] && a4_cIsBehind[3] )
            return FALSE;

        xNbPoints = 0;
        for ( i = 0 ; i < 4 ; i++ )
        {
            if ( !a4_cIsBehind[i] )
            {
                a5_stClipPoint[xNbPoints].xX = a4_stCamPoint[i].xX;
                a5_stClipPoint[xNbPoints].xY = a4_stCamPoint[i].xY;
                a5_stClipPoint[xNbPoints].xZ = a4_stCamPoint[i].xZ;
                xNbPoints++;
            }
            else
            {
                j = (short)((i + 1) % 4);
                if ( !a4_cIsBehind[j] )
                {
                    xRatio = MTH_M_xDiv(MTH_M_xSub(xNear, a4_stCamPoint[i].xZ), a4_stCamPoint[j].xZ);
                    a5_stClipPoint[xNbPoints].xX = MTH_M_xAdd(MTH_M_xMul(a4_stCamPoint[j].xX, xRatio), a4_stCamPoint[i].xX);
                    a5_stClipPoint[xNbPoints].xY = MTH_M_xAdd(MTH_M_xMul(a4_stCamPoint[j].xY, xRatio), a4_stCamPoint[i].xY);
                    a5_stClipPoint[xNbPoints].xZ = xNear;
                    xNbPoints++;
                }
                j = (short)((i + 3) % 4);
                if ( !a4_cIsBehind[j] )
                {
                    xRatio = MTH_M_xDiv(MTH_M_xSub(xNear, a4_stCamPoint[i].xZ), a4_stCamPoint[j].xZ);
                    a5_stClipPoint[xNbPoints].xX = MTH_M_xAdd(MTH_M_xMul(a4_stCamPoint[j].xX, xRatio), a4_stCamPoint[i].xX);
                    a5_stClipPoint[xNbPoints].xY = MTH_M_xAdd(MTH_M_xMul(a4_stCamPoint[j].xY, xRatio), a4_stCamPoint[i].xY);
                    a5_stClipPoint[xNbPoints].xZ = xNear;
                    xNbPoints++;
                }
            }
        }
        GLI_xSerialProjection(pstCamera, xNbPoints, a5_stClipPoint, a5_stProjPoint);
        xMinX = xClipRight;
        xMaxX = xClipLeft;
        xMinY = xClipBottom;
        xMaxY = xClipLeft;
        for ( i = 0 ; i < xNbPoints ; i++ )
        {
            if ( MTH_M_bLess(a5_stProjPoint[i].xX, xMinX) )    xMinX = a5_stProjPoint[i].xX;
            if ( MTH_M_bGreater(a5_stProjPoint[i].xX, xMaxX) ) xMaxX = a5_stProjPoint[i].xX;
            if ( MTH_M_bLess(a5_stProjPoint[i].xY, xMinY) )    xMinY = a5_stProjPoint[i].xY;
            if ( MTH_M_bGreater(a5_stProjPoint[i].xY, xMaxY) ) xMaxY = a5_stProjPoint[i].xY;
        }
    }
    if ( MTH_M_bGreater(xMinX, xMaxX) )
        return FALSE;
    if ( MTH_M_bGreater(xMinY, xMaxY) )
        return FALSE;
    return TRUE;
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

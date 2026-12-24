#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "GLI.h"
#include "IPT.h"

extern struct GLI_tdstMaterial_ *DAT_0083bf04;

void POS_fn_vMulMatrixVertex ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource ) ;
MTH_tdxReal POS_fn_xGetMaxScale(struct MAT_tdstTransformation_* _hMatrix );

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

void FUN_004fb4a0(void)
{
    GLI_xCreateMaterial(&DAT_0083bf04);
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

long GEO_lMainCullingSphere
(
struct GLD_tdstViewportAttributes_	*p_stVpt ,
struct MTH3D_tdstVector_			*p_stShereCenter ,
MTH_tdxReal					xRadius,
struct MAT_tdstTransformation_	*p_stMatrix,
struct MAT_tdstTransformation_	*p_stMatrixW,
long _lCullingResult
)
{

    struct GLI_tdstSpecificAttributesFor3D_	*p_stSpecifAttrib3D;
    struct MTH3D_tdstVector_				stCenter;
    struct GLI_tdstCamera_*			hCamera;
    MTH_tdxReal						xDotProduct = MTH_C_ZERO;

    if (p_stMatrix->eType == MAT_eTransform_Scale || p_stMatrix->eType == MAT_eTransform_Zoom || p_stMatrix->eType == MAT_eTransform_RotationScale || p_stMatrix->eType == MAT_eTransform_RotationZoom || p_stMatrix->eType == MAT_eTransform_ComplexRotationScale)
    {

        xRadius = MTH_M_xMul(xRadius,POS_fn_xGetMaxScale(p_stMatrix));
    }

    p_stSpecifAttrib3D = (struct GLI_tdstSpecificAttributesFor3D_ *) p_stVpt -> p_vSpecificToXD;
    hCamera = p_stSpecifAttrib3D->p_stCam;

    POS_fn_vMulMatrixVertex (&stCenter,p_stMatrix,p_stShereCenter);

    _lCullingResult |= GEO_C_lCullingIntersect;

    if ( !(_lCullingResult & GEO_C_lCullingNear) )
    {
        if ( stCenter.xZ + xRadius < hCamera->xNear )
        {
            return GEO_C_lCullingOut;
        }

        xDotProduct = MTH_M_xSub(stCenter.xZ, xRadius);

        if ( MTH_M_bGreater(xDotProduct, hCamera->xNear) )
        {
            _lCullingResult |= GEO_C_lCullingNear;
        }
    }

    if ( !(_lCullingResult & GEO_C_lCullingFar) )
    {
        if ( MTH_M_bDifferentZero(GEO_g_xZFar) )
        {
            if ( xDotProduct > GEO_g_xZFar )
            {
                GEO_g_xZFarTransparencyLevel = MTH_C_ZERO;
                return GEO_C_lCullingOut;
            }

            if ( MTH_M_bGreater(xDotProduct, MTH_M_xSub(GEO_g_xZFar, GEO_g_xZFarTransparencyZone )))
            {
                GEO_g_xZFarTransparencyLevel = MTH_M_xSub(MTH_C_ONE, (MTH_M_xMul(MTH_M_xAdd(MTH_M_xSub(MTH_M_xSub(stCenter.xZ, xRadius), GEO_g_xZFar), GEO_g_xZFarTransparencyZone), GEO_g_xOoZFarTransparencyZone)));
            }
            else
            {
                GEO_g_xZFarTransparencyLevel = MTH_C_ONE;

                _lCullingResult |= GEO_C_lCullingFar;
            }
        }
        else
        {
            GEO_g_xZFarTransparencyLevel = MTH_C_ONE;

            _lCullingResult |= GEO_C_lCullingFar;
        }
    }
    else
    {
        GEO_g_xZFarTransparencyLevel = MTH_C_ONE;
    }

    if ( !(_lCullingResult & GEO_C_lCullingLeft) )
    {
        xDotProduct = MTH3D_M_xDotProductVector(&stCenter, &hCamera->stNormPlaneRight);

        if (xDotProduct > xRadius + hCamera->xDistPlaneLeft)
        {
            return GEO_C_lCullingOut;
        }
        if (xDotProduct < hCamera->xDistPlaneLeft - xRadius)
        {
            _lCullingResult |= GEO_C_lCullingLeft;
        }
    }

    if ( !(_lCullingResult & GEO_C_lCullingRight) )
    {
        xDotProduct = MTH3D_M_xDotProductVector(&stCenter, &hCamera->stNormPlaneLeft);
        if (xDotProduct > xRadius + hCamera->xDistPlaneRight)
        {
            return GEO_C_lCullingOut;
        }
        if (xDotProduct < hCamera->xDistPlaneRight - xRadius)
        {
            _lCullingResult |= GEO_C_lCullingRight;
        }
    }

    if ( !(_lCullingResult & GEO_C_lCullingUp) )
    {
        xDotProduct = MTH3D_M_xDotProductVector(&stCenter, &hCamera->stNormPlaneUp);
        if (xDotProduct > xRadius + hCamera->xDistPlaneUp)
        {
            return GEO_C_lCullingOut;
        }
        if (xDotProduct < hCamera->xDistPlaneUp - xRadius)
        {
            _lCullingResult |= GEO_C_lCullingUp;
        }
    }

    if ( !(_lCullingResult & GEO_C_lCullingDown) )
    {
        xDotProduct = MTH3D_M_xDotProductVector(&stCenter, &hCamera->stNormPlaneDown);
        if (xDotProduct > xRadius + hCamera->xDistPlaneDown)
        {
            return GEO_C_lCullingOut;
        }
        if (xDotProduct < hCamera->xDistPlaneDown - xRadius)
        {
            _lCullingResult |= GEO_C_lCullingDown;
        }
    }

    return _lCullingResult;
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

long GEO_lCullingBox(
	struct GLD_tdstViewportAttributes_	*p_stVpt,
	struct MTH3D_tdstVector_			*p_stMin,
	struct MTH3D_tdstVector_			*p_stMax,
	long						_lCullingResult)
{
	struct MTH3D_tdstVector_				stMinWithCamera, stMaxWithCamera;
	MTH_tdxReal						xCompute = 0.0f, xValue0, xValue1, xValue2, xValue3, xValue4, xValue5;
	struct GLI_tdstCamera_*			hCamera;
	ACP_tdxBool						bComputed = FALSE;

	hCamera = ((struct GLI_tdstSpecificAttributesFor3D_ *) p_stVpt->p_vSpecificToXD)->p_stCam;
	MTH3D_M_vSubVector( &stMinWithCamera, p_stMin, &gs_stCameraPosInGlobal );
	MTH3D_M_vSubVector( &stMaxWithCamera, p_stMax, &gs_stCameraPosInGlobal );

	_lCullingResult |= GEO_C_lCullingIntersect;
	if ( !(_lCullingResult & GEO_C_lCullingNear) )
	{
		xValue0 = MTH_M_xMul(stMinWithCamera.xX, gs_stGlobalNormPlaneNear.xX);
		xValue1 = MTH_M_xMul(stMinWithCamera.xY, gs_stGlobalNormPlaneNear.xY);
		xValue2 = MTH_M_xMul(stMinWithCamera.xZ, gs_stGlobalNormPlaneNear.xZ);
		xValue3 = MTH_M_xMul(stMaxWithCamera.xX, gs_stGlobalNormPlaneNear.xX);
		xValue4 = MTH_M_xMul(stMaxWithCamera.xY, gs_stGlobalNormPlaneNear.xY);
		xValue5 = MTH_M_xMul(stMaxWithCamera.xZ, gs_stGlobalNormPlaneNear.xZ);

		xCompute = MTH_M_xMin(xValue0, xValue3) + MTH_M_xMin(xValue1, xValue4) + MTH_M_xMin(xValue2, xValue5);
		if ( MTH_M_bGreater(xCompute, (-(hCamera->xNear))))
		{
			return GEO_C_lCullingOut;
		}
		xCompute = MTH_M_xMax(xValue0, xValue3) + MTH_M_xMax(xValue1, xValue4) + MTH_M_xMax(xValue2, xValue5);
		if ( MTH_M_bLess(xCompute, (-(hCamera->xNear))))
		{
			_lCullingResult |= GEO_C_lCullingNear;
		}
		bComputed = TRUE;
	}
	if ( !(_lCullingResult & GEO_C_lCullingFar) )
	{
		if ( MTH_M_bDifferentZero(GEO_g_xZFar) )
		{
			if ( !bComputed )
			{
				xValue0 = MTH_M_xMul(stMinWithCamera.xX, gs_stGlobalNormPlaneNear.xX);
				xValue1 = MTH_M_xMul(stMinWithCamera.xY, gs_stGlobalNormPlaneNear.xY);
				xValue2 = MTH_M_xMul(stMinWithCamera.xZ, gs_stGlobalNormPlaneNear.xZ);
				xValue3 = MTH_M_xMul(stMaxWithCamera.xX, gs_stGlobalNormPlaneNear.xX);
				xValue4 = MTH_M_xMul(stMaxWithCamera.xY, gs_stGlobalNormPlaneNear.xY);
				xValue5 = MTH_M_xMul(stMaxWithCamera.xZ, gs_stGlobalNormPlaneNear.xZ);
				xCompute = -(MTH_M_xMax(xValue0, xValue3) + MTH_M_xMax(xValue1, xValue4) + MTH_M_xMax(xValue2, xValue5));
			}
			else
			{
				xCompute = -(xCompute);
			}
			if ( MTH_M_bGreater(xCompute, GEO_g_xZFar ))
			{
				return GEO_C_lCullingOut;
			}

			GEO_g_xZFarTransparencyLevel = MTH_M_xSub(GEO_g_xZFar, GEO_g_xZFarTransparencyZone);
			if ( MTH_M_bGreater(xCompute, GEO_g_xZFarTransparencyLevel ))
				GEO_g_xZFarTransparencyLevel = MTH_M_xSub(MTH_C_ONE, (MTH_M_xMul(MTH_M_xSub(xCompute, GEO_g_xZFarTransparencyLevel), GEO_g_xOoZFarTransparencyZone)));
			else
			{
				GEO_g_xZFarTransparencyLevel = MTH_C_ONE;
				_lCullingResult |= GEO_C_lCullingFar;
			}
		}
		else
		{
			GEO_g_xZFarTransparencyLevel = MTH_C_ONE;
			_lCullingResult |= GEO_C_lCullingFar;
		}
	}
	else
	{
		GEO_g_xZFarTransparencyLevel = MTH_C_ONE;
	}
	if ( !(_lCullingResult & GEO_C_lCullingLeft) )
	{
		xValue0 = MTH_M_xMul(stMinWithCamera.xX, gs_stGlobalNormPlaneLeft.xX);
		xValue1 = MTH_M_xMul(stMinWithCamera.xY, gs_stGlobalNormPlaneLeft.xY);
		xValue2 = MTH_M_xMul(stMinWithCamera.xZ, gs_stGlobalNormPlaneLeft.xZ);
		xValue3 = MTH_M_xMul(stMaxWithCamera.xX, gs_stGlobalNormPlaneLeft.xX);
		xValue4 = MTH_M_xMul(stMaxWithCamera.xY, gs_stGlobalNormPlaneLeft.xY);
		xValue5 = MTH_M_xMul(stMaxWithCamera.xZ, gs_stGlobalNormPlaneLeft.xZ);
		xCompute = MTH_M_xMin(xValue0, xValue3) + MTH_M_xMin(xValue1, xValue4) + MTH_M_xMin(xValue2, xValue5);
		if ( xCompute > hCamera->xDistPlaneLeft )
		{
			return GEO_C_lCullingOut;
		}
		xCompute = MTH_M_xMax(xValue0, xValue3) + MTH_M_xMax(xValue1, xValue4) + MTH_M_xMax(xValue2, xValue5);
		if (xCompute < hCamera->xDistPlaneLeft)
		{
			_lCullingResult |= GEO_C_lCullingLeft;
		}
	}
	if ( !(_lCullingResult & GEO_C_lCullingRight) )
	{
		xValue0 = MTH_M_xMul(stMinWithCamera.xX, gs_stGlobalNormPlaneRight.xX);
		xValue1 = MTH_M_xMul(stMinWithCamera.xY, gs_stGlobalNormPlaneRight.xY);
		xValue2 = MTH_M_xMul(stMinWithCamera.xZ, gs_stGlobalNormPlaneRight.xZ);
		xValue3 = MTH_M_xMul(stMaxWithCamera.xX, gs_stGlobalNormPlaneRight.xX);
		xValue4 = MTH_M_xMul(stMaxWithCamera.xY, gs_stGlobalNormPlaneRight.xY);
		xValue5 = MTH_M_xMul(stMaxWithCamera.xZ, gs_stGlobalNormPlaneRight.xZ);
		xCompute = MTH_M_xMin(xValue0, xValue3) + MTH_M_xMin(xValue1, xValue4) + MTH_M_xMin(xValue2, xValue5);
		if (xCompute > hCamera->xDistPlaneRight)
		{
			return GEO_C_lCullingOut;
		}
		xCompute = MTH_M_xMax(xValue0, xValue3) + MTH_M_xMax(xValue1, xValue4) + MTH_M_xMax(xValue2, xValue5);
		if (xCompute < hCamera->xDistPlaneRight)
		{
			_lCullingResult |= GEO_C_lCullingRight;
		}
	}
	if ( !(_lCullingResult & GEO_C_lCullingUp) )
	{
		xValue0 = MTH_M_xMul(stMinWithCamera.xX, gs_stGlobalNormPlaneUp.xX);
		xValue1 = MTH_M_xMul(stMinWithCamera.xY, gs_stGlobalNormPlaneUp.xY);
		xValue2 = MTH_M_xMul(stMinWithCamera.xZ, gs_stGlobalNormPlaneUp.xZ);
		xValue3 = MTH_M_xMul(stMaxWithCamera.xX, gs_stGlobalNormPlaneUp.xX);
		xValue4 = MTH_M_xMul(stMaxWithCamera.xY, gs_stGlobalNormPlaneUp.xY);
		xValue5 = MTH_M_xMul(stMaxWithCamera.xZ, gs_stGlobalNormPlaneUp.xZ);
		xCompute = MTH_M_xMin(xValue0, xValue3) + MTH_M_xMin(xValue1, xValue4) + MTH_M_xMin(xValue2, xValue5);
		if (xCompute > hCamera->xDistPlaneUp)
		{
			return GEO_C_lCullingOut;
		}
		xCompute = MTH_M_xMax(xValue0, xValue3) + MTH_M_xMax(xValue1, xValue4) + MTH_M_xMax(xValue2, xValue5);
		if (xCompute < hCamera->xDistPlaneUp)
		{
			_lCullingResult |= GEO_C_lCullingUp;
		}
	}
	if ( !(_lCullingResult & GEO_C_lCullingDown) )
	{
		xValue0 = MTH_M_xMul(stMinWithCamera.xX, gs_stGlobalNormPlaneDown.xX);
		xValue1 = MTH_M_xMul(stMinWithCamera.xY, gs_stGlobalNormPlaneDown.xY);
		xValue2 = MTH_M_xMul(stMinWithCamera.xZ, gs_stGlobalNormPlaneDown.xZ);
		xValue3 = MTH_M_xMul(stMaxWithCamera.xX, gs_stGlobalNormPlaneDown.xX);
		xValue4 = MTH_M_xMul(stMaxWithCamera.xY, gs_stGlobalNormPlaneDown.xY);
		xValue5 = MTH_M_xMul(stMaxWithCamera.xZ, gs_stGlobalNormPlaneDown.xZ);
		xCompute = MTH_M_xMin(xValue0, xValue3) + MTH_M_xMin(xValue1, xValue4) + MTH_M_xMin(xValue2, xValue5);
		if (xCompute > hCamera->xDistPlaneDown)
		{
			return GEO_C_lCullingOut;
		}
		xCompute = MTH_M_xMax(xValue0, xValue3) + MTH_M_xMax(xValue1, xValue4) + MTH_M_xMax(xValue2, xValue5);
		if (xCompute < hCamera->xDistPlaneDown)
		{
			_lCullingResult |= GEO_C_lCullingDown;
		}
	}

	return _lCullingResult;
}

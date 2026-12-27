#include <string.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "POS.h"
#include "SPO.h"

void POS_fn_vRotateVector ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource );

#define MTH3D_AddVector(a, b, c) { \
    (a)->xX = (b)->xX + (c)->xX; \
    (a)->xY = (b)->xY + (c)->xY; \
    (a)->xZ = (b)->xZ + (c)->xZ; \
}

__inline unsigned char MEC_fn_bMaterialIsSolid(struct GMT_tdstGameMaterial_* hMaterial)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & 0x1F88) != 0.0f);
}

__inline unsigned char MEC_fn_bObstacleNotDeleted(struct DNM_stMecObstacle* p_stObstacle) { return p_stObstacle->m_xCollidedEntity != 99; }

static __inline void MEC_vCopyVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _s) { MTH3D_M_vCopyVector((_d), (_s)); }

static __inline void MEC_vSubVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, struct MTH3D_tdstVector_* _b) { MTH3D_M_vSubVector(_d, _a, _b); }

static __inline void MEC_vAddVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, struct MTH3D_tdstVector_* _b) { MTH3D_M_vAddVector(_d, _a, _b); }

static __inline void MEC_vDivScalarVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, float _s) { (_d)->xX = (_a)->xX / _s; (_d)->xY = (_a)->xY / _s; (_d)->xZ = (_a)->xZ / _s; }

static __inline float MEC_M_xLimitSpeed(float _xMove, float _xMax)
{
    float xScratch;
    union { float f; unsigned int i; } uSign;
    unsigned int ulBits;
    float xSign;

    xScratch = _xMove;
    ulBits = *(unsigned int*)&xScratch;
    if ((ulBits & 0x7FFFFFFF) == 0)
    {
        xSign = 0.0f;
        return _xMax * xSign;
    }
    uSign.i = ulBits;
    uSign.i &= 0x80000000;
    uSign.i |= 0x3F800000;
    xSign = uSign.f;
    return _xMax * xSign;
}

static __inline float MEC_M_xDotProduct(float _xAX, float _xAY, float _xAZ, float _xBX, float _xBY, float _xBZ)
{
    _xBX = _xAX * _xBX + _xAY * _xBY + _xAZ * _xBZ;
    return _xBX;
}

static __inline float MEC_M_xSqr3(float _xX, float _xY, float _xZ)
{
    _xY = _xX * _xX + _xY * _xY + _xZ * _xZ;
    return _xY;
}

__inline void MEC_vSetTranslationVector(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stTrans)
{
    if (_hMatrix->eType == MAT_eTransform_Identity) _hMatrix->eType = MAT_eTransform_Translation;
    MTH3D_M_vCopyVector(((struct MTH3D_tdstVector_*)&_hMatrix->stTransformMatrix.stCol_3), _p_stTrans);
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

__inline float MEC_M_xSqrt(float _xA)
{
    float _xResult;
    _xResult = (float)sqrt((double)(_xA));
    return _xResult;
}

void __cdecl MEC_fn_vGravitySpeed(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT)
{
	MTH_tdxReal xGravity = DNM_M_xDynamicsGetGravityFactor(p_stDynamic);
	struct MTH3D_tdstVector_ *p_stPreviousTranslation, *p_stCurrentTranslation;
	struct MTH3D_tdstVector_ *p_stSpeed;
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	MTH_tdxReal xZ;

	if (DNM_M_bDynamicsIsNoGravity(p_stDynamic))
		return;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed ( p_stDynamic );

	xGravity = MTH_M_xMul ( MTH_M_xMul ( xGravity, MTH_C_MinusONE ), xDT );
	xGravity = MTH_M_xAdd ( xGravity, MTH3D_M_xGetZofVector(p_stSpeed) );
	xGravity = MTH_M_xMul ( xGravity, xDT );

	xZ = MTH_M_xAdd (MTH3D_M_xGetZofVector(p_stPreviousTranslation), xGravity);

	POS_fn_vSetZTranslationInlined ( hCurrentMatrix, xZ );
}

void __cdecl MEC_fn_vInertia(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT,
struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix)
{
    if (DNM_M_bDynamicsIsInertia(p_stDynamic))
    {
        MTH_tdxReal xInertiaX = MEC_fn_xConvertScale(DNM_M_xDynamicsGetInertiaFactorX(p_stDynamic), 1);
        MTH_tdxReal xInertiaY = MEC_fn_xConvertScale(DNM_M_xDynamicsGetInertiaFactorY(p_stDynamic), 1);
        MTH_tdxReal xInertiaZ = MEC_fn_xConvertScale(DNM_M_xDynamicsGetInertiaFactorZ(p_stDynamic), 1);
        MEC_fn_vInertiaCoeff(p_stDynamic, xDT, xInertiaX, xInertiaY, xInertiaZ, hMatrix, hInvMatrix);
    }

    if (DNM_M_bDynamicsIsOnGround(p_stDynamic) && DNM_M_bDynamicsIsSlidingGround(p_stDynamic))
    {
        MTH_tdxReal xPreviousSlide = DNM_M_xDynamicsGetPreviousSlide(p_stDynamic);
        MTH_tdxReal xSlide = MEC_fn_xConvertScale(xPreviousSlide, 1);
        MTH_tdxReal xSlideFactorX = MTH_M_xMul(MEC_fn_xConvertScale(DNM_M_xDynamicsGetSlideFactorX(p_stDynamic), 0), xSlide);
        MTH_tdxReal xSlideFactorY = MTH_M_xMul(MEC_fn_xConvertScale(DNM_M_xDynamicsGetSlideFactorY(p_stDynamic), 0), xSlide);
        MTH_tdxReal xSlideFactorZ = MTH_M_xMul(MEC_fn_xConvertScale(DNM_M_xDynamicsGetSlideFactorZ(p_stDynamic), 0), xSlide);
        MEC_fn_vInertiaCoeff(p_stDynamic, xDT, xSlideFactorX, xSlideFactorY, xSlideFactorZ, hMatrix, hInvMatrix);
    }
}

void __cdecl MEC_fn_vAddTiltSpeed ( struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDt )
{
	struct MTH3D_tdstVector_ stPreviousI, stCurrentJ, stCurrentK;
	struct MTH3D_tdstVector_ stInitialTranslation, stVector;
	struct MTH3D_tdstVector_ stOriginTranslation;
	struct MTH3D_tdstVector_ *p_stCurrentTranslation;
	MTH_tdxReal xDotProd, xAngle;
	MTH_tdxReal xTiltAngle, xInitTiltAngle;
	MTH_tdxReal xInertia;

	struct MAT_tdstTransformation_* hCurrentMatrix;
	struct MAT_tdstTransformation_* hPreviousMatrix;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	xInertia = DNM_M_xDynamicsGetTiltInertia ( p_stDynamic );

	MAT_fn_vGetRotationVectorBaseI ( hPreviousMatrix, &stPreviousI );
	MAT_fn_vGetRotationVectorBaseJ ( hCurrentMatrix, &stCurrentJ );
	MAT_fn_vGetRotationVectorBaseK ( hCurrentMatrix, &stCurrentK );

	xDotProd = MTH3D_M_xDotProductVector ( &stPreviousI, &stCurrentJ );
	xAngle = MTH_M_xMul ( MTH_M_xMul ( xDotProd, DNM_M_xDynamicsGetTiltIntensity(p_stDynamic)) , MTH3D_M_xNormVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)) );
	xAngle = MTH_M_xDiv ( xAngle, MTH_M_xLongToReal(10) );

	xTiltAngle = DNM_M_xDynamicsGetTiltAngle(p_stDynamic);
	xInitTiltAngle = xTiltAngle;

	xTiltAngle = MTH_M_xAdd ( MTH_M_xMul(xTiltAngle,xInertia), MTH_M_xMul(xAngle,MTH_M_xSub(MTH_C_ONE,xInertia)) );
	xAngle = MTH_M_xSub ( xTiltAngle, xInitTiltAngle );

	if (MTH_M_bDifferent ( xAngle, MTH_C_ZERO ) )
	{
		DNM_M_vDynamicsSetTiltAngle ( p_stDynamic, xTiltAngle );

		MTH3D_M_vSetBaseJVector ( &stVector );

		MTH3D_M_vMulScalarVector ( &stOriginTranslation, DNM_M_xDynamicsGetTiltOrigin(p_stDynamic), &stCurrentK );

		p_stCurrentTranslation = POS_fn_p_stGetTranslationVector (hCurrentMatrix);
		MTH3D_M_vCopyVector (&stInitialTranslation,p_stCurrentTranslation);

		POS_fn_vSetTranslationVector (hCurrentMatrix,&stOriginTranslation);
		MAT_fn_vRotateAroundAxis (hCurrentMatrix, &stVector, xAngle);
		MTH3D_M_vSubVector (&stVector, p_stCurrentTranslation, &stOriginTranslation);

		{
			struct MTH3D_tdstVector_ stPosition;

			MTH3D_M_vAddVector (&stPosition, &stInitialTranslation, &stVector);
			POS_fn_vSetTranslationVector (hCurrentMatrix, &stPosition);
		}
	}
}

void __cdecl MEC_fn_vCancelTilt(struct DNM_stDynamics *p_stDynamic)
{
    struct MTH3D_tdstVector_ stInitialTranslation, stVector;
    struct MTH3D_tdstVector_ stCurrentK;
    struct MTH3D_tdstVector_ stOriginTranslation;
    struct MTH3D_tdstVector_ *p_stTranslation;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    MTH_tdxReal xAngle;

    xAngle = DNM_M_xDynamicsGetTiltAngle(p_stDynamic);
    if (MTH_M_bEqual(xAngle,MTH_C_ZERO)) return;

    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    MAT_fn_vGetRotationVectorBaseK(hCurrentMatrix, &stCurrentK);
    p_stTranslation = POS_fn_p_stGetTranslationVector(hCurrentMatrix);
    MTH3D_M_vSetBaseJVector(&stVector);

    MTH3D_M_vMulScalarVector(&stOriginTranslation,
                              DNM_M_xDynamicsGetTiltOrigin(p_stDynamic),
                              &stCurrentK);
    MTH3D_M_vCopyVector(&stInitialTranslation, p_stTranslation);
    MTH3D_M_vSubVector(p_stTranslation, p_stTranslation, &stOriginTranslation);
    MAT_fn_vRotateAroundAxis(hCurrentMatrix, &stVector, MTH_M_xNeg(xAngle));
    POS_fn_vSetTranslationVector(hCurrentMatrix, &stInitialTranslation);

    DNM_M_vDynamicsSetTiltAngle(p_stDynamic, MTH_C_ZERO);
}

void __cdecl MEC_fn_vImposeSpeed
(
struct DNM_stDynamics *p_stDynamic,
MTH_tdxReal xDT,
struct MAT_tdstTransformation_* hMatrix,
struct MAT_tdstTransformation_* hInvMatrix
)
{
    struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
    struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
    struct MTH3D_tdstVector_ stTranslation;
    struct MTH3D_tdstVector_* pstImposeSpeed;
    struct MTH3D_tdstVector_ stImposeMove;

    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

    pstImposeSpeed = DNM_M_pDynamicsGetImposeSpeed ( p_stDynamic );
    MTH3D_M_vMulScalarVector ( &stImposeMove, xDT, pstImposeSpeed );

    p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
    p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
    MTH3D_M_vSubVector ( &stTranslation, p_stCurrentPosition, p_stPreviousPosition);

    if (DNM_M_bDynamicsIsRelativeImposeSpeed(p_stDynamic) && !MTH3D_M_bIsNullVector(&stTranslation))
    {
        MEC_fn_vInvertMatrix (p_stDynamic,hInvMatrix,hMatrix);
        POS_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
    }

    if (DNM_M_bDynamicsIsImposeSpeedX(p_stDynamic)) MTH3D_M_vSetXofVector (&stTranslation,MTH3D_M_xGetXofVector(&stImposeMove));
    if (DNM_M_bDynamicsIsImposeSpeedY(p_stDynamic)) MTH3D_M_vSetYofVector (&stTranslation,MTH3D_M_xGetYofVector(&stImposeMove));
    if (DNM_M_bDynamicsIsImposeSpeedZ(p_stDynamic)) MTH3D_M_vSetZofVector (&stTranslation,MTH3D_M_xGetZofVector(&stImposeMove));

    if (DNM_M_bDynamicsIsRelativeImposeSpeed(p_stDynamic) && !MTH3D_M_bIsNullVector(&stTranslation)) POS_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );

    MTH3D_M_vAddVector ( &stImposeMove, p_stPreviousPosition, &stTranslation );
    {
        struct MTH4D_tdstVector_ *p_stTrans = &hCurrentMatrix->stTransformMatrix.stCol_3;
        if (hCurrentMatrix->eType == MAT_eTransform_Identity)
            hCurrentMatrix->eType = MAT_eTransform_Translation;
        MTH3D_M_vCopyVector(p_stTrans, &stImposeMove);
        p_stTrans->xW = 1.0f;
    }
}

void __cdecl MEC_fn_vAddSpeed
(
	struct DNM_stDynamics *p_stDynamic,
	MTH_tdxReal xDT,
	struct MAT_tdstTransformation_* hMatrix,
	struct MAT_tdstTransformation_* hInvMatrix
)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stTranslation;
	struct MTH3D_tdstVector_* pstAddSpeed;
	struct MTH3D_tdstVector_ stAddMove;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix =  DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	pstAddSpeed = DNM_M_pDynamicsGetAddSpeed ( p_stDynamic );
	MTH3D_M_vMulScalarVector ( &stAddMove, xDT, pstAddSpeed );

	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vSubVector ( &stTranslation, p_stCurrentPosition, p_stPreviousPosition);

	if (DNM_M_bDynamicsIsRelativeAddSpeed(p_stDynamic) && !MTH3D_M_bIsNullVector(&stTranslation))
	{
		MEC_fn_vInvertMatrix (p_stDynamic,hInvMatrix,hMatrix);
		MAT_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
	}

	if (DNM_M_bDynamicsIsAddSpeedX(p_stDynamic)) MTH3D_M_vSetXofVector (&stTranslation,MTH_M_xAdd(MTH3D_M_xGetXofVector(&stTranslation),MTH3D_M_xGetXofVector(&stAddMove)));
	if (DNM_M_bDynamicsIsAddSpeedY(p_stDynamic)) MTH3D_M_vSetYofVector (&stTranslation,MTH_M_xAdd(MTH3D_M_xGetYofVector(&stTranslation),MTH3D_M_xGetYofVector(&stAddMove)));
	if (DNM_M_bDynamicsIsAddSpeedZ(p_stDynamic)) MTH3D_M_vSetZofVector (&stTranslation,MTH_M_xAdd(MTH3D_M_xGetZofVector(&stTranslation),MTH3D_M_xGetZofVector(&stAddMove)));

	if (DNM_M_bDynamicsIsRelativeAddSpeed(p_stDynamic) && !MTH3D_M_bIsNullVector(&stTranslation)) MAT_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );

	MTH3D_M_vAddVector ( &stAddMove, p_stPreviousPosition, &stTranslation );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stAddMove );
}

void __cdecl MEC_fn_vProposeSpeed(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT,
	struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stTranslation;
	struct MTH3D_tdstVector_* pstProposeSpeed;
	struct MTH3D_tdstVector_ stProposeMove;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	pstProposeSpeed = DNM_M_pDynamicsGetProposeSpeed ( p_stDynamic );

	MTH3D_M_vMulScalarVector ( &stProposeMove, xDT, pstProposeSpeed );

	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stTranslation, p_stCurrentPosition, p_stPreviousPosition);

	if (DNM_M_bDynamicsIsRelativeProposeSpeed(p_stDynamic) && !MTH3D_M_bIsNullVector(&stTranslation))
	{
		MEC_fn_vInvertMatrix (p_stDynamic,hInvMatrix,hMatrix);
		MAT_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
	}

	if (DNM_M_bDynamicsIsProposeSpeedX(p_stDynamic)) MTH3D_M_vSetXofVector (&stTranslation, MTH3D_M_xGetXofVector(&stProposeMove));
	if (DNM_M_bDynamicsIsProposeSpeedY(p_stDynamic)) MTH3D_M_vSetYofVector (&stTranslation, MTH3D_M_xGetYofVector(&stProposeMove));
	if (DNM_M_bDynamicsIsProposeSpeedZ(p_stDynamic)) MTH3D_M_vSetZofVector (&stTranslation, MTH3D_M_xGetZofVector(&stProposeMove));

	if (DNM_M_bDynamicsIsRelativeProposeSpeed(p_stDynamic) && !MTH3D_M_bIsNullVector(&stTranslation))
		MAT_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );

	MTH3D_M_vAddVector ( &stProposeMove, p_stPreviousPosition, &stTranslation );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stProposeMove );
}

void __cdecl MEC_fn_vAddStream (
	struct DNM_stDynamics *p_stDynamic,
	MTH_tdxReal xDT,
	ACP_tdxBool bSlide
)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stTranslation;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	MEC_fn_vComputeStream ( &stTranslation, p_stDynamic, xDT, bSlide);

	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vAddVector ( p_stCurrentPosition, p_stCurrentPosition, &stTranslation );
	(void)hPreviousMatrix;
}

void MEC_fn_vImposeRotation(struct DNM_stDynamics* p_stDynamic)
{
    MAT_fn_vSetRotationMatrix(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix,
                              &p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix);
}

void __cdecl MEC_fn_vAdditionnalTranslation ( struct DNM_stDynamics *p_stDynamic )
{
	struct MAT_tdstTransformation_* hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stTranslation;
	struct MTH3D_tdstVector_* p_stAdditionnalTranslation;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	p_stAdditionnalTranslation = DNM_M_pDynamicsGetAddTranslation (p_stDynamic);

	p_stTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vAddVector ( p_stTranslation, p_stTranslation, p_stAdditionnalTranslation);
}

void MEC_fn_vPositionLimit ( struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_* p_stSafePreviousPosition )
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;

	if (!DNM_M_bDynamicsIsLimit(p_stDynamic)) return;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	if (DNM_M_bDynamicsIsLimitX(p_stDynamic))
	{
		MTH_tdxReal	xXMin, xXMax, xX;
		xXMin = MTH_M_xMin ( MTH3D_M_xGetXofVector (p_stPreviousPosition), MTH3D_M_xGetXofVector (p_stCurrentPosition) );
		xXMax = MTH_M_xMax ( MTH3D_M_xGetXofVector (p_stPreviousPosition), MTH3D_M_xGetXofVector (p_stCurrentPosition) );
		xX = MTH3D_M_xGetXofVector ( DNM_M_pDynamicsGetLimit(p_stDynamic) );

		if ( MTH_M_bLessEqual(xXMin,xX)  && MTH_M_bLess(xX,xXMax) )
		{
			MTH_tdxReal xSafe = MTH3D_M_xGetXofVector(p_stSafePreviousPosition);

			if (hCurrentMatrix->eType == MAT_eTransform_Identity)
				hCurrentMatrix->eType = MAT_eTransform_Translation;
			hCurrentMatrix->stTransformMatrix.stCol_3.xX = xSafe;
		}
	}

	if (DNM_M_bDynamicsIsLimitY(p_stDynamic))
	{
		MTH_tdxReal	xYMin, xYMax, xY;
		xYMin = MTH_M_xMin ( MTH3D_M_xGetYofVector (p_stPreviousPosition), MTH3D_M_xGetYofVector (p_stCurrentPosition) );
		xYMax = MTH_M_xMax ( MTH3D_M_xGetYofVector (p_stPreviousPosition), MTH3D_M_xGetYofVector (p_stCurrentPosition) );
		xY = MTH3D_M_xGetYofVector ( DNM_M_pDynamicsGetLimit(p_stDynamic) );

		if ( MTH_M_bLessEqual (xYMin,xY)  && MTH_M_bLess (xY,xYMax) )
		{
			MTH_tdxReal xSafe = MTH3D_M_xGetYofVector(p_stSafePreviousPosition);

			if (hCurrentMatrix->eType == MAT_eTransform_Identity)
				hCurrentMatrix->eType = MAT_eTransform_Translation;
			hCurrentMatrix->stTransformMatrix.stCol_3.xY = xSafe;
		}
	}

	if (DNM_M_bDynamicsIsLimitZ(p_stDynamic))
	{
		MTH_tdxReal	xZMin, xZMax, xZ;
		xZMin = MTH_M_xMin ( MTH3D_M_xGetZofVector (p_stPreviousPosition), MTH3D_M_xGetZofVector (p_stCurrentPosition) );
		xZMax = MTH_M_xMax ( MTH3D_M_xGetZofVector (p_stPreviousPosition), MTH3D_M_xGetZofVector (p_stCurrentPosition) );
		xZ = MTH3D_M_xGetZofVector ( DNM_M_pDynamicsGetLimit(p_stDynamic) );

		if ( MTH_M_bLessEqual(xZMin,xZ)  && MTH_M_bLess(xZ,xZMax) )
		{
			MTH_tdxReal xSafe = MTH3D_M_xGetZofVector(p_stSafePreviousPosition);

			if (hCurrentMatrix->eType == MAT_eTransform_Identity)
				hCurrentMatrix->eType = MAT_eTransform_Translation;
			hCurrentMatrix->stTransformMatrix.stCol_3.xZ = xSafe;
		}
	}
}

void __cdecl MEC_fn_vSpeedLimit
(
	struct DNM_stDynamics *p_stDynamic,
	MTH_tdxReal xDT,
	struct MAT_tdstTransformation_* hMatrix,
	struct MAT_tdstTransformation_* hInvMatrix
)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stMove;
	struct MTH3D_tdstVector_ stCorrectMove;
	struct MTH3D_tdstVector_ stMaxMove;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vSubVector ( &stMove, p_stCurrentPosition, p_stPreviousPosition );

	MEC_fn_vInvertMatrix (p_stDynamic,hInvMatrix,hMatrix);
	MAT_fn_vRotateVector ( &stMove, hInvMatrix, &stMove );

	MTH3D_M_vCopyVector ( &stMaxMove, DNM_M_pDynamicsGetMaxSpeed(p_stDynamic) );
	MTH3D_M_vMulScalarVector ( &stMaxMove, xDT, &stMaxMove );
	MTH3D_M_vCopyVector ( &stCorrectMove, &stMove );

	if (MTH_M_bGreater(MTH_M_xAbs(MTH3D_M_xGetXofVector(&stMove)),MTH3D_M_xGetXofVector(&stMaxMove)))
		MTH3D_M_vSetXofVector ( &stCorrectMove, MTH_M_xMul ( MTH3D_M_xGetXofVector(&stMaxMove), MTH_M_xSign(MTH3D_M_xGetXofVector(&stMove))) );

	if (MTH_M_bGreater(MTH_M_xAbs(MTH3D_M_xGetYofVector(&stMove)),MTH3D_M_xGetYofVector(&stMaxMove)))
		MTH3D_M_vSetYofVector ( &stCorrectMove, MTH_M_xMul ( MTH3D_M_xGetYofVector(&stMaxMove), MTH_M_xSign(MTH3D_M_xGetYofVector(&stMove))) );

	if (MTH_M_bGreater(MTH_M_xAbs(MTH3D_M_xGetZofVector(&stMove)),MTH3D_M_xGetZofVector(&stMaxMove)))
		MTH3D_M_vSetZofVector ( &stCorrectMove, MTH_M_xMul ( MTH3D_M_xGetZofVector(&stMaxMove), MTH_M_xSign(MTH3D_M_xGetZofVector(&stMove))) );

	MAT_fn_vRotateVector ( &stCorrectMove, hMatrix, &stCorrectMove );

	{
	struct MTH3D_tdstVector_ stNewPosition;

	MTH3D_M_vAddVector ( &stNewPosition, p_stPreviousPosition, &stCorrectMove );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stNewPosition );
	}
}

void __cdecl MEC_fn_vAdjustScaleData
(
	struct DNM_stDynamics *p_stDynamic,
	struct MAT_tdstTransformation_* hMatrix,
	struct MAT_tdstTransformation_* hInvMatrix
)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stTranslation, stNewPosition;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	MEC_fn_vInvertMatrix (p_stDynamic,hInvMatrix,hMatrix);

	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vSubVector ( &stTranslation, p_stCurrentPosition, p_stPreviousPosition);

	MAT_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
	MEC_fn_vAdjustScaleVector ( p_stDynamic, &stTranslation );
	MAT_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );

	MTH3D_M_vAddVector ( &stNewPosition, p_stPreviousPosition, &stTranslation );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stNewPosition );

	MTH3D_M_vCopyVector ( &stTranslation, DNM_M_pDynamicsGetImposeSpeed(p_stDynamic) );
	if (!DNM_M_bDynamicsIsRelativeImposeSpeed(p_stDynamic)) MAT_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
	MEC_fn_vAdjustScaleVector ( p_stDynamic, &stTranslation );
	if (!DNM_M_bDynamicsIsRelativeImposeSpeed(p_stDynamic)) MAT_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );
	DNM_M_vDynamicsSetImposeSpeed (p_stDynamic,&stTranslation);

	MTH3D_M_vCopyVector ( &stTranslation, DNM_M_pDynamicsGetProposeSpeed(p_stDynamic) );
	if (!DNM_M_bDynamicsIsRelativeProposeSpeed(p_stDynamic)) MAT_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
	MEC_fn_vAdjustScaleVector ( p_stDynamic, &stTranslation );
	if (!DNM_M_bDynamicsIsRelativeImposeSpeed(p_stDynamic)) MAT_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );
	DNM_M_vDynamicsSetProposeSpeed (p_stDynamic,&stTranslation);

	MTH3D_M_vCopyVector ( &stTranslation, DNM_M_pDynamicsGetAddSpeed(p_stDynamic) );
	if (!DNM_M_bDynamicsIsRelativeAddSpeed(p_stDynamic)) MAT_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
	MEC_fn_vAdjustScaleVector ( p_stDynamic, &stTranslation );
	if (!DNM_M_bDynamicsIsRelativeImposeSpeed(p_stDynamic)) MAT_fn_vRotateVector ( &stTranslation, hMatrix, &stTranslation );
	DNM_M_vDynamicsSetAddSpeed (p_stDynamic,&stTranslation);
}

ACP_tdxBool MEC_fn_bCollision ( int* p_lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_ *p_stSupObj, struct MAT_tdstTransformation_ *p_stStartPosition, struct MAT_tdstTransformation_ *p_stEndPosition, ACP_tdxBool bBackFace )
{
	int lCounter;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct DNM_stMecObstacle stHandObstacle;
	struct MTH3D_tdstVector_ stMove, stVector, stTmpHandVector;
	struct MTH3D_tdstVector_ *p_stStartTranslation, *p_stEndTranslation;
	struct MTH3D_tdstVector_ stY;
	ACP_tdxBool bObstacleOk = FALSE;
	MTH_tdxReal xDotProd;
	ACP_tdxBool bWaterFace = FALSE;
	int lNbHandObstacle = 0;

	*p_lObstacle = 0;

	COL_fn_vResetNbCollidedEdges();
	*p_lObstacle = COL_lHaveITakeSThgIntoTheMug (p_stObstacle, p_stSupObj, p_stStartPosition, p_stEndPosition);

	p_stStartTranslation = POS_fn_vGetTranslationVectorReadOnly(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic));
	p_stEndTranslation = POS_fn_vGetTranslationVectorReadOnly(DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic));
	MTH3D_M_vSubVector ( &g_stPersoMoveForCollision, p_stEndTranslation, p_stStartTranslation );

	MEC_fn_EdgeAnalysisForCliff (p_stDynamic, *p_lObstacle, p_stObstacle);

	if (!bBackFace)
		MEC_fn_vDeleteBaseBackFace ( *p_lObstacle, p_stObstacle, p_stDynamic );

	MEC_fn_vDeleteNoCollidedGroundFace (*p_lObstacle, p_stObstacle, p_stDynamic);

	if (*p_lObstacle <= 0)
		return FALSE;

	if (DNM_M_bDynamicsIsHanging(p_stDynamic))
		MEC_fn_vDeleteHangingObstacle (*p_lObstacle, p_stObstacle, p_stDynamic);

	p_stStartTranslation = POS_fn_vGetTranslationVectorReadOnly(p_stStartPosition);
	p_stEndTranslation = POS_fn_vGetTranslationVectorReadOnly(p_stEndPosition);
	MTH3D_M_vSubVector ( &stMove, p_stStartTranslation, p_stEndTranslation );

	MEC_fn_vComputeCollisionTranslation (*p_lObstacle, p_stObstacle, &stMove);

	MAT_fn_vGetRotationVectorBaseJ ( p_stSupObj->hGlobalMatrix, &stY );

	for (lCounter = 0 ; lCounter < *p_lObstacle ; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			ACP_tdxBool bCollisionOk = TRUE;

			if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetMyMaterial(p_stTmpObstacle),C_xDNM_HAND_TYPE_GAME_MATERIAL))
			{
				bCollisionOk = FALSE;

				if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_HANG_TYPE_GAME_MATERIAL)
					&& MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle)
					&& !MEC_fn_bIsEdge(p_stTmpObstacle))
				{
					if (!lNbHandObstacle)
					{
						DNM_M_MecObstacleCopyClone ( &stHandObstacle, p_stTmpObstacle );
					}
					else
					{
						MTH3D_M_vAddVector ( &stTmpHandVector, DNM_M_p_stObstacleGetContact(&stHandObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
						DNM_M_ObstacleSetContact ( &stHandObstacle, &stTmpHandVector );
					}
					lNbHandObstacle++;
				}
			}

			else if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_WATER_TYPE_GAME_MATERIAL))
			{
				g_xZWater = MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
				lZWaterValidity = 0;

				if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetMyMaterial(p_stTmpObstacle),C_xDNM_WATER_TYPE_GAME_MATERIAL))
				{
					if (!bWaterFace)
					{

						xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stTmpObstacle),DNM_M_pObstacleGetZoneMove(p_stTmpObstacle) );

						if ( MTH_M_bGreater ( MTH_M_xAbs ( MTH3D_M_xGetZofVector (DNM_M_pObstacleGetZoneMove(p_stTmpObstacle))), MTH_M_xConstFloatToReal(0.03f) ) )
						{
							if ( MTH_M_bLess(xDotProd, MTH_C_ZERO) )
							{
								MEC_fn_vReportCollision (p_stDynamic, p_stSupObj, 1, p_stTmpObstacle, 0);

								bCollisionOk = fn_bBrainWaterCollideSO(p_stSupObj);
								bWaterFace = TRUE;
							}
							else
								bCollisionOk = FALSE;
						}
						else
						{
							MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), DNM_M_pObstacleGetZonePosition(p_stTmpObstacle) );
							MTH3D_M_vAddVector ( &stVector, &stVector, DNM_M_pObstacleGetZoneMove(p_stTmpObstacle) );

							xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stTmpObstacle),&stVector );

							if (MTH_M_bLessEqual(xDotProd,MTH_C_ZERO))
							{
								MEC_fn_vReportCollision (p_stDynamic, p_stSupObj, 1, p_stTmpObstacle, 0);
								bCollisionOk = fn_bBrainWaterCollideSO(p_stSupObj);
								bWaterFace = TRUE;
							}
							else
								bCollisionOk = FALSE;
						}

						if (MTH_M_bGreater(MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetNorm(p_stTmpObstacle)),MTH_C_ZERO))
							bCollisionOk = FALSE;
					}
					else
						bCollisionOk = FALSE;
				}
				else
					bCollisionOk = FALSE;
			}

			else if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL))
			{

				if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_CLIMB_TYPE_GAME_MATERIAL))
					bCollisionOk = (ACP_tdxBool)DNM_M_bDynamicsIsClimb(p_stDynamic);

				else if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_GI_TYPE_GAME_MATERIAL))
					bCollisionOk = (ACP_tdxBool)DNM_M_bDynamicsIsGi(p_stDynamic);

				else if (MEC_fn_bTestMaskGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_COLLISION_REPORT_MASK))
				{
					bCollisionOk = FALSE;
					MEC_fn_vReportCollision (p_stDynamic, p_stSupObj, 1, p_stTmpObstacle, 0);
				}

				else
					bCollisionOk = FALSE;
			}

			if (!bCollisionOk)
				MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
			else
				bObstacleOk = TRUE;
		}
	}

	if (lNbHandObstacle)
	{
		MTH3D_M_vDivScalarVector ( &stTmpHandVector, DNM_M_p_stObstacleGetContact(&stHandObstacle), (MTH_tdxReal)lNbHandObstacle );
		DNM_M_ObstacleSetContact ( &stHandObstacle, &stTmpHandVector );
		MEC_fn_vReportCollision (p_stDynamic, p_stSupObj, 1, &stHandObstacle, 0);
	}

	return bObstacleOk;
}

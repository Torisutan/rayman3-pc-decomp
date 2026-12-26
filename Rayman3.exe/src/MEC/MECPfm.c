#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "LST.h"
#include "MEC.h"
#include "SCT.h"
#include "SPO.h"
#include "POS.h"

void POS_fn_vRotateVector ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource );

#define MEC_M_vPfmSubVector(_d, _a, _b) { MTH3D_M_vSubVector((_d), (_a), (_b)); }

#define MEC_M_vPfmCross(_d, _a, _b)                                             \
    {                                                                          \
        (_d)->xX = MEC_M_xPfmCrossComponent((_a)->xY, (_b)->xZ, (_a)->xZ, (_b)->xY); \
        (_d)->xY = MEC_M_xPfmCrossComponent((_a)->xZ, (_b)->xX, (_a)->xX, (_b)->xZ); \
        (_d)->xZ = MEC_M_xPfmCrossComponent((_a)->xX, (_b)->xY, (_a)->xY, (_b)->xX); \
    }

#define MEC_M_vPfmNormalize(_v)                                                \
    {                                                                          \
        float _xZ = (_v)->xZ, _xY = (_v)->xY, _xX = (_v)->xX; \
        xNorm = MEC_xPfmSqrt(MEC_xPfmSqr3(_xX, _xY, _xZ)); \
        if (xNorm != 0.0f)                                                     \
        {                                                                      \
            xNorm = 1.0f / xNorm;                                              \
            (_v)->xX = xNorm * _xX;                                            \
            (_v)->xY = xNorm * (_v)->xY;                                       \
            (_v)->xZ = xNorm * (_v)->xZ;                                       \
        }                                                                      \
    }

__inline void MEC_vPfmSubVector(struct MTH3D_tdstVector_* _p_stDst, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    MTH3D_M_vSubVector(_p_stDst, _p_stA, _p_stB);
}

__inline float MEC_M_xPfmCrossComponent(float _xA, float _xB, float _xC, float _xD)
{
    float _xResult;
    _xResult = _xA * _xB - _xC * _xD;
    return _xResult;
}

__inline float MEC_xPfmSqrt(float _x) { float _r; _r = (float)sqrt((double)(_x)); return _r; }

__inline float MEC_xPfmSqr3(float _x, float _y, float _z) { float _r; _r = _x * _x + _y * _y + _z * _z; return _r; }

void MEC_fn_vSetPlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct HIE_tdstSuperObject_* hFatherSupObj)
{
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x40000000) ? 1 : 0))
    {
        p_stDynamic->m_tdstDynamicsComplexBlock.m_hPlatform = hFatherSupObj;
        LST2_M_DynamicIsolate(hSupObj);
        LST2_M_DynamicAddTail(hFatherSupObj, hSupObj);
    }
}

void __cdecl MEC_fn_vCutPlatformLink (struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_ *hSupObj)
{
	if (DNM_M_bDynamicsIsLockPlatform (p_stDynamic)) return;
	HIE_fn_vInvalidateSuperObject (&DNM_M_hDynamicsGetPlatformSO (p_stDynamic));
	fn_vReputCharacterSuperObjectAtTheWorld (hSupObj);
}

void MEC_fn_vForcePlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct HIE_tdstSuperObject_* hFatherSupObj)
{
    unsigned int ulFlags;

    MEC_fn_vSetPlatformLink(p_stDynamic, hSupObj, hFatherSupObj);
    ulFlags = p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags;
    ulFlags |= 0x40000000;
    p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
    p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
}

void MEC_fn_vFreePlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj)
{
	DNM_M_bDynamicsSetLockPlatform (p_stDynamic, FALSE);
	MEC_fn_vCutPlatformLink ( p_stDynamic, hSupObj );
}

void MEC_fn_vDynamicComputeAbsoluteMatrix (
	struct DNM_stDynamics *p_stDynamic,
	struct HIE_tdstSuperObject_* hSupObj,
	struct MAT_tdstTransformation_* hPreviousMatrix,
	struct MAT_tdstTransformation_* hInvPreviousMatrix,
	struct MAT_tdstTransformation_* hCurrentMatrix )
{
	struct MAT_tdstTransformation_ stMatrix;
	struct MAT_tdstTransformation_ *hMatrix;
	struct MAT_tdstTransformation_ *hPreviousDynamicMatrix, *hCurrentDynamicMatrix;
	struct MTH3D_tdstVector_ stVector;
	struct MTH3D_tdstVector_ stI, stJ, stK;
	struct MTH3D_tdstVector_ *p_stContact;

	hPreviousDynamicMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	hCurrentDynamicMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	hMatrix = &stMatrix;
	MAT_fn_vCompose ( hMatrix, hCurrentMatrix, hInvPreviousMatrix );

	p_stContact = DNM_M_pDynamicsGetContact (p_stDynamic);
	MTH3D_M_vCopyVector ( &stVector, POS_fn_p_stGetTranslationVector(hCurrentDynamicMatrix) );
	MTH3D_M_vSubVector ( &stVector, &stVector, p_stContact );
	MTH3D_M_vSetXofVector ( &stVector, MTH_C_ZERO );
	MTH3D_M_vSetYofVector ( &stVector, MTH_C_ZERO );

	MAT_fn_vCompose ( hPreviousDynamicMatrix, hMatrix, hPreviousDynamicMatrix );
	MAT_fn_vCompose ( hCurrentDynamicMatrix, hMatrix, hCurrentDynamicMatrix );

	if (!DNM_M_bDynamicsIsStickOnPlatform(p_stDynamic) && !MAT_fn_bAreRotationEquivalent (hPreviousMatrix,hCurrentMatrix) )
	{
		MAT_fn_vGetRotationVectors ( hPreviousDynamicMatrix, &stI, &stJ, &stK );
		MTH3D_M_vSetZofVector ( &stJ, MTH_C_ZERO );
		MTH3D_M_vNormalizeVector ( &stJ, &stJ );
		MTH3D_M_vSetBaseKVector( &stK );
		MTH3D_M_vCrossProductVectorWithoutBuffer ( &stI, &stJ, &stK );
		MTH3D_M_vNormalizeVector ( &stI, &stI );
		MAT_fn_vInitTransformationAndType ( hPreviousDynamicMatrix, MAT_eTransform_Rotation, &stI, &stJ, &stK, POS_fn_p_stGetTranslationVector(hPreviousDynamicMatrix) );
		MAT_fn_vSetScale ( hPreviousDynamicMatrix, &DNM_M_pstGetBaseBlock(p_stDynamic)->m_stScale );

		MAT_fn_vGetRotationVectors ( hCurrentDynamicMatrix, &stI, &stJ, &stK );
		MTH3D_M_vSetZofVector ( &stJ, MTH_C_ZERO );
		MTH3D_M_vNormalizeVector ( &stJ, &stJ );
		MTH3D_M_vSetBaseKVector( &stK );
		MTH3D_M_vCrossProductVectorWithoutBuffer ( &stI, &stJ, &stK );
		MTH3D_M_vNormalizeVector ( &stI, &stI );
		MAT_fn_vInitTransformationAndType ( hCurrentDynamicMatrix, MAT_eTransform_Rotation, &stI, &stJ, &stK, POS_fn_p_stGetTranslationVector(hCurrentDynamicMatrix) );
		MAT_fn_vSetScale ( hCurrentDynamicMatrix, &DNM_M_pstGetBaseBlock(p_stDynamic)->m_stScale );
	}

	POS_fn_vCopyMatrix ( HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj), hCurrentDynamicMatrix );
	HIE_fn_vComputeNewRelativeMatrix (hSupObj);
}

void MEC_fn_vInertiaCoeff(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT,
MTH_tdxReal xInertiaX, MTH_tdxReal xInertiaY, MTH_tdxReal xInertiaZ,
struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix)
{
    struct MTH3D_tdstVector_ stTranslation, stPreviousTranslation, stMove, stNewPosition;
    struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
    struct MTH3D_tdstVector_ *p_stCurrentPosition, *p_stPreviousPosition;
    struct MTH3D_tdstVector_ *p_stSpeed;

    MTH_tdxReal Ux, Uy, Uz;
    MTH_tdxReal Vx, Vy, Vz;
    MTH_tdxReal xEpsilon, xFps;

    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

    p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
    p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );

    MTH3D_M_vSubVector (&stTranslation, p_stCurrentPosition, p_stPreviousPosition);

    MEC_fn_vInvertMatrix (p_stDynamic, hInvMatrix, hMatrix);

    p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed ( p_stDynamic );
    MTH3D_M_vMulScalarVector (&stPreviousTranslation, xDT, p_stSpeed);

    if (!DNM_M_bDynamicsIsMechanicChange(p_stDynamic))
        MTH3D_M_vSubVector (&stPreviousTranslation, &stPreviousTranslation, DNM_M_pDynamicsGetInertiaTranslation(p_stDynamic));

    POS_fn_vRotateVector ( &stTranslation, hInvMatrix, &stTranslation );
    POS_fn_vRotateVector ( &stPreviousTranslation, hInvMatrix, &stPreviousTranslation );

    MTH3D_M_vGetVectorElements ( &Ux, &Uy, &Uz, &stTranslation );
    MTH3D_M_vGetVectorElements ( &Vx, &Vy, &Vz, &stPreviousTranslation );

    Vx = MTH_M_xAdd ( MTH_M_xMul(xInertiaX, MTH_M_xSub(Vx, Ux)), Ux);
    Vy = MTH_M_xAdd ( MTH_M_xMul(xInertiaY, MTH_M_xSub(Vy, Uy)), Uy);
    Vz = MTH_M_xAdd ( MTH_M_xMul(xInertiaZ, MTH_M_xSub(Vz, Uz)), Uz);

    MTH3D_M_vSetVectorElements ( &stMove, Vx, Vy, Vz );

    xFps = MTH_M_xDiv ( MTH_C_ONE, xDT );
    xEpsilon = MTH_M_xAdd ( MTH_M_xDiv(MTH_M_xMul(MTH_M_xSub(xFps, 60.0f), 0.000001f), 140.0f),
    MTH_M_xDiv(MTH_M_xMul(MTH_M_xSub(200.0f, xFps), 0.0001f), 140.0f) );

    POS_fn_vRotateVector ( &stMove, hMatrix, &stMove );

    MEC_fn_vRoundVector (&stMove, xEpsilon);

    MTH3D_M_vAddVector ( &stNewPosition, p_stPreviousPosition, &stMove );
    {
        struct MTH4D_tdstVector_ *p_stTrans = &hCurrentMatrix->stTransformMatrix.stCol_3;
        if (hCurrentMatrix->eType == MAT_eTransform_Identity)
            hCurrentMatrix->eType = MAT_eTransform_Translation;
        MTH3D_M_vCopyVector(p_stTrans, &stNewPosition);
        p_stTrans->xW = 1.0f;
    }
}

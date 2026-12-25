#include <stddef.h>
#include "MTH.h"
#include "AI.h"
#include "GAM.h"
#include "HDL.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "PLD.h"
#include "SPO.h"
#include "POS.h"

#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

#define MEC_M_vCrossWithoutBuffer(_d, _a, _b)                                 \
    {                                                                          \
        (_d)->xX = MEC_M_xCrossComponent((_a)->xY, (_b)->xZ, (_a)->xZ, (_b)->xY); \
        (_d)->xY = MEC_M_xCrossComponent((_a)->xZ, (_b)->xX, (_a)->xX, (_b)->xZ); \
        (_d)->xZ = MEC_M_xCrossComponent((_a)->xX, (_b)->xY, (_a)->xY, (_b)->xX); \
    }

static __inline
void POS_fn_vSetZTranslationInlined( struct MAT_tdstTransformation_* _hMatrix, MTH_tdxReal _xZ )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	_hMatrix->stTransformMatrix.stCol_3.xZ = _xZ;
}

static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

void POS_fn_vMulMatrixMatrix ( struct MAT_tdstTransformation_* _hDest , struct MAT_tdstTransformation_* _hA , struct MAT_tdstTransformation_* _hB ) ;
void POS_fn_vRotatePositionAroundAxis(struct MAT_tdstTransformation_* _hPos, struct MTH3D_tdstVector_* _p_stAxisVector, MTH_tdxReal _xAngle);
void POS_fn_vSetIdentityMatrix ( struct MAT_tdstTransformation_* _hMatrix );
void POS_fn_vSetRotationMatrix ( struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stI , struct MTH3D_tdstVector_ *_p_stJ , struct MTH3D_tdstVector_ *_p_stK );
static __inline
void POS_fn_vSetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH4D_tdstVector_ *p_stColumn = (struct MTH4D_tdstVector_ *)POS_fn_p_stGetTranslationVector( _hMatrix );
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector( (struct MTH3D_tdstVector_ *)p_stColumn, _p_stTrs );
	p_stColumn->xW = 1.0f;
}

static __inline
void POS_fn_vCopyMatrix (struct MAT_tdstTransformation_* _hDst, struct MAT_tdstTransformation_* _hSrc)
{
	M_CheckPointer(_hDst);
	M_CheckPointer(_hSrc);
	memcpy (_hDst , _hSrc , sizeof (struct MAT_tdstTransformation_));
}

__inline void MEC_vSetTranslation(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_hMatrix->eType == MAT_eTransform_Identity)
        _hMatrix->eType = MAT_eTransform_Translation;
    MTH3D_M_vCopyVector(&_hMatrix->stTransformMatrix.stCol_3, _p_stVector);
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

int DNM_fn_eIdentityCardGetType(DNM_tdxHandleToMecIdentityCard _hCurrent)
{
    return ((struct DNM_stDynamicsBaseBlock*)_hCurrent)->m_lObjectType;
}

long MEC_fn_lComputeCall(struct DNM_stDynamics *p_stDynamic,
struct HIE_tdstSuperObject_ *hSupObj,
MTH_tdxReal xDT, MTH_tdxReal xCoef)
{
    long lNbFrame, lCall;
    struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
    struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
    struct MTH3D_tdstVector_ stVector;

    hCurrentMatrix       = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix      = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    p_stPreviousPosition = POS_fn_p_stGetTranslationVector(hPreviousMatrix);
    p_stCurrentPosition  = POS_fn_p_stGetTranslationVector(hCurrentMatrix);

    MTH3D_M_vSubVector(&stVector, p_stCurrentPosition, p_stPreviousPosition);

    if ((fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_RAYMAN_CUSTOM_BIT)
        == C_ulDNM_RAYMAN_CUSTOM_BIT)
    {
        lCall = MTH_M_xRealToLong(MTH_M_xAdd(
        MTH_M_xMul(MTH_M_xDiv(MTH3D_M_xNormVector(&stVector),
        C_ulDNM_RAYMAN_ZDM_RADIUS),
        xCoef),
        MTH_C_ONE));
    }
    else
    {

        lNbFrame = MTH_M_xRealToLong(ceil(MTH_M_xDiv(xDT, M_xGetFrameLength(g_stEngineStructure.stEngineTimer))));
        lCall = 1;
        if (lNbFrame > 4 && MTH_M_bGreater(MTH3D_M_xNormVector(&stVector), MTH_C_Inv2))
            lCall = 2;
    }

    return lCall;
}

void FUN_005099c0(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT)
{
    if (!DNM_M_bDynamicsIsNoGravity(p_stDynamic))
        POS_fn_vSetZTranslationInlined(DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic),
            MTH_M_xAdd(MTH_M_xMul(MTH3D_M_xGetZofVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), xDT), POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic))->xZ));
}

void MEC_vImposeRotationMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hRotationMatrix)
{
    typedef union { struct MTH3D_tdstVector_ v; unsigned int auWords[3]; } UV3;
    UV3 stDelta;
    unsigned int ulFlags;
    if (p_stDynamic != NULL)
    {
        if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
        {
            p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000000;
            MAT_fn_vGetRotationMatrix(hRotationMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix);
            MTH3D_M_vSubVector(&stDelta.v, &hRotationMatrix->stTransformMatrix.stCol_3, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
            ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[0] = stDelta.auWords[0]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[1] = stDelta.auWords[1]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[2] = stDelta.auWords[2];
            if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) { MEC_fn_vCancelTilt(p_stDynamic); }
        }
    }
}

void MEC_vImposeRotationVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stX, struct MTH3D_tdstVector_* p_stY, struct MTH3D_tdstVector_* p_stZ)
{
    unsigned int ulFlags;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xX = p_stX->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xY = p_stX->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xZ = p_stX->xZ; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xX = p_stY->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xY = p_stY->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xZ = p_stY->xZ; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xX = p_stZ->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xY = p_stZ->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xZ = p_stZ->xZ;
        ulFlags = p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x20000000; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
    }
}

void MEC_vImposeRelativeRotation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstMatrix_* p_stRotationMatrix)
{
    struct MAT_tdstTransformation_ stTmp;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_fn_vInitTransformationAndType(&stTmp, MAT_eTransform_Rotation, &p_stRotationMatrix->stCol_0, &p_stRotationMatrix->stCol_1, &p_stRotationMatrix->stCol_2, NULL);
        MAT_fn_vCompose(hCurrentMatrix, hCurrentMatrix, &stTmp);
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) { MEC_fn_vCancelTilt(p_stDynamic); }
    }
}

void MEC_vImposeTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector)
{
    typedef union { struct MTH3D_tdstVector_ v; unsigned int auWords[3]; } UV3;
    UV3 stDelta;
    unsigned int ulFlags;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        ulFlags = p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x80000000; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
        MTH3D_M_vSubVector(&stDelta.v, p_stVector, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
        ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[0] = stDelta.auWords[0]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[1] = stDelta.auWords[1]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[2] = stDelta.auWords[2];
        p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX = 0.0f; p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY = 0.0f; p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ = 0.0f;
    }
}

void MEC_vInitTranslation(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MTH3D_tdstVector_* p_stVector)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;
    struct MAT_tdstTransformation_* hAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_* hPrevPreviousMatrix;

    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)
    {
        MEC_vSetTranslation(hSupObj->hGlobalMatrix, p_stVector);
    }
    else
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        hPreviousMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
        hPrevPreviousMatrix = hSupObj->hGlobalMatrix;
        MEC_vSetTranslation(hCurrentMatrix, p_stVector);
        MEC_vSetTranslation(hPreviousMatrix, p_stVector);
        *hPrevPreviousMatrix = *hCurrentMatrix;
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0)
        {
            hAbsolutePreviousMatrix = &p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            hPreviousMatrix = &p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MEC_vSetTranslation(hAbsolutePreviousMatrix, p_stVector);
            MEC_vSetTranslation(hPreviousMatrix, p_stVector);
        }
    }
    HIE_fn_vComputeNewRelativeMatrix(hSupObj);
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xX = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xY = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xZ = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 2) ? 1 : 0)
    {
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xX = 0.0f;
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xY = 0.0f;
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xZ = 0.0f;
    }
}

void __cdecl MEC_fn_vImposeActorMatrix(struct HIE_tdstSuperObject_ *hSupObj)
{
    struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;
    struct MAT_tdstTransformation_ *hAbsolutePreviousMatrix, *hPrevPreviousMatrix;
    struct MAT_tdstTransformation_* hGlobalMatrix;
    struct DNM_stDynamics *p_stDynamic;

    p_stDynamic = fn_p_stDynamGetDynamicsSO(hSupObj);
    if (!p_stDynamic) return;

    hCurrentMatrix  = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    hGlobalMatrix   = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj);

    POS_fn_vCopyMatrix(hCurrentMatrix, hGlobalMatrix);
    POS_fn_vCopyMatrix(hPreviousMatrix, hGlobalMatrix);
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
    DNM_M_vDynamicsSetActorMove(p_stDynamic, 1  );

    if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
    {
        hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(p_stDynamic);
        hPrevPreviousMatrix     = DNM_M_p_stDynamicsGetPrevPreviousMatrix(p_stDynamic);

        POS_fn_vCopyMatrix(hAbsolutePreviousMatrix, hGlobalMatrix);
        POS_fn_vCopyMatrix(hPrevPreviousMatrix, hGlobalMatrix);
    }
}

void MEC_vTurnAroundZAxis
(
	struct DNM_stDynamics *p_stDynamic,
	MTH_tdxReal xAngle
)
{
	struct MAT_tdstTransformation_* hCurrentMatrix;
	struct MTH3D_tdstVector_ stVectorZ;
	struct MTH3D_tdstVector_ stMove;

	if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;
	if (MTH_M_bIsNull(xAngle)) return;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	if (DNM_M_bDynamicsIsTilt(p_stDynamic))
	{
		struct MTH3D_tdstVector_ stI, stJ, stK;
		MTH_tdxReal xCos, xSin;

		struct MAT_tdstTransformation_* hMatrix;
		struct MAT_tdstTransformation_ stMatrix;
		hMatrix = &stMatrix;

		xCos = MTH_M_xCos ( xAngle );
		xSin = MTH_M_xSin ( xAngle );

		POS_fn_vGetTranslationVector ( hCurrentMatrix, &stMove );

		POS_fn_vSetIdentityMatrix ( hMatrix );
		MTH3D_M_vSetVectorElements ( &stI, xCos, xSin, MTH_C_ZERO );
		MTH3D_M_vSetVectorElements ( &stJ, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO );
		MTH3D_M_vSetBaseKVector ( &stK );

		POS_fn_vSetRotationMatrix ( hMatrix, &stI, &stJ, &stK );
		POS_fn_vMulMatrixMatrix ( hCurrentMatrix, hMatrix, hCurrentMatrix );

		POS_fn_vSetTranslationVector ( hCurrentMatrix, &stMove );
		return;
	}
	POS_fn_vGetTranslationVector ( hCurrentMatrix, &stMove );
	MTH3D_M_vSetVectorElements ( &stVectorZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_MinusONE );
	POS_fn_vRotatePositionAroundAxis (hCurrentMatrix, &stVectorZ, xAngle);
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stMove );
}

void __cdecl DNM_fn_vSetHangingLimit(struct DNM_stDynamics *p_stDynamic,
                                     MTH_tdxReal xValue)
{
    if (MEC_fn_bIsPlatform(p_stDynamic))
    {
        struct HIE_tdstSuperObject_ *hPlatformSO = DNM_M_hDynamicsGetPlatformSO(p_stDynamic);
        struct MAT_tdstTransformation_* hGlobal = HIE_fn_hGetSuperObjectGlobalMatrix(hPlatformSO);
        MTH_tdxReal xPlatformZ = MTH3D_M_xGetZofVector(
            POS_fn_p_stGetTranslationVector(hGlobal));
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, MTH_M_xSub(xValue, xPlatformZ));
    }
    else
    {
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, xValue);
    }
}

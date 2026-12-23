#include <stddef.h>
#include <string.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_memory.h"
#include "SPO.h"

void POS_fn_vSetRotationMatrix ( struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stI , struct MTH3D_tdstVector_ *_p_stJ , struct MTH3D_tdstVector_ *_p_stK );

#define MTH3D_M_xVectorGap(VectA, VectB)                                                \
                        (MTH_M_xSqrt( MTH3D_M_xVectorGapSqr(VectA, VectB) ))
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )

typedef struct tdst3dData_* MS_tdxHandleTo3dData;
typedef struct tdstDynam_* MS_tdxHandleToDynam;
typedef struct tdstSectInfo_* MS_tdxHandleToSectInfo;

#define MTH3D_M_xSqrVector( VectA) \
                MTH_M_xAdd( \
                 MTH_M_xAdd( \
                        MTH_M_xSqr((VectA)->xX), \
                        MTH_M_xSqr((VectA)->xY) \
                           ), \
                MTH_M_xSqr((VectA)->xZ) )

#define MTH_M_xDiv( A, B) ((A) / (B))

#define MTH3D_M_bIsNullVector( VectA ) \
                ( MTH_M_bEqualZero((VectA)->xX) && MTH_M_bEqualZero((VectA)->xY) && MTH_M_bEqualZero((VectA)->xZ) )
#define MTH3D_M_xInvNormVector( VectA ) \
                ( MTH_C_ONE / MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) ) )
#define MTH3D_M_vNormalizeVector(VectDest, VectA) \
         { \
            register MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA); \
            MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA ); \
         }

float CAM_fn_xSetAngleInInterval02Pi(float _xAngle);

typedef struct tdstCineinfo_* MS_tdxHandleToCineinfo;
static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

__inline float MTH_xDotProduct3(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2)
{
    float xRet;
    xRet = _x1 * _x2 + _y1 * _y2 + _z1 * _z2;
    return xRet;
}

__inline void CAM_fn_vSetTranslationInline(struct MAT_tdstTransformation_* hMatrix, float* p_stTrs)
{
    if (hMatrix->eType == 1) hMatrix->eType = 2;
    *(int*)&hMatrix->stTransformMatrix.stCol_3.xX = *(int*)&p_stTrs[0];
    *(int*)&hMatrix->stTransformMatrix.stCol_3.xY = *(int*)&p_stTrs[1];
    *(int*)&hMatrix->stTransformMatrix.stCol_3.xZ = *(int*)&p_stTrs[2];
    hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

__inline float CAM_M_xVectorGapProj(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float xResult, xSqr, xZ, xY, xX;
    xX = _p_stA->xX - _p_stB->xX; xY = _p_stA->xY - _p_stB->xY; xZ = _p_stA->xZ - _p_stB->xZ;
    MTH_SQR3_TO(xSqr, xX, xY, xZ);
    xResult = (float)sqrt((double)(xSqr));
    return xResult;
}

__inline float CAM_M_xVectorGapProjZ(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float xResult, xSqr, xZ, xY, xX;
    xZ = _p_stA->xZ - _p_stB->xZ; xY = _p_stA->xY - _p_stB->xY; xX = _p_stA->xX - _p_stB->xX;
    MTH_SQR3_TO(xSqr, xX, xY, xZ);
    xResult = (float)sqrt((double)(xSqr));
    return xResult;
}

__inline void CAM_M_vCopyVectorRail(struct MTH3D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stSrc)
{
    MTH3D_M_vCopyVector(_p_stDest, _p_stSrc);
}

__inline float CAM_M_xSqrDot(struct MTH3D_tdstVector_* _p_stA)
{
    return MTH_xDotProduct3(_p_stA->xX, _p_stA->xX, _p_stA->xY, _p_stA->xY, _p_stA->xZ, _p_stA->xZ);
}

__inline void CAM_M_vSubVectorPlain(struct MTH3D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    _p_stDest->xX = _p_stA->xX - _p_stB->xX; _p_stDest->xY = _p_stA->xY - _p_stB->xY; _p_stDest->xZ = _p_stA->xZ - _p_stB->xZ;
}

__inline void CAM_M_vMulScalarPlain(struct MTH3D_tdstVector_* _p_stDest, float _xK, struct MTH3D_tdstVector_* _p_stA)
{
    _p_stDest->xX = _xK * _p_stA->xX; _p_stDest->xY = _xK * _p_stA->xY; _p_stDest->xZ = _xK * _p_stA->xZ;
}

__inline void CAM_M_vAddVectorPlain(struct MTH3D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    _p_stDest->xX = _p_stA->xX + _p_stB->xX; _p_stDest->xY = _p_stA->xY + _p_stB->xY; _p_stDest->xZ = _p_stA->xZ + _p_stB->xZ;
}

__inline float CAM_M_xDotPlain(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    return MTH_xDotProduct3(_p_stA->xX, _p_stB->xX, _p_stA->xY, _p_stB->xY, _p_stA->xZ, _p_stB->xZ);
}

__inline float CAM_M_xVectorGapSqrRail(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float xResult;
    float xZ, xY, xX;
    xZ = _p_stA->xZ - _p_stB->xZ; xY = _p_stA->xY - _p_stB->xY; xX = _p_stA->xX - _p_stB->xX;
    MTH_SQR3_TO(xResult, xX, xY, xZ);
    return xResult;
}

__inline void CAM_M_vSubVectorRail(struct MTH3D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    *(float*)&_p_stDest->xX = _p_stA->xX - _p_stB->xX; *(float*)&_p_stDest->xY = _p_stA->xY - _p_stB->xY; *(float*)&_p_stDest->xZ = _p_stA->xZ - _p_stB->xZ;
}

__inline void CAM_M_vNormalizeVectorRail(struct MTH3D_tdstVector_* _p_stV)
{
    float xNorm;
    xNorm = MTH_xSqrt(MTH3D_M_xSqrVector(_p_stV)); if (xNorm != 0.0f) { xNorm = 1.0f / xNorm; _p_stV->xX = xNorm * _p_stV->xX; _p_stV->xY = xNorm * _p_stV->xY; _p_stV->xZ = xNorm * _p_stV->xZ; }
}

__inline void CAM_M_vMulAddVectorRail(struct MTH3D_tdstVector_* _p_stDest, float _xK, struct MTH3D_tdstVector_* _p_stV, struct MTH3D_tdstVector_* _p_stA)
{
    _p_stDest->xX = _p_stA->xX + _xK * _p_stV->xX; _p_stDest->xY = _p_stA->xY + _xK * _p_stV->xY; _p_stDest->xZ = _p_stA->xZ + _xK * _p_stV->xZ;
}

__inline unsigned char CAM_fn_bPersoIsMovingInline(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stMove)
{
    union { struct MTH3D_tdstVector_ v; int i[3]; } stMove;
    float xNorm;

    CAM_fn_vAverageSpeed(_p_stStruct->hCineinfo, CAM_g_stCameraConstants.xAverageForComputeLinearSpeed, &stMove.v);
    xNorm = MTH_xSqrt(MTH3D_M_xSqrVector(&stMove.v));
    if (xNorm > CAM_g_stCameraConstants.xMinLinearSpeedTgtPerso)
    {
        if (_p_stMove)
        {
            *(int*)&_p_stMove->xX = stMove.i[0]; *(int*)&_p_stMove->xY = stMove.i[1]; *(int*)&_p_stMove->xZ = stMove.i[2];
        }
        return 1;
    }

    if (_p_stMove)
    {
        MTH3D_M_vNullVector(_p_stMove);
    }

    return 0;
}

void CAM_memcpy(void* dest, void* src, int size)
{
    register int* psrc = (int*)src;
    register int* pdest = (int*)dest;
    register int lsize = size;
    while (lsize >= 4)
    {
        *pdest++ = *psrc++;
        lsize -= 4;
    }
    while (lsize)
    {
        *((char*)pdest++) = *((char*)psrc++);
        lsize--;
    }
}

void CAM_fn_vSetResetInternalFlag(struct tdstCineinfo_* _hCineInfo, unsigned short* _p_uwCurrentValue, unsigned short* _p_uwVisibilityValue, unsigned short* _p_uwWorkValue, int _lTypeOfChange, int _lChangingMode, unsigned short _uwFlag)
{
    if (_lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
        if (_lChangingMode)
            *_p_uwWorkValue |= _uwFlag;
        else
            *_p_uwWorkValue &= ~_uwFlag;
    }
    else
    {
        if (_lChangingMode)
        {
            *_p_uwCurrentValue |= _uwFlag;
            *_p_uwVisibilityValue |= _uwFlag;
            *_p_uwWorkValue |= _uwFlag;
        }
        else
        {
            *_p_uwCurrentValue &= ~_uwFlag;
            *_p_uwVisibilityValue &= ~_uwFlag;
            *_p_uwWorkValue &= ~_uwFlag;
        }
    }
}

void CAM_fn_vForceCameraPos(struct HIE_tdstSuperObject_* _hSuperObjCamera, struct MTH3D_tdstVector_* _p_stPosition)
{
    struct DNM_stReport* p_stReport;

    p_stReport = fn_pstGetDNMReport(_hSuperObjCamera);

    CAM_fn_vSetTranslationInline(_hSuperObjCamera->hGlobalMatrix, (float*)_p_stPosition);
    CAM_fn_vSetTranslationInline(_hSuperObjCamera->hLocalMatrix, (float*)_p_stPosition);

    p_stReport->m_stAbsolutePrevSpeed.m_stLinear.xX = 0.0f; p_stReport->m_stAbsolutePrevSpeed.m_stLinear.xY = 0.0f; p_stReport->m_stAbsolutePrevSpeed.m_stLinear.xZ = 0.0f;

    if (!fn_bIsTransitionInProgress())
    {
        fn_vSectInfoInitForSingleCharacter(_hSuperObjCamera, _p_stPosition);
    }
}

void CAM_fn_vForceCameraTgt(struct HIE_tdstSuperObject_ *_hSuperObjCamera, struct MTH3D_tdstVector_ *_p_stPosition, struct MTH3D_tdstVector_ *_p_stRefAxisZ)
{
	struct tdstDynam_*		h_Dynam;
	struct DNM_stParsingDatas	*p_stParsingDatas;
	struct DNM_stReport			*p_stReport;
	struct MTH3D_tdstVector_		stX, stY, stZ;
	struct MTH3D_tdstVector_		stCameraPosition;

	h_Dynam = M_GetMSHandle(_hSuperObjCamera, Dynam);
	p_stReport = fn_pstGetDNMReport(_hSuperObjCamera);
	p_stParsingDatas = fn_p_stDynamGetParsingDatas(h_Dynam);

	{
		struct MTH3D_tdstVector_ *p_stTranslation = POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(_hSuperObjCamera));
		MTH3D_M_vCopyVector(&stCameraPosition, p_stTranslation);
	}

	MTH3D_M_vCopyVector(&stZ, _p_stRefAxisZ);
	CAM_fn_vComputeCameraSystemAxis(
		fn_p_stDynamGetDynamics(h_Dynam),
		_hSuperObjCamera,
		&stCameraPosition,
		_p_stPosition,
		&stX,
		&stY,
		&stZ);

	POS_fn_vSetRotationMatrix(HIE_fn_hGetSuperObjectMatrix(_hSuperObjCamera), &stX, &stY, &stZ);
	POS_fn_vSetRotationMatrix(HIE_fn_hGetSuperObjectGlobalMatrix(_hSuperObjCamera), &stX, &stY, &stZ);

	MTH3D_M_vCopyVector(DNM_M_p_stCPDGetTarget(p_stParsingDatas), _p_stPosition);
	MTH3D_M_vNullVector(DNM_M_p_stReportGetLastTgtMove(p_stReport));
}

ACP_tdxBool CAM_fn_bPersoIsMoving(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stMove)
{
    struct MTH3D_tdstVector_ stMove;

    CAM_fn_vAverageSpeed(_p_stStruct->hCineinfo, CAM_g_stCameraConstants.xAverageForComputeLinearSpeed, &stMove);
    if (MTH_M_bGreater(MTH_xSqrt(MTH3D_M_xSqrVector(&stMove)), CAM_g_stCameraConstants.xMinLinearSpeedTgtPerso))
    {
        if (_p_stMove)
        {
            MTH3D_M_vCopyVector(_p_stMove, &stMove);
        }
        return 1;
    }

    if (_p_stMove)
        MTH3D_M_vNullVector(_p_stMove);

    return 0;
}

ACP_tdxBool CAM_fn_bPersoIsTurning(struct HIE_tdstSuperObject_* _h_SuperObjPerso, float* _p_xAngularSpeed)
{
    float xAngle;
    struct DNM_stReport* p_stReport;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;

    if (_p_xAngularSpeed)
        *_p_xAngularSpeed = 0.0f;

    h_Dynam = _h_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam == NULL)
        return 0;
    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
    if (p_stDynamics == NULL)
        return 0;
    p_stReport = p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport;
    if (p_stReport == NULL)
        return 0;

    xAngle = p_stReport->m_stAbsoluteCurrSpeed.m_stAngular.m_xAngle;

    if (xAngle > CAM_g_stCameraConstants.xMinAngularSpeedTgtPerso)
    {
        if (_p_xAngularSpeed)
            *_p_xAngularSpeed = xAngle;
        return 1;
    }

    return 0;
}

ACP_tdxBool CAM_fn_bPersoOnFace(struct HIE_tdstSuperObject_* _h_SuperObjPerso, struct MTH3D_tdstVector_* _p_stNormal)
{
    struct DNM_stReport* param0;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;

    h_Dynam = _h_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam == NULL)
        return 0;
    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
    if (p_stDynamics == NULL)
        return 0;
    param0 = p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport;
    if (param0 == NULL)
        return 0;

    if (!(param0->m_ulCurrSurfaceState & 1))
        return 0;

    MTH3D_M_vCopyVector(_p_stNormal, &param0->m_stGround.m_stNorm);
    return 1;
}

struct HIE_tdstSuperObject_* CAM_fn_hGetFather(struct HIE_tdstSuperObject_* _h_SuperObjPerso)
{
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;

    if (_h_SuperObjPerso == NULL)
        return NULL;
    h_Dynam = _h_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam == NULL)
        return NULL;
    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
    if (p_stDynamics == NULL)
        return NULL;

    if (!((p_stDynamics->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0)) return NULL;

    return p_stDynamics->m_tdstDynamicsComplexBlock.m_hPlatform;
}

void CAM_fn_vComputeProjection(struct MTH3D_tdstVector_* _p_sDestVector, struct MTH3D_tdstVector_* _p_sSrcVector, struct MTH3D_tdstVector_* _p_sNormVector)
{
    MTH_tdxReal xScalar;
    struct MTH3D_tdstVector_ stNormPart;

    xScalar = MTH3D_M_xDotProductVector(_p_sSrcVector, _p_sNormVector);
    if (!MTH_M_bEqualZero(xScalar))
    {
        MTH3D_M_vMulScalarVector(&stNormPart, xScalar, _p_sNormVector);
        MTH3D_M_vSubVector(_p_sDestVector, _p_sSrcVector, &stNormPart);
    }
    else
    {
        MTH3D_M_vCopyVector(_p_sDestVector, _p_sSrcVector);
    }
}

float CAM_fn_xComputeRotation(struct MTH3D_tdstVector_* _p_stDestVector, struct MTH3D_tdstVector_* _p_stSrcVector, struct MTH3D_tdstVector_* _p_stAxisVector)
{
    MTH_tdxReal xCos;
    MTH_tdxReal xDenom, xNumer;

    if (MTH3D_M_bIsNullVector(_p_stSrcVector) || MTH3D_M_bIsNullVector(_p_stDestVector))
        return MTH_C_ZERO;

    xDenom = MTH_M_xMul(MTH3D_M_xSqrVector(_p_stSrcVector), MTH3D_M_xSqrVector(_p_stDestVector));
    xNumer = MTH3D_M_xDotProductVector(_p_stSrcVector, _p_stDestVector);
    xCos = MTH_M_xDiv(xNumer, MTH_M_xSqrt(xDenom));

    if (_p_stAxisVector)
    {
        MTH3D_M_vCrossProductVector(_p_stAxisVector, _p_stSrcVector, _p_stDestVector);
        if (!MTH3D_M_bIsNullVector(_p_stAxisVector))
        {
            MTH3D_M_vNormalizeVector(_p_stAxisVector, _p_stAxisVector);
        }
    }

    if (MTH_M_bLess(xCos, MTH_C_MinusONE))
        xCos = MTH_C_MinusONE;
    else if (MTH_M_bGreater(xCos, MTH_C_ONE))
        xCos = MTH_C_ONE;

    return (MTH_M_xACos(xCos));
}

ACP_tdxBool CAM_fn_bEqualVectorWithEpsilon(struct MTH3D_tdstVector_* _p_stVector1, struct MTH3D_tdstVector_* _p_stVector2, float _xEpsilon)
{
    struct MTH3D_tdstVector_ stDiffVector;
    MTH_tdxReal xDist;

    MTH3D_M_vSubVector(&stDiffVector, _p_stVector1, _p_stVector2);
    xDist = MTH3D_M_xSqrVector(&stDiffVector);

    if (MTH_M_bGreater(xDist, MTH_M_xSqr(_xEpsilon)))
        return 0;
    return 1;
}

void CAM_fn_vCheckValidityOfComputedAngles(struct MTH3D_tdstVector_* _p_stUnusedVector, MTH_tdxReal* _p_xHorizontalAngle, MTH_tdxReal* _p_xVerticalAngle)
{
    MTH_tdxReal xAbsHorizontalAngle, xAbsVerticalAngle;

    xAbsHorizontalAngle = MTH_M_xAbs(*_p_xHorizontalAngle);

    xAbsVerticalAngle = MTH_M_xAbs(*_p_xVerticalAngle);

    if (MTH_M_bGreater(xAbsVerticalAngle, MTH_C_PiBy2))
    {
        if (MTH_M_bGreater(*_p_xVerticalAngle, MTH_C_ZERO))
            *_p_xVerticalAngle = MTH_M_xSub(MTH_C_Pi, *_p_xVerticalAngle);
        else
            *_p_xVerticalAngle = MTH_M_xSub(MTH_M_xNeg(MTH_C_Pi), *_p_xVerticalAngle);
    }

    *_p_xHorizontalAngle = CAM_fn_xSetAngleInInterval02Pi(*_p_xHorizontalAngle);
    *_p_xVerticalAngle = CAM_fn_xSetAngleInInterval02Pi(*_p_xVerticalAngle);
}

void CAM_fn_vComputeAnglesBetweenTwoVectors(struct MTH3D_tdstVector_* _p_stUnusedVector, struct MTH3D_tdstVector_* _p_stOrgVector, struct MTH3D_tdstVector_* _p_stDestVector, float* _p_xHorizontalAngle, float* _p_xVerticalAngle, struct MTH3D_tdstVector_* _p_stRefAxisZ)
{
    *_p_xHorizontalAngle = CAM_fn_xComputeHorizontalAngle(_p_stOrgVector, _p_stDestVector, _p_stRefAxisZ);
    *_p_xVerticalAngle = CAM_fn_xComputeVerticalAngle(_p_stOrgVector, _p_stDestVector, _p_stRefAxisZ);

    CAM_fn_vCheckValidityOfComputedAngles(_p_stUnusedVector, _p_xHorizontalAngle, _p_xVerticalAngle);
}

float CAM_fn_xSetAngleInIntervalPiPi(float _xAngle)
{
    if (MTH_M_bGreater(_xAngle, MTH_C_Pi))
        return (MTH_M_xSub(_xAngle, MTH_C_2Pi));
    else if (MTH_M_bLessEqual(_xAngle, MTH_M_xNeg(MTH_C_Pi)))
        return (MTH_M_xAdd(_xAngle, MTH_C_2Pi));
    else
        return (_xAngle);
}

float CAM_fn_xSetAngleInInterval02Pi(float _xAngle)
{
    if (_xAngle < 0.0f)
        return (_xAngle + 6.2831855f);
    else if (_xAngle >= 6.2831855f)
        return (_xAngle - 6.2831855f);
    else
        return (_xAngle);
}

void CAM_fn_vGetPersoSightAxis(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_ *_p_stAxis,  struct MTH3D_tdstVector_ *_p_stAxisZ)
{
	struct MTH3D_tdstVector_			stFirstComplementaryAxis;
	struct MTH3D_tdstVector_			stSecondComplementaryAxis;
	struct MAT_tdstTransformation_	*p_stPersoGlobalMatrix;
	struct MTH3D_tdstVector_			stTmpVector1, stTmpVector2;
	unsigned char						ucChannel;
	struct HIE_tdstSuperObject_			*hPerso;
	struct tdst3dData_*		h3dData;
	struct tdstAChannel_*	hChannelList;

	hPerso = _p_stStruct->hCineinfoWork->hSuperObjectTargeted;

	fn_vGetPersoSightAxisSystem
	(
		_p_stStruct->hCineinfo,
		_p_stAxis,
		&stFirstComplementaryAxis,
		&stSecondComplementaryAxis
	);

	if ((ucChannel = _p_stStruct->hCineinfoWork->cChannel) != C_ucUnknownChannel)
	{
		h3dData = M_GetMSHandle(hPerso, 3dData);
		hChannelList = h3dData->hArrayOfChannels;
		hPerso = hChannelList ? hChannelList[(unsigned int)(short)ucChannel].hSupObject : NULL;
	}
	p_stPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hPerso);

	POS_fn_vGetRotationMatrix(p_stPersoGlobalMatrix, &stTmpVector1, _p_stAxis, &stTmpVector2);
	if (_p_stAxisZ)
		MTH3D_M_vCopyVector(_p_stAxisZ, &stTmpVector2);
	MTH3D_M_vNegVector(_p_stAxis, _p_stAxis);
}

MTH_tdxReal	Cam_fn_xComputeProjectionRail
(
	struct MTH3D_tdstVector_	*_p_stTargetedPersoPos,
	struct MTH3D_tdstVector_	*_p_stWpPosition,
	struct MTH3D_tdstVector_	*_p_stDestWpPosition
)
{

	struct MTH3D_tdstVector_			stAxe;
	struct MTH3D_tdstVector_			stTargetWp;
	struct MTH3D_tdstVector_			stProjectedVector;
	struct MTH3D_tdstVector_			stProjectedPoint;
	MTH_tdxReal					xFactor;
	MTH_tdxReal					xDotProduct;
	MTH_tdxReal					xSqrNorm;
	MTH_tdxReal					xDist1, xDist2;

	MTH3D_M_vSubVector(&stTargetWp, _p_stTargetedPersoPos, _p_stWpPosition);
	MTH3D_M_vSubVector(&stAxe, _p_stDestWpPosition, _p_stWpPosition);

	xSqrNorm = MTH3D_M_xSqrVector(&stAxe);
	if (MTH_M_bIsNull(xSqrNorm))
	{
		return (MTH_C_InfinitPlus);
	}
	xDotProduct = MTH3D_M_xDotProductVector(&stAxe,  &stTargetWp);
	xFactor = MTH_M_xDiv(xDotProduct, xSqrNorm);

	if(MTH_M_bLessZero(xFactor))
	{
		xDist1 = MTH3D_M_xVectorGap(_p_stWpPosition, _p_stTargetedPersoPos);
		xDist2 = MTH3D_M_xVectorGap(_p_stDestWpPosition, _p_stTargetedPersoPos);

		if (MTH_M_bGreater(xDist1,xDist2))
			return (xDist2);
		else
			return (xDist1);
	}

	MTH3D_M_vMulScalarVector(&stProjectedVector, xFactor, &stAxe);

	MTH3D_M_vAddVector(&stProjectedPoint, &stProjectedVector, _p_stWpPosition);

	return (MTH3D_M_xVectorGap(&stProjectedPoint, _p_stTargetedPersoPos));
}

void Cam_fn_vComputeMovingOnRail
(
	struct CAM_tdstUpdateCamera_    *_p_stStruct,
	struct MTH3D_tdstVector_		*_p_stWantedPosition,
	struct MTH3D_tdstVector_		*_p_stWpPosition,
	struct MTH3D_tdstVector_		*_p_stPreviousWpPosition,
	MTH_tdxReal				_xDistWanted
)
{

	struct MTH3D_tdstVector_			stRailAxis;
	struct MTH3D_tdstVector_			stTargetCamera;
	struct MTH3D_tdstVector_			stVector;
	struct MTH3D_tdstVector_			stVector1;
	struct MTH3D_tdstVector_			stProjectedVector;
	struct MTH3D_tdstVector_			stCameraNextWp;
	struct MTH3D_tdstVector_			stProjectedPoint;
	struct MTH3D_tdstVector_			stWpDestination;
	MTH_tdxReal					xFactor;
	MTH_tdxReal					xDotProduct;
	MTH_tdxReal					xNorm;
	MTH_tdxReal					xActualNorm;
	MTH_tdxReal					xSqrNorm;
	MTH_tdxReal					xDistWanted;
	char						cCameraIsOnWp = 0;

	CAM_fn_vComputeReferencePoint(_p_stStruct);
	MTH3D_M_vSubVector(&stCameraNextWp, _p_stWpPosition, &_p_stStruct->stCurrentCameraPos);
	MTH3D_M_vCopyVector(&stWpDestination, _p_stWpPosition);
	MTH3D_M_vSubVector(&stTargetCamera, &_p_stStruct->stTargetedPersoPos, &_p_stStruct->stCurrentCameraPos);

	xSqrNorm = MTH3D_M_xSqrVector(&stCameraNextWp);
	if (MTH_M_bIsNull(xSqrNorm))
	{
		MTH3D_M_vSubVector(&stCameraNextWp, &_p_stStruct->stCurrentCameraPos, _p_stPreviousWpPosition);
		MTH3D_M_vCopyVector(&stWpDestination, _p_stPreviousWpPosition);
		xSqrNorm = MTH3D_M_xSqrVector(&stCameraNextWp);
		if (MTH_M_bIsNull(xSqrNorm))
		{
			MTH3D_M_vCopyVector(_p_stWantedPosition, &_p_stStruct->stCurrentCameraPos);
			return;
		}
		cCameraIsOnWp = 1;
	}
	xDotProduct = MTH3D_M_xDotProductVector(&stCameraNextWp,  &stTargetCamera);
	xFactor = MTH_M_xDiv(xDotProduct, xSqrNorm);

	if (!MTH_M_bIsNullWithEpsilon(xFactor, MTH_C_EpsilonPlus))
	{

		if (cCameraIsOnWp)
			{MTH3D_M_vSubVector(&stCameraNextWp, &_p_stStruct->stCurrentCameraPos, &stWpDestination);}
		else
			{MTH3D_M_vSubVector(&stCameraNextWp, &stWpDestination, &_p_stStruct->stCurrentCameraPos);}

		MTH3D_M_vMulScalarVector(&stProjectedVector, xFactor, &stCameraNextWp);
		MTH3D_M_vSubVector(&stVector1, &stTargetCamera, &stProjectedVector);
		MTH3D_M_vAddVector(&stProjectedPoint, &_p_stStruct->stCurrentCameraPos, &stProjectedVector);
		xNorm = MTH3D_M_xSqrVector(&stVector1);
		xDistWanted = MTH_M_xSqr(_xDistWanted);
		xActualNorm = MTH3D_M_xVectorGap(&stProjectedPoint, &_p_stStruct->stCurrentCameraPos);

		if (!MTH_M_bGreater(xNorm, xDistWanted))
		{
			xNorm = MTH_M_xSqrt(MTH_M_xSub(xDistWanted, xNorm));
			if (MTH_M_bGreater(xNorm, xActualNorm))
			{
				xNorm = MTH_M_xSub(xNorm, xActualNorm);
				if (MTH_M_bGreaterZero(xFactor))
					{MTH3D_M_vCopyVector(&stWpDestination, _p_stPreviousWpPosition);}
				else
				{if (cCameraIsOnWp) {return;}}
			}
			else
			{
				xNorm = MTH_M_xSub(xActualNorm, xNorm);
				if (MTH_M_bLessZero(xFactor))
					{MTH3D_M_vCopyVector(&stWpDestination, _p_stPreviousWpPosition);}
				else
				{if (cCameraIsOnWp) {return;}}
			}
		}
		else
		{

			if (MTH_M_bLessZero(xFactor))
			{MTH3D_M_vCopyVector(&stWpDestination, _p_stPreviousWpPosition);}
			else
			{if (cCameraIsOnWp) return;}
			xNorm = xActualNorm;
		}

		MTH3D_M_vSubVector(&stRailAxis, &stWpDestination, &_p_stStruct->stCurrentCameraPos);
		if (MTH_M_bGreater(xNorm,MTH3D_M_xNormVector(&stRailAxis)))
		{
			MTH3D_M_vCopyVector(_p_stWantedPosition, &stWpDestination);
		}
		else
		{
			MTH3D_M_vNormalizeVector(&stRailAxis,&stRailAxis);
			MTH3D_M_vMulScalarVector(&stVector, xNorm, &stRailAxis);
			MTH3D_M_vAddVector(_p_stWantedPosition, &_p_stStruct->stCurrentCameraPos, &stVector);
		}
	}
}

void CAM_fn_vInitCameraStructure(struct HIE_tdstSuperObject_* _hSuperObjPerso, struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct tdstDynam_*			hDynam;
	struct MTH3D_tdstVector_			stTempVector;
	struct DNM_stDynamics			*p_stDynamics;

	memset(_p_stStruct, 0, sizeof(struct CAM_tdstUpdateCamera_));

	hDynam = M_GetMSHandle(_hSuperObjPerso, Dynam);

	_p_stStruct->p_stDynamics = fn_p_stDynamGetDynamics(hDynam);
	_p_stStruct->p_stReport = DNM_M_p_stDynamicsGetReport(_p_stStruct->p_stDynamics);

	_p_stStruct->hCineinfo = M_GetMSHandle(_hSuperObjPerso, Cineinfo);
    _p_stStruct->hCineinfoWork = M_GetCineinfo(_hSuperObjPerso, Work);
    _p_stStruct->hCineinfoCurrent = M_GetCineinfo(_hSuperObjPerso, Current);
    _p_stStruct->hCineinfoInit = M_GetCineinfo(_hSuperObjPerso, Init);
    _p_stStruct->hCineinfoVisibility = M_GetCineinfo(_hSuperObjPerso, Visibility);

	_p_stStruct->hSuperObjCamera = _hSuperObjPerso;

	POS_fn_vGetTranslationVector
	(
		HIE_fn_hGetSuperObjectGlobalMatrix(_hSuperObjPerso),
		&_p_stStruct->stCurrentCameraPos
	);

	if(_p_stStruct->hCineinfoWork->hSuperObjectTargeted != NULL)
	{

		_p_stStruct->cTgtPersoIsMovingAbsolute = CAM_fn_bPersoIsMoving
			(
				_p_stStruct,
				&_p_stStruct->stTgtPersoMoveAbsolute
			);

		if(CAM_fn_hGetFather(_p_stStruct->hCineinfoWork->hSuperObjectTargeted) == NULL)
		{
			_p_stStruct->cTgtPersoIsMovingRelative = _p_stStruct->cTgtPersoIsMovingAbsolute;
			MTH3D_M_vCopyVector(&_p_stStruct->stTgtPersoMoveRelative, &_p_stStruct->stTgtPersoMoveAbsolute);
		}
		else
		{
			hDynam = M_GetMSHandle(_p_stStruct->hCineinfoWork->hSuperObjectTargeted, Dynam);
			p_stDynamics = fn_p_stDynamGetDynamics(hDynam);
			POS_fn_vGetTranslationVector(DNM_M_p_stDynamicsGetPrevPreviousMatrix(p_stDynamics), &stTempVector);
			POS_fn_vGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamics), &_p_stStruct->stTgtPersoMoveRelative);
			MTH3D_M_vSubVector(&_p_stStruct->stTgtPersoMoveRelative, &stTempVector, &_p_stStruct->stTgtPersoMoveRelative);
			if(MTH_M_bGreater(MTH3D_M_xNormVector(&_p_stStruct->stTgtPersoMoveRelative), CAM_C_xMinLinearSpeedTgtPerso))
				_p_stStruct->cTgtPersoIsMovingRelative = 1;
			else
				_p_stStruct->cTgtPersoIsMovingRelative = 0;
		}
	}
}

void CAM_fn_vSendParametersToParsing(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct stMACDPID				*p_stMACDPID;
	struct DNM_stDynamics		*p_stDynamics;
	struct tdstDynam_*		h_Dynam;

	if((h_Dynam = M_GetMSHandle(_p_stStruct->hSuperObjCamera, Dynam)) == NULL )
	  return;
	if((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
	  return;
	p_stMACDPID = DNM_M_p_stDynamicsGetExternalDatas(p_stDynamics);

	M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = CAM_C_xCutAngleFactorPos;
	M_xMACDPIDGetCutAngleFactorTgt(p_stMACDPID) = CAM_C_xCutAngleFactorTgt;

	M_xMACDPIDSetTheta(p_stMACDPID, _p_stStruct->hCineinfoWork->xAngleTheta);

	MTH3D_M_vCopyVector(M_p_stMACDPIDGetTarget(p_stMACDPID), &_p_stStruct->stCptPos.stTarget);
	MTH3D_M_vCopyVector(M_p_stMACDPIDGetMovePos(p_stMACDPID), &_p_stStruct->stCptPos.stMovePos);

	M_xMACDPIDGetLinearSpeed(p_stMACDPID) = _p_stStruct->stCptPos.xLinearSpeed;
	if(MTH_M_bEqual(_p_stStruct->hCineinfoWork->xLinearIncreaseSpeed, MTH_C_ZERO))
		_p_stStruct->hCineinfoWork->xLinearIncreaseSpeed = MTH_M_xConstFloatToReal(0.001f);
	M_xMACDPIDGetLinearIncreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xLinearIncreaseSpeed;
	M_xMACDPIDGetLinearDecreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xLinearDecreaseSpeed;

	M_xMACDPIDGetAngularSpeed(p_stMACDPID) = _p_stStruct->stCptPos.xAngularSpeed;
	if(MTH_M_bEqual(_p_stStruct->hCineinfoWork->xAngularIncreaseSpeed, MTH_C_ZERO))

		_p_stStruct->hCineinfoWork->xLinearIncreaseSpeed = MTH_M_xConstFloatToReal(0.001f);
	M_xMACDPIDGetAngularIncreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xAngularIncreaseSpeed;
	M_xMACDPIDGetAngularDecreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xAngularDecreaseSpeed;

	M_xMACDPIDGetTargetSpeed(p_stMACDPID) = _p_stStruct->stCptPos.xTargetSpeed;

	if(MTH_M_bEqual(_p_stStruct->hCineinfoWork->xAngularIncreaseSpeed, MTH_C_ZERO))
		_p_stStruct->hCineinfoWork->xTargetIncreaseSpeed = MTH_M_xConstFloatToReal(0.001f);
	M_xMACDPIDGetTargetIncreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xTargetIncreaseSpeed;
	M_xMACDPIDGetTargetDecreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xTargetDecreaseSpeed;

	MTH3D_M_vCopyVector(M_p_stMACDPIDGetPosReferencePoint(p_stMACDPID), &_p_stStruct->stTargetedPersoPos);

	MTH3D_M_vCopyVector(M_p_stMACDPIDGetRefAxisZ(p_stMACDPID), &_p_stStruct->stCptPos.stRefAxisZ);

	if(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoLinearParsing;
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoAngularParsing;
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoTargetParsing;
	}

	if(_p_stStruct->hCineinfoWork->hSuperObjectTargeted == NULL)
	{
		MTH3D_M_vNullVector(M_p_stMACDPIDGetPosReferencePoint(p_stMACDPID));
	}

	if(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoAngularParsing;
		MTH3D_M_vNullVector(M_p_stMACDPIDGetPosReferencePoint(p_stMACDPID));
	}

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_FixedOrientation)
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoTargetParsing;

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoLinearParsing)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoLinearInertia;
		M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = MTH_C_ONE;
	}

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoAngularParsing)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoAngularInertia;
		M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = MTH_C_ONE;
	}

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoTargetParsing)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoTargetInertia;
		M_xMACDPIDGetCutAngleFactorTgt(p_stMACDPID) = MTH_C_ONE;
	}

	M_uwMACDPIDGetFlags(p_stMACDPID) = _p_stStruct->hCineinfoWork->uwDNMFlags;

	if((_p_stStruct->hCineinfoWork->hSuperObjectTargeted) && (_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoObstacle))
	{

		fn_vSectInfoSetCurrentSector(M_GetMSHandle(_p_stStruct->hSuperObjCamera,SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_p_stStruct->hCineinfoWork->hSuperObjectTargeted,SectInfo)));

	}

	if(!(_p_stStruct->cTgtPersoIsMovingAbsolute))
	{
		M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = M_xMACDPIDGetCutAngleFactorTgt(p_stMACDPID) = MTH_C_ONE;
	}
}

void CAM_fn_vForceBestPosition(struct HIE_tdstSuperObject_* _hCamera)
{
    struct CAM_tdstUpdateCamera_ stStruct;

    CAM_fn_vSetCineinfoWorkFromCurrent(_hCamera->hLinkedObject.p_stCharacter->h_Cineinfo);
    CAM_fn_vInitCameraStructure(_hCamera, &stStruct);
    cRefAxisIsAlreadyComputed = (stStruct.hCineinfoWork->uwIAFlags & 0x4000) ? 1 : 0;
    cNoDynChangeTheta = (stStruct.hCineinfoWork->uwIAFlags & 0x20) ? 1 : 0;
    cCanTestStatic = 1;
    CAM_fn_vComputeReferencePoint(&stStruct);
    CAM_fn_vComputeTarget(&stStruct);
    CAM_fn_vComputeRealWantedPos(&stStruct);
    CAM_fn_vComputeMovePosWithDynTheta(&stStruct);
    if (stStruct.hCineinfoCurrent->hSuperObjectTargeted != NULL)
    {
        CAM_fn_vForceFailureVisibility(&stStruct);
        CAM_fn_vComputeFailureVisibility(&stStruct);
    }
}

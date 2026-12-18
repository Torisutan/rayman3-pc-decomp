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

__inline float MTH3D_M_xSqrVector(struct MTH3D_tdstVector_* _p_stV)
{
    float xResult;
    float xZ, xY, xX;
    xZ = _p_stV->xZ; xY = _p_stV->xY; xX = _p_stV->xX;
    MTH_SQR3_TO(xResult, xX, xY, xZ);
    return xResult;
}

#define MTH3D_M_bIsNullVector(_p) ((_p)->xX == 0.0f && (_p)->xY == 0.0f && (_p)->xZ == 0.0f)

__inline void MTH3D_M_vCrossProductVectorWithoutBuffer(struct MTH3D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    _p_stDest->xX = MTH_xMulSubMul(_p_stA->xY, _p_stB->xZ, _p_stA->xZ, _p_stB->xY);
    _p_stDest->xY = MTH_xMulSubMul(_p_stA->xZ, _p_stB->xX, _p_stA->xX, _p_stB->xZ);
    _p_stDest->xZ = MTH_xMulSubMul(_p_stA->xX, _p_stB->xY, _p_stA->xY, _p_stB->xX);
}

__inline void CAM_fn_vCheckValidityOfComputedAngles(struct MTH3D_tdstVector_* _p_stUnusedVector, float* _p_xHorizontalAngle, float* _p_xVerticalAngle)
{
    float xAbsHorizontalAngle, xAbsVerticalAngle;
    float xPi = 3.1415927f;

    xAbsHorizontalAngle = MTH_xAbs(*_p_xHorizontalAngle);

    xAbsVerticalAngle = MTH_xAbs(*_p_xVerticalAngle);
    if (xAbsVerticalAngle > 3.1415927f / 2.0f)
    {
        if (*_p_xVerticalAngle > 0.0f)
            *_p_xVerticalAngle = xPi - *_p_xVerticalAngle;
        else
            *_p_xVerticalAngle = -xPi - *_p_xVerticalAngle;
    }

    *_p_xHorizontalAngle = CAM_fn_xSetAngleInInterval02Pi(*_p_xHorizontalAngle);
    *_p_xVerticalAngle = CAM_fn_xSetAngleInInterval02Pi(*_p_xVerticalAngle);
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
    ((int*)_p_stDest)[0] = ((int*)_p_stSrc)[0]; ((int*)_p_stDest)[1] = ((int*)_p_stSrc)[1]; ((int*)_p_stDest)[2] = ((int*)_p_stSrc)[2];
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
        *(int*)&_p_stMove->xX = 0; *(int*)&_p_stMove->xY = 0; *(int*)&_p_stMove->xZ = 0;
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

unsigned char CAM_fn_bPersoIsTurning(struct HIE_tdstSuperObject_* _h_SuperObjPerso, float* _p_xAngularSpeed)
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

unsigned char CAM_fn_bPersoOnFace(struct HIE_tdstSuperObject_* _h_SuperObjPerso, struct MTH3D_tdstVector_* _p_stNormal)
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

    *(int*)&_p_stNormal->xX = *(int*)&param0->m_stGround.m_stNorm.xX; *(int*)&_p_stNormal->xY = *(int*)&param0->m_stGround.m_stNorm.xY; *(int*)&_p_stNormal->xZ = *(int*)&param0->m_stGround.m_stNorm.xZ;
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

float CAM_fn_xSetAngleInInterval02Pi(float _xAngle)
{
    if (_xAngle < 0.0f)
        return (_xAngle + 6.2831855f);
    else if (_xAngle >= 6.2831855f)
        return (_xAngle - 6.2831855f);
    else
        return (_xAngle);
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

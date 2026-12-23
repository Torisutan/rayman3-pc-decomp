#ifndef __MEC_DNMMTH_H__
#define __MEC_DNMMTH_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"
#include "MEC/DNMCame.h"

struct DNM_stDynamics;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct MTH_stRotation;

struct DNM_stDynamicsComplexBlock {
    float m_xTiltIntensity;
    float m_xTiltInertia;
    float m_xTiltOrigin;
    float m_xTiltAngle;
    float m_xHangingLimit;
    struct MTH3D_tdstVector_ m_stContact;
    struct MTH3D_tdstVector_ m_stFallTranslation;
    struct stMACDPID m_stExternalDatas;
    struct HIE_tdstSuperObject_* m_hPlatform;
    struct MAT_tdstTransformation_ m_stAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_ m_stPrevPreviousMatrix;
};

void DNM_fn_vDynamicsInitDefault(struct DNM_stDynamics* p_stDynamic);
struct MTH_stRotation* MTH_p_stRotationComputeRotationWith2Vectors(struct MTH_stRotation* _p_stResult, struct MTH3D_tdstVector_* _p_stSrcUnitVector, struct MTH3D_tdstVector_* _p_stImaUnitVector);
struct MTH3D_tdstVector_* MTH_p_stRotationMulVector(struct MTH_stRotation* _p_stRotation, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stResult);

#define MTH_M_p_stRotationGetAxis(_p_stRotation) (&(_p_stRotation)->m_stAxis)
#define MTH_M_xRotationGetAngle(_p_stRotation) ((_p_stRotation)->m_xAngle)

__inline float MTH3D_xDotProductVector(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float xResult, xBZ, xAZ, xBY, xAY, xBX, xAX;
    xBX = _p_stB->xX; xAX = _p_stA->xX; xBY = _p_stB->xY; xAY = _p_stA->xY; xBZ = _p_stB->xZ; xAZ = _p_stA->xZ;
    xResult = xAX * xBX + xAY * xBY + xAZ * xBZ;
    return xResult;
}

#endif

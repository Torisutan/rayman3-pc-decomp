#ifndef __MEC_DNMMTH_H__
#define __MEC_DNMMTH_H__

#include "MTH/MTH3d.h"

struct MTH3D_tdstVector_;

struct MTH_stRotation {
    float m_xAngle;
    struct MTH3D_tdstVector_ m_stAxis;
};

struct MTH_stMove {
    struct MTH3D_tdstVector_ m_stLinear;
    struct MTH_stRotation m_stAngular;
};

struct MTH_stRotation* MTH_p_stRotationComputeRotationWith2Vectors(struct MTH_stRotation* _p_stResult, struct MTH3D_tdstVector_* _p_stSrcUnitVector, struct MTH3D_tdstVector_* _p_stImaUnitVector);
struct MTH3D_tdstVector_* MTH_p_stRotationMulVector(struct MTH_stRotation* _p_stRotation, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stResult);
void MTH_fn_vVectorPlaneProjection(struct MTH3D_tdstVector_* _p_stResult, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stPlaneNorm, struct MTH3D_tdstVector_* _p_stProjDirection);

#define MTH_M_MoveCopyClone(_p_stDst,_p_stSrc) {\
    MTH3D_M_vCopyVector(&(_p_stDst)->m_stLinear,&(_p_stSrc)->m_stLinear);\
    MTH_M_RotationCopyClone(&(_p_stDst)->m_stAngular,&(_p_stSrc)->m_stAngular);\
}
#define MTH_M_MoveSetAngularPosition(_p_stMove,_xAngle,_p_stAxis) {\
	MTH_M_xRotationSetAngle(&(_p_stMove)->m_stAngular,_xAngle);\
	MTH_M_RotationSetAxis(&(_p_stMove)->m_stAngular,_p_stAxis);\
}
#define MTH_M_MoveSetAngularToNull(_p_stMove) MTH_M_RotationSetNull(&(_p_stMove)->m_stAngular)
#define MTH_M_MoveSetLinear(_p_stMove,_p_stVector) MTH3D_M_vCopyVector(&(_p_stMove)->m_stLinear,_p_stVector)
#define MTH_M_MoveSetNull(_p_stMove) {\
    MTH3D_M_vNullVector(&(_p_stMove)->m_stLinear);\
    MTH_M_RotationSetNull(&(_p_stMove)->m_stAngular);\
}
#define MTH_M_RotationCopyClone(_p_stDst,_p_stSrc) {\
    (_p_stDst)->m_xAngle = (_p_stSrc)->m_xAngle;\
    MTH3D_M_vCopyVector(&(_p_stDst)->m_stAxis,&(_p_stSrc)->m_stAxis);\
}
#define MTH_M_RotationSetAxis(_p_stRotation,_p_stVector) MTH3D_M_vCopyVector(&(_p_stRotation)->m_stAxis,_p_stVector)
#define MTH_M_RotationSetNull(_p_stRotation) {\
    (_p_stRotation)->m_xAngle = MTH_C_ZERO;\
    MTH3D_M_vNullVector(&(_p_stRotation)->m_stAxis);\
}
#define MTH_M_p_stMoveGetAngular(_p_stMove) (&(_p_stMove)->m_stAngular)
#define MTH_M_p_stMoveGetLinear(_p_stMove) (&(_p_stMove)->m_stLinear)
#define MTH_M_p_stRotationGetAxis(_p_stRotation) (&(_p_stRotation)->m_stAxis)
#define MTH_M_xRotationGetAngle(_p_stRotation) ((_p_stRotation)->m_xAngle)
#define MTH_M_xRotationSetAngle(_p_stRotation,_xValue) ((_p_stRotation)->m_xAngle = _xValue)

__inline float MTH3D_xDotProductVector(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float xResult, xBZ, xAZ, xBY, xAY, xBX, xAX;
    xBX = _p_stB->xX; xAX = _p_stA->xX; xBY = _p_stB->xY; xAY = _p_stA->xY; xBZ = _p_stB->xZ; xAZ = _p_stA->xZ;
    xResult = xAX * xBX + xAY * xBY + xAZ * xBZ;
    return xResult;
}

#endif

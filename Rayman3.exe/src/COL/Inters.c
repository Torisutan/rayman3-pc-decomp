#include <stddef.h>
#include <math.h>
#include "MTH.h"
#include "AI.h"
#include "MAT.h"
#include "acp_base.h"
#include "COL.h"
#include "IPT.h"
#include "MEC.h"

__inline float MTH_xSqrtNoHazard(float _x)
{
    return (float)sqrt((double)(_x));
}

__inline float MTH_xDot3R(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2)
{
    float _r;
    _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2;
    return _r;
}

__inline float MTH_xDot3MinusMul(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2, float _a, float _b)
{
    float _r;
    _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2 - _a * _b;
    return _r;
}

__inline unsigned char INT_fn_bInYZRange(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (p_stPoint->xY < p_stMinPoint->xY)
        return 0;
    if (p_stPoint->xY > p_stMaxPoint->xY)
        return 0;
    if (p_stPoint->xZ < p_stMinPoint->xZ)
        return 0;
    if (p_stPoint->xZ > p_stMaxPoint->xZ)
        return 0;
    return 1;
}

__inline unsigned char INT_fn_bInXZRange(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (p_stPoint->xX < p_stMinPoint->xX)
        return 0;
    if (p_stPoint->xX > p_stMaxPoint->xX)
        return 0;
    if (p_stPoint->xZ < p_stMinPoint->xZ)
        return 0;
    if (p_stPoint->xZ > p_stMaxPoint->xZ)
        return 0;
    return 1;
}

__inline unsigned char INT_fn_bInXYRange(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (p_stPoint->xX < p_stMinPoint->xX)
        return 0;
    if (p_stPoint->xX > p_stMaxPoint->xX)
        return 0;
    if (p_stPoint->xY < p_stMinPoint->xY)
        return 0;
    if (p_stPoint->xY > p_stMaxPoint->xY)
        return 0;
    return 1;
}

ACP_tdxBool INT_fn_bIntersectSphereWithSphere(struct MTH3D_tdstVector_* p_stCenter1, float xRadius1, struct MTH3D_tdstVector_* p_stCenter2, float xRadius2)
{
    float xDX; float xDY; float xDZ; float xDist;
    xDX = p_stCenter1->xX - p_stCenter2->xX; xDY = p_stCenter1->xY - p_stCenter2->xY; xDZ = p_stCenter1->xZ - p_stCenter2->xZ; MTH_SQR3_TO(xDist, xDX, xDY, xDZ); return xDist <= (xRadius1 + xRadius2) * (xRadius1 + xRadius2);
}

unsigned int INT_fn_ulGetPositionPointWithBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    unsigned int ulOutCode;

    ulOutCode = 0;
    if (MTH3D_M_xGetXofVector(p_stPoint) < MTH3D_M_xGetXofVector(p_stMinPoint))
        ulOutCode |= 1;
    else if (MTH3D_M_xGetXofVector(p_stPoint) > MTH3D_M_xGetXofVector(p_stMaxPoint))
        ulOutCode |= 2;
    if (MTH3D_M_xGetYofVector(p_stPoint) < MTH3D_M_xGetYofVector(p_stMinPoint))
        ulOutCode |= 4;
    else if (MTH3D_M_xGetYofVector(p_stPoint) > MTH3D_M_xGetYofVector(p_stMaxPoint))
        ulOutCode |= 8;
    if (MTH3D_M_xGetZofVector(p_stPoint) < MTH3D_M_xGetZofVector(p_stMinPoint))
        ulOutCode |= 16;
    else if (MTH3D_M_xGetZofVector(p_stPoint) > MTH3D_M_xGetZofVector(p_stMaxPoint))
        ulOutCode |= 32;
    return ulOutCode;
}

ACP_tdxBool INT_fn_bGetInclusionPointInBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (MTH3D_M_xGetXofVector(p_stPoint) < MTH3D_M_xGetXofVector(p_stMinPoint))
        return 0;
    if (MTH3D_M_xGetXofVector(p_stPoint) > MTH3D_M_xGetXofVector(p_stMaxPoint))
        return 0;
    if (MTH3D_M_xGetYofVector(p_stPoint) < MTH3D_M_xGetYofVector(p_stMinPoint))
        return 0;
    if (MTH3D_M_xGetYofVector(p_stPoint) > MTH3D_M_xGetYofVector(p_stMaxPoint))
        return 0;
    if (MTH3D_M_xGetZofVector(p_stPoint) < MTH3D_M_xGetZofVector(p_stMinPoint))
        return 0;
    if (MTH3D_M_xGetZofVector(p_stPoint) > MTH3D_M_xGetZofVector(p_stMaxPoint))
        return 0;
    return 1;
}

ACP_tdxBool INT_fn_bGetInclusionPointInSphere(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius)
{
    float xDx, xDy, xDz, xSqrNorm;
    xDx = p_stPoint->xX - p_stSphereCenter->xX; xDy = p_stPoint->xY - p_stSphereCenter->xY; xDz = p_stPoint->xZ - p_stSphereCenter->xZ; MTH_SQR3_TO(xSqrNorm, xDx, xDy, xDz); return (xSqrNorm <= xSphereRadius * xSphereRadius);
}

#include <stddef.h>
#include <string.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "PLD.h"

#define CAM_MTH_SQR3_TO(_result, _x, _y, _z) \
    _result = _x * _x + _y * _y + _z * _z;

#define CAM_MTH_SQRT_TO(_result, _value) \
    _result = (float)sqrt((double)(_value));

#define CAM_MTH_NORM3_TO(_result, _vector) \
    do { \
        float _mthX = (_vector)->xX; \
        float _mthY = (_vector)->xY; \
        float _mthZ = (_vector)->xZ; \
        float _mthSqr; \
        CAM_MTH_SQR3_TO(_mthSqr, _mthX, _mthY, _mthZ); \
        CAM_MTH_SQRT_TO(_result, _mthSqr); \
    } while (0)

#define CAM_MTH_COPY3_TO(_destination, _source) \
    do { \
        struct MTH3D_tdstVector_* _mthSource = (_source); \
        *(_destination) = *_mthSource; \
    } while (0)

#define CAM_MTH_NORM3X_TO(_result, _x, _y, _z) \
    do { \
        float _mthX = (_x); \
        float _mthY = (_y); \
        float _mthZ = (_z); \
        float _mthSqr; \
        CAM_MTH_SQR3_TO(_mthSqr, _mthX, _mthY, _mthZ); \
        CAM_MTH_SQRT_TO(_result, _mthSqr); \
    } while (0)

#define CAM_MTH_DOT3_TO(_result, _a, _b) \
    do { \
        float _mthAX, _mthBX, _mthAY, _mthBY, _mthAZ, _mthBZ; \
        _mthBX = (_b)->xX; _mthAX = (_a)->xX; \
        _mthBY = (_b)->xY; _mthAY = (_a)->xY; \
        _mthBZ = (_b)->xZ; _mthAZ = (_a)->xZ; \
        _mthAX = _mthAX * _mthBX + _mthAY * _mthBY + _mthAZ * _mthBZ; \
        (_result) = _mthAX; \
    } while (0)

#define CAM_MTH_WORDCOPY3(_d, _s) \
    ((int*)(_d))[0] = ((int*)(_s))[0]; \
    ((int*)(_d))[1] = ((int*)(_s))[1]; \
    ((int*)(_d))[2] = ((int*)(_s))[2]

__inline void CAM_vWordCopy3(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _s)
{
    ((int*)_d)[0] = ((int*)_s)[0];
    ((int*)_d)[1] = ((int*)_s)[1];
    ((int*)_d)[2] = ((int*)_s)[2];
}

__inline float CAM_xSqr3(float _x, float _y, float _z)
{
    float _s;
    CAM_MTH_SQR3_TO(_s, _x, _y, _z);
    return _s;
}

__inline float CAM_xDot3(float _xAX, float _xBX, float _xAY, float _xBY, float _xAZ, float _xBZ)
{
    float _xResult;
    _xResult = _xAX * _xBX + _xAY * _xBY + _xAZ * _xBZ;
    return _xResult;
}

#define CAM_M_vOppositeCutAngle(_xAngle, _p_stStruct) \
    do { \
        _xAngle = 2.0f * CAM_g_stCameraConstants.xBaseCutAngle; \
        if ((_p_stStruct)->xAngleDeltaAlphaCut > 0.0f) \
            _xAngle = -_xAngle; \
        _xAngle = CAM_fn_xSetAngleInInterval02Pi((_p_stStruct)->xAngleAlphaCut + _xAngle); \
    } while (0)

__inline void CAM_vSubVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, struct MTH3D_tdstVector_* _b)
{
    _d->xX = _a->xX - _b->xX;
    _d->xY = _a->xY - _b->xY;
    _d->xZ = _a->xZ - _b->xZ;
}

void CAM_fn_vComputeMovePosWithDynTheta(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    CAM_fn_vComputeMovePos(_p_stStruct);
    if (((_p_stStruct->hCineinfo->ucVolIAFlags & 2) == 0) &&
        (_p_stStruct->hCineinfoWork->hSuperObjectTargeted != NULL) &&
        (cNoDynChangeTheta == 0) &&
        CAM_fn_cDynChangeTheta(_p_stStruct, &_p_stStruct->stWantedCameraPos)) {
        CAM_fn_vComputeMovePos(_p_stStruct);
    }
}

void CAM_fn_vConstraintMove(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    if ((_p_stStruct->hCineinfo->ucVolIAFlags & 2) || (_p_stStruct->hCineinfoWork->uwIAFlags & 0x2000) || _p_stStruct->hCineinfoWork->hSuperObjectTargeted == NULL)
        return;

    if (CAM_fn_cCanResetConstraintMoveVisFailure(_p_stStruct, &_p_stStruct->stWantedCameraPos))
        _p_stStruct->hCineinfo->ucPerIAFlags &= ~8;

    if (_p_stStruct->hCineinfo->ucPerIAFlags & 8)
        CAM_fn_vConstraintMoveAfterVisFailure(_p_stStruct);
    else if (_p_stStruct->cHasCutAlpha && !(_p_stStruct->hCineinfoWork->uwIAFlags & 4))
        CAM_fn_vConstraintMoveCutAngles(_p_stStruct);
    else
        _p_stStruct->hCineinfo->cLastCutAngleSens = 0;
}

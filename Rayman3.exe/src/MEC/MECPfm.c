#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "SCT.h"
#include "SPO.h"

#define MEC_M_vPfmCopyCol3ToVector(_d, _s) { *(int*)&(_d)->xX = *(int*)&(_s)->xX; *(int*)&(_d)->xY = *(int*)&(_s)->xY; *(int*)&(_d)->xZ = *(int*)&(_s)->xZ; }

__inline void MEC_vPfmSubVector(struct MTH3D_tdstVector_* _p_stDst, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    _p_stDst->xX = _p_stA->xX - _p_stB->xX;
    _p_stDst->xY = _p_stA->xY - _p_stB->xY;
    _p_stDst->xZ = _p_stA->xZ - _p_stB->xZ;
}

#define MEC_M_vPfmSubVector(_d, _a, _b) { (_d)->xX = (_a)->xX - (_b)->xX; (_d)->xY = (_a)->xY - (_b)->xY; (_d)->xZ = (_a)->xZ - (_b)->xZ; }

__inline float MEC_M_xPfmCrossComponent(float _xA, float _xB, float _xC, float _xD)
{
    float _xResult;
    _xResult = _xA * _xB - _xC * _xD;
    return _xResult;
}

#define MEC_M_vPfmCross(_d, _a, _b)                                             \
    {                                                                          \
        (_d)->xX = MEC_M_xPfmCrossComponent((_a)->xY, (_b)->xZ, (_a)->xZ, (_b)->xY); \
        (_d)->xY = MEC_M_xPfmCrossComponent((_a)->xZ, (_b)->xX, (_a)->xX, (_b)->xZ); \
        (_d)->xZ = MEC_M_xPfmCrossComponent((_a)->xX, (_b)->xY, (_a)->xY, (_b)->xX); \
    }

__inline float MEC_xPfmSqrt(float _x) { float _r; _r = (float)sqrt((double)(_x)); return _r; }

__inline float MEC_xPfmSqr3(float _x, float _y, float _z) { float _r; _r = _x * _x + _y * _y + _z * _z; return _r; }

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

void MEC_fn_vSetPlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct HIE_tdstSuperObject_* hFatherSupObj)
{
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x40000000) ? 1 : 0))
    {
        p_stDynamic->m_tdstDynamicsComplexBlock.m_hPlatform = hFatherSupObj;
        if (hSupObj->hNextBrotherDyn) hSupObj->hNextBrotherDyn->hPrevBrotherDyn = hSupObj->hPrevBrotherDyn; if (hSupObj->hPrevBrotherDyn) hSupObj->hPrevBrotherDyn->hNextBrotherDyn = hSupObj->hNextBrotherDyn; if (hSupObj->hFatherDyn) { hSupObj->hFatherDyn->lNumberOfElementsDyn--; if (hSupObj->hFatherDyn->hFirstElementDyn == hSupObj) hSupObj->hFatherDyn->hFirstElementDyn = hSupObj->hNextBrotherDyn; if (hSupObj->hFatherDyn->hLastElementDyn == hSupObj) hSupObj->hFatherDyn->hLastElementDyn = hSupObj->hPrevBrotherDyn; } hSupObj->hNextBrotherDyn = NULL; hSupObj->hPrevBrotherDyn = NULL; hSupObj->hFatherDyn = NULL;
        if (hSupObj->hNextBrotherDyn) hSupObj->hNextBrotherDyn->hPrevBrotherDyn = hSupObj->hPrevBrotherDyn; if (hSupObj->hPrevBrotherDyn) hSupObj->hPrevBrotherDyn->hNextBrotherDyn = hSupObj->hNextBrotherDyn; if (hSupObj->hFatherDyn) { hSupObj->hFatherDyn->lNumberOfElementsDyn--; if (hSupObj->hFatherDyn->hFirstElementDyn == hSupObj) hSupObj->hFatherDyn->hFirstElementDyn = hSupObj->hNextBrotherDyn; if (hSupObj->hFatherDyn->hLastElementDyn == hSupObj) hSupObj->hFatherDyn->hLastElementDyn = hSupObj->hPrevBrotherDyn; } hSupObj->hNextBrotherDyn = NULL; hSupObj->hPrevBrotherDyn = NULL; hSupObj->hFatherDyn = NULL; hSupObj->hNextBrotherDyn = NULL; hSupObj->hPrevBrotherDyn = hFatherSupObj->hLastElementDyn; hSupObj->hFatherDyn = hFatherSupObj; if (hFatherSupObj->hFirstElementDyn == NULL) hFatherSupObj->hFirstElementDyn = hSupObj; else hFatherSupObj->hLastElementDyn->hNextBrotherDyn = hSupObj; hFatherSupObj->hLastElementDyn = hSupObj; hFatherSupObj->lNumberOfElementsDyn++;
    }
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

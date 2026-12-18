#include <stddef.h>
#include <string.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "acp_base.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "MMG.h"

__inline unsigned char MEC_fn_bIsEdgeEntity(short xEntity)
{
    return xEntity == 7 || xEntity == 8;
}

__inline float MEC_xColDot3(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2) { float _r; _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2; return _r; }

__inline float MEC_xColSqr3(float _x, float _y, float _z) { float _r; _r = _x * _x + _y * _y + _z * _z; return _r; }

__inline float MEC_xColSqrt(float _x) { float _r; _r = (float)sqrt((double)(_x)); return _r; }

__inline float MEC_xColAbs(float _x) { float _r; _r = (float)fabs((double)(_x)); return _r; }

__inline unsigned char MEC_fn_bColIsNullVectorWithEps(struct MTH3D_tdstVector_* p_stVector, float xEps)
{
    return (MEC_xColAbs(p_stVector->xX) < xEps) && (MEC_xColAbs(p_stVector->xY) < xEps) && (MEC_xColAbs(p_stVector->xZ) < xEps);
}

__inline unsigned char MEC_fn_bColIsNegative(float xValue)
{
    return xValue < 0.0f;
}

__inline void MEC_vColNormalizeVector(struct MTH3D_tdstVector_* _p_stDst, struct MTH3D_tdstVector_* _p_stSrc)
{
    float _xN = MEC_xColSqrt(MEC_xColSqr3(_p_stSrc->xX, _p_stSrc->xY, _p_stSrc->xZ));
    if (_xN != 0.0f)
    {
        _xN = 1.0f / _xN;
        _p_stDst->xX = _xN * _p_stSrc->xX;
        _p_stDst->xY = _xN * _p_stSrc->xY;
        _p_stDst->xZ = _xN * _p_stSrc->xZ;
    }
    else
    {
        *_p_stDst = *_p_stSrc;
    }
}

#define MEC_M_vColNormalizeVector(_d, _s) MEC_vColNormalizeVector(_d, _s);

void MEC_fn_vFillCollisionReport(struct DNM_stDynamics* p_stDynamic)
{
    struct DNM_stReport* p_stReport;

    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4000) ? 1 : 0)
    if (g_stReport.m_ulCurrSurfaceState)
    {
        p_stReport = p_stDynamic->m_tdstDynamicsBaseBlock.m_pstReport;

        memcpy(&p_stReport->m_stObstacle, &g_stReport.m_stObstacle, sizeof(struct DNM_stObstacle));

        if (g_stReport.m_ulCurrSurfaceState & 0x10000)
        {
            p_stReport->m_ulCurrSurfaceState |= 0x10000;
            memcpy(&p_stReport->m_stCharacter, &g_stReport.m_stCharacter, sizeof(struct DNM_stObstacle));
        }

        if (g_stReport.m_ulCurrSurfaceState & 0x40)
        {
            p_stReport->m_ulCurrSurfaceState |= 0x40;
            memcpy(&p_stReport->m_stWater, &g_stReport.m_stWater, sizeof(struct DNM_stObstacle));
        }

        if (g_stReport.m_ulCurrSurfaceState & 0x1)
        {
            p_stReport->m_ulCurrSurfaceState |= 0x1;
            memcpy(&p_stReport->m_stGround, &g_stReport.m_stGround, sizeof(struct DNM_stObstacle));
        }

        if (g_stReport.m_ulCurrSurfaceState & 0x4)
        {
            p_stReport->m_ulCurrSurfaceState |= 0x4;
            memcpy(&p_stReport->m_stWall, &g_stReport.m_stWall, sizeof(struct DNM_stObstacle));
        }

        if (g_stReport.m_ulCurrSurfaceState & 0x10)
        {
            p_stReport->m_ulCurrSurfaceState |= 0x10;
            memcpy(&p_stReport->m_stCeil, &g_stReport.m_stCeil, sizeof(struct DNM_stObstacle));
        }
    }
}

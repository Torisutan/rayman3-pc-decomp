#include <stddef.h>
#include <string.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "MMG.h"
#include "SPO.h"

static __inline ACP_tdxBool MEC_fn_bGroundObstacle (struct DNM_stDynamics *p_stDynamic, struct DNM_stMecObstacle *o)
{ return MEC_fn_bGroundNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)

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

void __cdecl MEC_fn_vReportCollideActor (struct HIE_tdstSuperObject_ *hCollideSupObj, struct DNM_stMecObstacle *p_stCollideObstacle)
{
	struct DNM_stDynamics* p_stDynamic;
	struct DNM_stObstacle* p_stObstacle;
	struct MTH3D_tdstVector_ stVector;
	struct HIE_tdstSuperObject_ *hSupObj;

	hSupObj = (struct HIE_tdstSuperObject_ *)DNM_M_p_stObstacleGetObject (p_stCollideObstacle);

	if (hSupObj == NULL) return;
	hSupObj = MEC_fn_hGetFatherActor (hSupObj);

	p_stDynamic= fn_p_stDynamGetDynamicsSO (hSupObj);
	if (!p_stDynamic) return;

	if (!DNM_M_bDynamicsIsCollisionReport(p_stDynamic)) return;

	DNM_M_ulReportAddSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic),C_WOT_ulForceMobile);

	p_stObstacle = DNM_M_p_stReportGetCharacter ( DNM_M_p_stDynamicsGetReport(p_stDynamic) );
	DNM_M_xObstacleSetRate (p_stObstacle,0);
	MTH3D_M_vNegVector (&stVector,DNM_M_p_stObstacleGetNorm(p_stCollideObstacle));
	DNM_M_ObstacleSetNorm (p_stObstacle,&stVector);
	DNM_M_ObstacleSetContact (p_stObstacle,DNM_M_p_stObstacleGetContact(p_stCollideObstacle));
	DNM_M_p_stObstacleSetObject (p_stObstacle,hCollideSupObj);
	DNM_M_vObstacleSetCollidedMaterial (p_stObstacle,DNM_M_hObstacleGetMyMaterial(p_stCollideObstacle));
	DNM_M_vObstacleSetMyMaterial (p_stObstacle,DNM_M_hObstacleGetCollidedMaterial(p_stCollideObstacle));
}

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

void __cdecl MEC_fn_vCrashAnalysis (struct DNM_stDynamics *p_stDynamic, long lObstacle, struct DNM_stMecObstacle *p_stObstacle)
{
	long lCounter;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct DNM_stMecObstacle *p_stGroundObstacle, *p_stCeilObstacle;

	p_stGroundObstacle = NULL;
	p_stCeilObstacle = NULL;
	DNM_M_vDynamicsSetCrash(p_stDynamic, FALSE);

	p_stTmpObstacle = p_stObstacle;
	for (lCounter= 0 ; lCounter < lObstacle ; lCounter++)
	{
		if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) )
		{
			if (!p_stGroundObstacle && MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
				p_stGroundObstacle = p_stTmpObstacle;

			if (!p_stCeilObstacle && MEC_fn_bCeilObstacle(p_stDynamic,p_stTmpObstacle))
				p_stCeilObstacle = p_stTmpObstacle;
		}
		p_stTmpObstacle++;
	}

	if ((p_stCeilObstacle == NULL) || (p_stGroundObstacle == NULL))
		return;

	if (((DNM_M_eObstacleGetType(p_stGroundObstacle) & DNM_ObsType_Mobile) && MEC_fn_bCanCrashActor(p_stGroundObstacle))
		||
		((DNM_M_eObstacleGetType(p_stCeilObstacle) & DNM_ObsType_Mobile) && MEC_fn_bCanCrashActor(p_stCeilObstacle)))
			DNM_M_vDynamicsSetCrash(p_stDynamic,TRUE);
}

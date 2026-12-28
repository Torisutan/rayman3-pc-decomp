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

unsigned char MEC_bSoftActorCollision = TRUE;
int g_NbTrameSinceLastCanFall = 0;

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)

#define MEC_M_vColNormalizeVector(_d, _s) MEC_vColNormalizeVector(_d, _s);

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

void __cdecl MEC_fn_vReportCollision (struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_ *hSupObj,
                                      long lNbObstacle, struct DNM_stMecObstacle *a_stObstacle, long lObstacle)
{
	MTH_tdxReal xDotProduct;
	MTH_tdxReal xPreviousRate, xCurrentRate;
	struct MTH3D_tdstVector_ stVerticalVector;
	struct MTH3D_tdstVector_* p_stNormalVector;
	struct DNM_stMecObstacle* p_stTmpObstacle = NULL;
	long lCounter;
	ACP_tdxBool bStop = FALSE;
	ACP_tdxBool bObstacle = FALSE;
	ACP_tdxBool bCeil = FALSE;
	ACP_tdxBool bWall = FALSE;
	ACP_tdxBool bGround = FALSE;
	ACP_tdxBool bActor = FALSE;
	ACP_tdxBool bWater = FALSE;
	ACP_tdxBool bObstacleEdge = FALSE;
	ACP_tdxBool bCeilEdge = FALSE;
	ACP_tdxBool bWallEdge = FALSE;
	ACP_tdxBool bGroundEdge = FALSE;
	ACP_tdxBool bActorEdge = FALSE;
	ACP_tdxBool bWaterEdge = FALSE;
	ACP_tdxBool bEdge;

	MTH3D_M_vSetVectorElements (&stVerticalVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	xPreviousRate = MTH_C_2;

	for (lCounter = 0 ; lCounter < lNbObstacle && !bStop; lCounter++)
	{
		p_stTmpObstacle = a_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			xCurrentRate = DNM_M_xObstacleGetRate (p_stTmpObstacle);

			if ( lCounter <= lObstacle || MTH_M_bEqual(xPreviousRate,xCurrentRate) )
			{
				p_stNormalVector = DNM_M_p_stObstacleGetNorm (p_stTmpObstacle);
				bEdge = MEC_fn_bIsEdge (p_stTmpObstacle);
				xPreviousRate = xCurrentRate;

				if (!bObstacle)
				{
					DNM_M_MecReportSetObstacle (&g_stReport, p_stTmpObstacle);
					bObstacleEdge = bEdge;
					bObstacle = TRUE;
				}
				else if (bObstacleEdge && !bEdge)
				{
					DNM_M_MecReportSetObstacle (&g_stReport, p_stTmpObstacle);
					bObstacleEdge = FALSE;
				}

				if (
					((DNM_M_eObstacleGetType(p_stTmpObstacle) & DNM_ObsType_Mobile) == DNM_ObsType_Mobile )
				||	((DNM_M_eObstacleGetType(p_stTmpObstacle) & DNM_ObsType_MobileWall) == DNM_ObsType_MobileWall ))
				{
					if (!bActor)
					{
						DNM_M_MecReportSetCharacter (&g_stReport, p_stTmpObstacle);
						bActorEdge = bEdge;
						bActor = TRUE;
					}
					else if (bActorEdge && !bEdge)
					{
						DNM_M_MecReportSetCharacter (&g_stReport, p_stTmpObstacle);
						bActorEdge = FALSE;
					}
				}

				if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_WATER_TYPE_GAME_MATERIAL)
					&& MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetMyMaterial(p_stTmpObstacle),C_xDNM_WATER_TYPE_GAME_MATERIAL))
				{
					if (!bWater)
					{
						DNM_M_MecReportSetWater (&g_stReport, p_stTmpObstacle);
						bWaterEdge = bEdge;
						bWater = TRUE;
					}
					else if (bWaterEdge && !bEdge)
					{
						DNM_M_MecReportSetWater (&g_stReport, p_stTmpObstacle);
						bWaterEdge = FALSE;
					}
				}
				else
				{

					xDotProduct = MTH3D_M_xDotProductVector ( p_stNormalVector, &stVerticalVector );

					if (xDotProduct > MEC_fn_xGroundLimit(p_stDynamic) )
					{

						if (MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_SLIDE_TYPE_GAME_MATERIAL))
							DNM_M_pstGetBaseBlock(p_stDynamic)->ulEndFlags |= DNM_C_OnSlideGround;

						if (!bGround)
						{
							DNM_M_MecReportSetGround (&g_stReport, p_stTmpObstacle);
							bGroundEdge = bEdge;
							bGround = TRUE;
						}
						else if (bGroundEdge && !bEdge)
						{
							DNM_M_MecReportSetGround (&g_stReport, p_stTmpObstacle);
							bGroundEdge = FALSE;
						}
					}
					else if (xDotProduct>MEC_fn_xWallLimit(p_stDynamic))
					{

						if (!bWall)
						{
							DNM_M_MecReportSetWall (&g_stReport, p_stTmpObstacle);
							bWallEdge = bEdge;
							bWall = TRUE;
						}
						else if (bWallEdge && !bEdge)
						{
							DNM_M_MecReportSetWall (&g_stReport, p_stTmpObstacle);
							bWallEdge = FALSE;
						}
					}
					else
					{

						if (!bCeil)
						{
							DNM_M_MecReportSetCeil (&g_stReport, p_stTmpObstacle);
							bCeilEdge = bEdge;
							bCeil = TRUE;
						}
						else if (bCeilEdge && !bEdge)
						{
							DNM_M_MecReportSetCeil (&g_stReport, p_stTmpObstacle);
							bCeilEdge = FALSE;
						}
					}
				}
			}

			else bStop=TRUE;
		}
	}

	if (bActor)
	{
		DNM_M_ulReportAddSurfaceState (&g_stReport,C_WOT_ulMobile);
		MEC_fn_vReportCollideActor (hSupObj,DNM_M_p_stReportGetCharacter(&g_stReport));
	}

	if (bWater)
		DNM_M_ulReportAddSurfaceState (&g_stReport,C_WOT_ulWater);

	if (bGround)
	{
		DNM_M_ulReportAddSurfaceState (&g_stReport,C_WOT_ulGround);
		if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic)) DNM_M_vDynamicsSetGroundNormal (p_stDynamic,DNM_M_p_stObstacleGetNorm(DNM_M_p_stReportGetGround(&g_stReport)));
	}

	if (bWall)
	{
		DNM_M_ulReportAddSurfaceState (&g_stReport,C_WOT_ulWall);
		if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic)) DNM_M_vDynamicsSetWallNormal (p_stDynamic,DNM_M_p_stObstacleGetNorm(DNM_M_p_stReportGetWall(&g_stReport)));
	}

	if (bCeil)
		DNM_M_ulReportAddSurfaceState (&g_stReport,C_WOT_ulCeiling);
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

ACP_tdxBool MEC_fn_vComputeAdjustVector (struct MTH3D_tdstVector_ *p_stAdjustVector, struct DNM_stDynamics *p_stDynamic,
                                                 long lObstacle, struct DNM_stMecObstacle *p_stObstacle, long lObstacleMin)
{
	long lCounter;
	long xObstacleType;
	ACP_tdxBool bAdjustVector = (ACP_tdxBool)0;
	ACP_tdxBool bContinue;
	ACP_tdxBool bConflict = (ACP_tdxBool)0;

	struct DNM_stMecObstacle *p_stTmpObstacle, *p_stWaterObstacle;
	MTH_tdxReal xDotProd;
	struct MTH3D_tdstVector_ stNormalAdjustVector, stTangentAdjustVector, stVector;
	struct MTH3D_tdstVector_ stAdjustAxis;
	struct HIE_tdstSuperObject_ *hTmp;

	p_stWaterObstacle = NULL;
	MTH3D_M_vNullVector (p_stAdjustVector);

	for (lCounter=0; lCounter<lObstacle && !p_stWaterObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle) && MEC_fn_bIsWater(p_stTmpObstacle))
			p_stWaterObstacle = p_stTmpObstacle;
	}

	for (xObstacleType=DNM_ObsType_Scenery; xObstacleType<=DNM_ObsType_Mobile; xObstacleType++)
	{
		bContinue = (ACP_tdxBool)1;

		for (lCounter=0; lCounter<lObstacle && bContinue; lCounter++)
		{
			p_stTmpObstacle = p_stObstacle+lCounter;

			if ( (DNM_M_eObstacleGetType(p_stTmpObstacle) & xObstacleType) == xObstacleType )
			{
				hTmp = DNM_M_p_stObstacleGetObject(p_stTmpObstacle);
				while ( hTmp && HIE_fn_ulGetSuperObjectType(hTmp) != HIE_C_ulActor )
					hTmp = HIE_fn_hGetSuperObjectFather(hTmp);

				if ( xObstacleType==DNM_ObsType_Mobile && MEC_bSoftActorCollision && (!hTmp || MEC_fn_bMainActor(hTmp)) )
					bContinue = (ACP_tdxBool)0;
				else if ( lCounter<=lObstacleMin || MEC_fn_bIsCollide(p_stTmpObstacle) )
				{
					if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) && !MEC_fn_bIsWater(p_stTmpObstacle) )
					{
						if (bAdjustVector)
						{
							MTH3D_M_vCopyVector (&stVector,DNM_M_xObstacleGetTranslation(p_stTmpObstacle));
							MTH3D_M_vMulScalarVector (&stVector,MTH_M_xConstFloatToReal(0.99f),&stVector);
							if (!MEC_fn_bIsNullVector(p_stAdjustVector)) { MTH3D_M_vNormalizeVector (&stAdjustAxis,p_stAdjustVector); }
							else MTH3D_M_vCopyVector (&stAdjustAxis,p_stAdjustVector);

							xDotProd = MTH3D_M_xDotProductVector (&stAdjustAxis,&stVector);

							if (MTH_M_bGreater(xDotProd,MTH_C_ZERO))
							{
								if (MTH_M_bLess(xDotProd,MTH3D_M_xNormVector(p_stAdjustVector)))
								{
									MTH3D_M_vMulScalarVector (&stNormalAdjustVector,xDotProd,&stAdjustAxis);
									MTH3D_M_vSubVector (&stTangentAdjustVector,&stVector,&stNormalAdjustVector);
									MTH3D_M_vAddVector (p_stAdjustVector, p_stAdjustVector, &stTangentAdjustVector );
								}
								else
								{
									MTH3D_M_vCopyVector (p_stAdjustVector,&stVector);
								}
							}
							else
							{
								bConflict = (ACP_tdxBool)1;
								if (xObstacleType==DNM_ObsType_Scenery)
								{
									MTH3D_M_vMulScalarVector (&stNormalAdjustVector,xDotProd,&stAdjustAxis);
									MTH3D_M_vSubVector (&stTangentAdjustVector,&stVector,&stNormalAdjustVector);
									MTH3D_M_vAddVector (p_stAdjustVector, p_stAdjustVector, &stTangentAdjustVector );
								}
							}
						}
						else
						{
							MTH3D_M_vCopyVector (p_stAdjustVector,DNM_M_xObstacleGetTranslation(p_stTmpObstacle));
							MTH3D_M_vMulScalarVector (p_stAdjustVector,MTH_M_xConstFloatToReal(0.99f),p_stAdjustVector);
							bAdjustVector = (ACP_tdxBool)1;
						}
					}
				}
			}
		}
	}

	if (p_stWaterObstacle)
	{
		MTH3D_M_vNormalizeVector (&stAdjustAxis,DNM_M_p_stObstacleGetNorm(p_stWaterObstacle));
		xDotProd = MTH3D_M_xDotProductVector ( &stAdjustAxis, p_stAdjustVector );
		MTH3D_M_vMulScalarVector (&stNormalAdjustVector,MTH_M_xSub(xDotProd,MTH_M_xConstFloatToReal(0.01f)),&stAdjustAxis);
		MTH3D_M_vSubVector (p_stAdjustVector,p_stAdjustVector,&stNormalAdjustVector);
		MTH3D_M_vAddVector (p_stAdjustVector,p_stAdjustVector,DNM_M_xObstacleGetTranslation(p_stWaterObstacle));
	}

	return !bConflict;
}

void __cdecl MEC_fn_vEdgeAnalysis ( struct DNM_stDynamics *p_stDynamic, long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stMecObstacle *p_stGround )
{
	long lCounter;
	struct MTH3D_tdstVector_ stContact, stVector, stEdgeVector, stVector1;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct DNM_stMecObstacle *p_stNotGround = NULL;
	ACP_tdxBool bNotGround = FALSE;

	long lGround = 0;

	MTH_tdxReal xDotProd;

	MTH3D_M_vNullVector (&stEdgeVector);
	DNM_M_bDynamicsSetCanFall (p_stDynamic,FALSE);

	if ( !p_stGround )
	{
		for
		(
			lCounter = 0, p_stTmpObstacle = p_stObstacle;
			lCounter < lObstacle && !p_stGround;
			lCounter ++, p_stTmpObstacle ++
		)
		{
			if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) && MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle) )
			{
				if ( MEC_fn_bIsEdge(p_stTmpObstacle) )
				{
					p_stGround = p_stTmpObstacle;
				}
				else return;
			}
		}

		if (!p_stGround)
			return;
	}
	else
	{
		if ( !MEC_fn_bIsEdge(p_stGround) )
			return;
	}

	if (MEC_fn_bIsDoubleEdge(p_stGround)) return;

	MTH3D_M_vCopyVector (&stContact,DNM_M_p_stObstacleGetContact(p_stGround));

	MTH3D_M_vAddVector (&stVector1, DNM_M_pObstacleGetZonePosition(p_stGround), DNM_M_xObstacleGetTranslation(p_stGround));
	MTH3D_M_vSubVector (&stVector1, &stVector1, &stContact);
	MTH3D_M_vNormalizeVector (&stVector1,&stVector1);

	for
	(
		lCounter = 0, p_stTmpObstacle = p_stObstacle;
		lCounter < lObstacle;
		lCounter ++, p_stTmpObstacle ++
	)
	{
		if ( (p_stTmpObstacle != p_stGround) && MEC_fn_bIsObstacleValid(p_stTmpObstacle) )
		{
			if ( MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle) )
			{
				if ( MEC_fn_bIsEdge(p_stTmpObstacle) )
				{
					MTH3D_M_vSubVector (&stVector,&stContact,DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
					if ( MEC_fn_bIsNullVector(&stVector) ) lGround++;
				}
				else return;
			}
			else
			{
				if (MEC_fn_bIsLowEdge(p_stTmpObstacle))
				{
					MTH3D_M_vSubVector (&stVector,&stContact,DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
					if ( MEC_fn_bIsNullVector(&stVector) )
					{
						if ( MTH_M_bGreater(DNM_M_xDynamicsGetPreviousSlide (p_stDynamic),MTH_M_xConstFloatToReal(0.5f)) )
						{
							xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stGround), DNM_M_p_stObstacleGetNorm(p_stTmpObstacle) );
							if (MTH_M_bGreater(xDotProd,MTH_M_xConstFloatToReal(0.707f)))
								return;
						}

						xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stTmpObstacle), &stVector1 );

						if ( !p_stNotGround && MTH_M_bGreaterZero(xDotProd) )
						{
							bNotGround = TRUE;
							p_stNotGround = p_stTmpObstacle;
						}
					}
				}
				else if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle) && !MEC_fn_bIsHighEdge(p_stTmpObstacle))
				{
					MTH3D_M_vSubVector (&stVector,&stContact,DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stGround), &stVector );
					if (MTH_M_bLessZero(xDotProd))
					{
						xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stTmpObstacle), &stVector );
						if (MTH_M_bLess(xDotProd, MTH_M_xConstFloatToReal(-0.001f)))
							return;
					}
				}
			}
		}
	}

	if (lGround >= 2)
		return;

	if ( bNotGround )
	{
		MTH3D_M_vAddVector (&stEdgeVector,DNM_M_p_stObstacleGetNorm(p_stGround),DNM_M_p_stObstacleGetNorm(p_stNotGround));
		if ( !MEC_fn_bIsNullVector(&stEdgeVector) )
		{
			MTH3D_M_vNormalizeVector (&stEdgeVector,&stEdgeVector);
			xDotProd = MTH3D_M_xDotProductVector (&stVector1,&stEdgeVector);

			if ( MTH_M_bLessZero(xDotProd) )
				return;
		}
	}

	if ( MTH_M_bLess(MTH3D_M_xGetZofVector(&stVector1), MTH_M_xConstFloatToReal(0.9848f)) && !DNM_M_bDynamicsIsSpider(p_stDynamic) && (bNotGround || g_NbTrameSinceLastCanFall < 10) )
	{
		DNM_M_bDynamicsSetCanFall(p_stDynamic,TRUE);
		g_NbTrameSinceLastCanFall = 0;

		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) )
		{
			MTH_tdxReal xRadius = DNM_M_xObstacleGetZoneRadius(p_stGround);

			MTH3D_M_vSetZofVector ( &stVector1, MTH_C_ZERO );
			if (!MEC_fn_bIsNullVector(&stVector1))
			{
				MTH3D_M_vNormalizeVector (&stVector1,&stVector1);
				MTH3D_M_vMulScalarVector (&stVector1, xRadius, &stVector1);
			}
			else
				MTH3D_M_vNullVector (&stVector1);
			DNM_M_vDynamicsSetFallTranslation (p_stDynamic,&stVector1);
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

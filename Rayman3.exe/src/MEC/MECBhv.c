#include <stddef.h>
#include <math.h>
#include "MTH.h"
#include "AI.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "SCT.h"
#include "POS.h"

static __inline void POS_fn_vUnknownCopyTranslation(struct MAT_tdstTransformation_* _hDst, struct MAT_tdstTransformation_* _hSrc);

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)

static __inline ACP_tdxBool MEC_fn_bIsEdge (struct DNM_stMecObstacle *o);

#undef MTH_DOT3_TO
#define MTH_DOT3_TO(_result, _x1, _x2, _y1, _y2, _z1, _z2) \
    _result = _x1 * _x2 + _y1 * _y2 + _z1 * _z2;

int (*MEC_fn_iComp2ObstForCorners)(void*, void*);

#undef MTH3D_M_bIsNullVectorWithEps
#define MTH3D_M_bIsNullVectorWithEps(_p, _eps) ((MTH_xAbs((_p)->xX) < (_eps)) && (MTH_xAbs((_p)->xY) < (_eps)) && (MTH_xAbs((_p)->xZ) < (_eps)))

#undef DNM_M_vSetEndFlags
#define DNM_M_vSetEndFlags(_p, _ulValue) { unsigned int _ulFlags = (_ulValue); (_p)->m_tdstDynamicsBaseBlock.ulEndFlags = _ulFlags; (_p)->m_tdstDynamicsBaseBlock.ulEndFlags = _ulFlags; }

union MEC_tduFloatBits
{
    float f;
    unsigned int u;
};

#define MEC_M_vNormalizeVector(_d, _s) { float _xN = MTH_xSqrt(MTH_xSqr3((_s)->xX, (_s)->xY, (_s)->xZ)); if (_xN != 0.0f) { _xN = 1.0f / _xN; (_d)->xX = _xN * (_s)->xX; (_d)->xY = _xN * (_s)->xY; (_d)->xZ = _xN * (_s)->xZ; } else { *(_d) = *(_s); } }

void MEC_fn_vBaseObstacleManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, float xDT);
void MEC_fn_vGroundObstacleManagement ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT );

int NoTest = 1;
struct DNM_stMecObstacle* g_a_stObstacle = (struct DNM_stMecObstacle*) COL_g_stCollisionCase;
float g_xZWater = MTH_C_ZERO;
int lZWaterValidity = 0;
struct MTH3D_tdstVector_ g_stFirstMove;

__inline unsigned char MEC_fn_bIsNullVectorWithEps(struct MTH3D_tdstVector_* p_stVector, float xEps)
{
    return (MTH_xAbs(p_stVector->xX) < xEps) && (MTH_xAbs(p_stVector->xY) < xEps) && (MTH_xAbs(p_stVector->xZ) < xEps);
}

__inline void MEC_fn_vCrossProductVector(struct MTH3D_tdstVector_* p_stDest, struct MTH3D_tdstVector_* p_stA, struct MTH3D_tdstVector_* p_stB)
{
    MTH3D_M_vCrossProductVectorWithoutBuffer(p_stDest, p_stA, p_stB);
}

__inline float MEC_M_xSign(float _xValue)
{
    union MEC_tduFloatBits uValue;
    union MEC_tduFloatBits uSign;

    uValue.f = _xValue;
    if ((uValue.u & 0x7FFFFFFF) == 0)
        return 0.0f;
    uSign.u = uValue.u;
    uSign.u &= 0x80000000;
    uSign.u |= 0x3F800000;
    return uSign.f;
}

static __inline void POS_fn_vUnknownCopyTranslation(struct MAT_tdstTransformation_* _hDst, struct MAT_tdstTransformation_* _hSrc)
{
	struct MTH4D_tdstVector_ *p_stDstColumn = (struct MTH4D_tdstVector_ *)POS_fn_p_stGetTranslationVector(_hDst);
	struct MTH4D_tdstVector_ *p_stSrcColumn = (struct MTH4D_tdstVector_ *)POS_fn_p_stGetTranslationVector(_hSrc);
	*p_stDstColumn = *p_stSrcColumn;
}

void MEC_fn_vCollideBaseMechanic ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, long lObstacle, struct DNM_stMecObstacle *a_stObstacle, MTH_tdxReal xDT )
{
	struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix, *hAbsolutePreviousMatrix = NULL;
	struct MTH3D_tdstVector_ stIncidentVector, stResultantVector;
	struct MTH3D_tdstVector_ stNormalizeIncidentVector;
	struct MTH3D_tdstVector_ stPosition;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stBaseRebound, stBaseSlide;
	struct MTH3D_tdstVector_ stVector;
	struct MTH3D_tdstVector_ stExtremPosition;
	struct MTH3D_tdstVector_ stMoveVector;
	struct MTH3D_tdstVector_ stAdjustVector;
	struct MTH3D_tdstVector_ stNormalVector;
	struct MTH3D_tdstVector_ stMove;
	struct MTH3D_tdstVector_* p_stNormal;
	MTH_tdxReal xDotProd;
	MTH_tdxReal xNorm;
	MTH_tdxReal xRate;
	MTH_tdxReal xOneMinusRate;
	ACP_tdxBool bWallObstacle, bGroundObstacle;
	ACP_tdxBool bOnlyEdge;
	MTH_tdxReal xSlide, xRebound;
	MTH_tdxReal xDotProdMax = MTH_C_MinusONE;
	ACP_tdxBool bWaterBlock = FALSE;
	struct MTH3D_tdstVector_ stVerticalVector;
	struct DNM_stMecObstacle *p_stObstacle, *p_stTmpObstacle, *p_stGroundObstacle, *p_stMobileObstacle;
	struct HIE_tdstSuperObject_ *hSupObjCol;
	long lCounter;
	long lObstacleCounter = 0;
	long lGroundObstacle = 0;
	long lWaterObstacle;
	MTH3D_M_vNullVector (&stNormalizeIncidentVector);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix (p_stDynamic);
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stObstacle = NULL;
	p_stGroundObstacle = NULL;
	p_stMobileObstacle = NULL;
	MTH3D_M_vNullVector (&stNormalVector);
	lWaterObstacle = 0;
	g_lCallCounter++;
	if (g_lCallCounter==1)
	{
		for (lCounter=0; lCounter<lObstacle && !p_stMobileObstacle; lCounter++)
		{
			p_stTmpObstacle = a_stObstacle+lCounter;
			if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) && ((DNM_M_eObstacleGetType(p_stTmpObstacle)&DNM_ObsType_Mobile)==DNM_ObsType_Mobile) )
			{
				hSupObjCol = (struct HIE_tdstSuperObject_ *)DNM_M_p_stObstacleGetObject (p_stTmpObstacle);
				if (HIE_fn_bIsSuperObjectValid(hSupObjCol) && !MEC_fn_bMainActor (hSupObjCol))
				{
					hSupObjCol = MEC_fn_hGetFatherActor (hSupObjCol);
					if ((fn_ulStandardGameGetCustomBitsSO(hSupObjCol) & C_ulDNM_CAN_PUSH_RAYMAN_CUSTOM_BIT) == C_ulDNM_CAN_PUSH_RAYMAN_CUSTOM_BIT)
						p_stMobileObstacle = p_stTmpObstacle;
				}
			}
		}
		if (p_stMobileObstacle)
		{
			p_stMobileObstacle = NULL;
			if (MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hPreviousMatrix,TRUE))
			{
				MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
				MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );
				for (lCounter=0; lCounter<lObstacle && !p_stMobileObstacle; lCounter++)
				{
					p_stTmpObstacle = g_a_stObstacle+lCounter;
					if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) && ((DNM_M_eObstacleGetType(p_stTmpObstacle)&DNM_ObsType_Mobile)==DNM_ObsType_Mobile) )
						p_stMobileObstacle = p_stTmpObstacle;
				}
				if (p_stMobileObstacle)
				{
					MTH3D_M_vSubVector ( &stMove, p_stCurrentPosition, p_stPreviousPosition );
					MTH3D_M_vCopyVector ( &stVector, DNM_M_xObstacleGetTranslation(p_stMobileObstacle) );
					MTH3D_M_vAddVector ( p_stCurrentPosition, p_stPreviousPosition, &stVector );
					if (MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hCurrentMatrix,TRUE))
					{
						MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
						MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );
						MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lObstacle);
						MTH3D_M_vAddVector ( p_stPreviousPosition, p_stCurrentPosition, &stAdjustVector );
						MTH3D_M_vAddVector ( p_stCurrentPosition, p_stPreviousPosition, &stMove );
					}
					else
						MTH3D_M_vSubVector ( p_stPreviousPosition, p_stCurrentPosition, &stMove );
				}
				MEC_fn_vBaseObstacleManagement ( p_stDynamic, hSupObj, xDT );
				return;
			}
		}
	}
	if (DNM_M_bDynamicsIsCanFall(p_stDynamic))
	{
		for (lCounter=0; lCounter<lObstacle; lCounter++)
		{
			p_stTmpObstacle = a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle) )
					MEC_fn_vInvalidateObstacle (p_stTmpObstacle);
			}
		}
	}
	else
	{
		for (lCounter=0; lCounter<lObstacle && !p_stGroundObstacle; lCounter++)
		{
			p_stTmpObstacle = a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if (!MEC_fn_bIsWater(p_stTmpObstacle) && MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle) )
				{
					p_stGroundObstacle = p_stTmpObstacle;
					lGroundObstacle = lCounter;
				}
			}
		}
	}
	if (p_stGroundObstacle && DNM_M_bDynamicsIsSwim(p_stDynamic))
	{
		if ( ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulWater ) != C_WOT_ulWater )
		{
			MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
			DNM_M_ulReportSetSurfaceState (&g_stReport,DNM_M_ulReportGetSurfaceState(&g_stReport)&(~C_WOT_ulWater));
			return;
		}
	}
	bOnlyEdge = TRUE;
	for (lCounter=0; lCounter<lObstacle && !p_stObstacle; lCounter++)
	{
		p_stTmpObstacle = a_stObstacle+lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			p_stObstacle = p_stTmpObstacle;
			lObstacleCounter = lCounter;
		}
	}
	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = a_stObstacle+lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if ( MEC_fn_bIsWater(p_stTmpObstacle) && !lWaterObstacle )
				lWaterObstacle = lCounter;
			if (!MEC_fn_bIsEdge(p_stTmpObstacle))
				bOnlyEdge = FALSE;
		}
	}
	if (!p_stObstacle)
		return;
	if (p_stGroundObstacle && lGroundObstacle>lObstacleCounter)
		lObstacleCounter=lGroundObstacle;
	if (lWaterObstacle>lObstacleCounter)
		lObstacleCounter = lWaterObstacle;
	MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle,a_stObstacle,lObstacleCounter);
	if (!bOnlyEdge||DNM_M_bDynamicsIsCanFall(p_stDynamic))
		p_stNormal = DNM_M_p_stObstacleGetNorm (p_stObstacle);
	else
	{
		p_stNormal = &stNormalVector;
		for (lCounter=0; lCounter<lObstacle; lCounter++)
		{
			p_stTmpObstacle = a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
				MTH3D_M_vAddVector ( p_stNormal, p_stNormal, DNM_M_p_stObstacleGetNorm(p_stTmpObstacle) );
		}
		if (!MTH3D_M_bIsNullVector(p_stNormal))
		{	MTH3D_M_vNormalizeVector ( p_stNormal, p_stNormal );	}
		else
			p_stNormal = DNM_M_p_stObstacleGetNorm(p_stObstacle);
		if (MEC_fn_bGroundNormal(p_stDynamic,p_stNormal) && (!p_stGroundObstacle ||  (p_stGroundObstacle&&MEC_fn_bIsEdge(p_stGroundObstacle)) ) )
		{
			for (lCounter=0; lCounter<lObstacle; lCounter++)
			{
				p_stTmpObstacle = a_stObstacle+lCounter;
				if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
				{
					MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stTmpObstacle),DNM_M_pObstacleGetZonePosition(p_stTmpObstacle));
					MTH3D_M_vAddVector (&stVector, &stVector, DNM_M_pObstacleGetZoneMove(p_stTmpObstacle) );
					if (!MEC_fn_bIsNullVector(&stVector)) MTH3D_M_vNormalizeVector (&stVector,&stVector);
					xDotProd = MTH3D_M_xDotProductVector (&stVector,DNM_M_p_stObstacleGetNorm(p_stTmpObstacle));
					if (MTH_M_bGreater(xDotProd,xDotProdMax))
					{
						xDotProdMax = xDotProd;
						p_stNormal = DNM_M_p_stObstacleGetNorm(p_stTmpObstacle);
					}
				}
			}
		}
	}
	xSlide = MEC_fn_xGetSlide (p_stDynamic,p_stObstacle);
	xRebound = MEC_fn_xGetRebound (p_stDynamic,p_stObstacle);
	MTH3D_M_vNullVector (&stAdjustVector);
	MTH3D_M_vSetVectorElements (&stVerticalVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	xDotProd = MTH3D_M_xDotProductVector ( p_stNormal, &stVerticalVector );
	bWallObstacle = MTH_M_bGreaterEqual (xDotProd,MEC_fn_xWallLimit(p_stDynamic)) && MTH_M_bLessEqual (xDotProd,MEC_fn_xGroundLimit(p_stDynamic));
	bGroundObstacle = MTH_M_bGreaterEqual (xDotProd,MEC_fn_xGroundLimit(p_stDynamic));
	MTH3D_M_vSubVector ( &stIncidentVector, p_stCurrentPosition, p_stPreviousPosition );
	xNorm = MTH3D_M_xNormVector ( &stIncidentVector );
	xDotProd = MTH3D_M_xDotProductVector ( &stIncidentVector, p_stNormal );
	MTH3D_M_vMulScalarVector ( &stVector, MTH_M_xNeg(xDotProd), p_stNormal );
	MTH3D_M_vAddVector ( &stBaseSlide, &stIncidentVector, &stVector);
	MTH3D_M_vAddVector ( &stBaseRebound, &stBaseSlide, &stVector);
	MTH3D_M_vMulScalarVector ( &stResultantVector, xSlide, &stBaseSlide );
	MTH3D_M_vMulScalarVector ( &stVector, xRebound, &stBaseRebound );
	MTH3D_M_vAddVector ( &stResultantVector, &stResultantVector, &stVector );
	if (!MEC_fn_bIsNullVector(&stIncidentVector))
		MTH3D_M_vMulScalarVector(&stNormalizeIncidentVector,MTH_M_xInv(xNorm),&stIncidentVector);
	if (DNM_M_bDynamicsIsKeepWallSpeedZ(p_stDynamic) && !bGroundObstacle && bWallObstacle && !MTH_M_bEqual(MTH3D_M_xGetZofVector (&stResultantVector),MTH_C_ZERO))
	{
		MTH_tdxReal xZRate;
		if (!MTH_M_bEqual(MTH3D_M_xGetZofVector (&stResultantVector),MTH_C_ZERO))
		{
			xZRate = MTH_M_xDiv ( MTH3D_M_xGetZofVector (&stIncidentVector), MTH3D_M_xGetZofVector (&stResultantVector) );
			if (NoTest || MTH_M_bGreater(xZRate,MTH_C_MinusONE))
			{
				if ( MTH_M_bLessEqual(xZRate,MTH_C_ONE) )
				{
					MTH3D_M_vMulScalarVector ( &stResultantVector, xZRate, &stResultantVector );
				}
				else
				{
					struct MTH3D_tdstVector_ stU, stV, stN, stVector;
					MTH_tdxReal xU, xV, xN;
					MTH3D_M_vCopyVector ( &stN, p_stNormal );
					MTH3D_M_vCrossProductVector ( &stU, &stVerticalVector, &stN );
					MTH3D_M_vCrossProductVector ( &stV, &stN, &stU );
					xU = MTH3D_M_xDotProductVector ( &stResultantVector, &stU );
					xV = MTH3D_M_xDotProductVector ( &stResultantVector, &stV );
					xN = MTH3D_M_xDotProductVector ( &stResultantVector, &stN );
					xV = MTH_M_xDiv ( MTH3D_M_xGetZofVector (&stIncidentVector), MTH3D_M_xGetZofVector (&stV) );
					MTH3D_M_vMulScalarVector ( &stResultantVector, xU, &stU );
					MTH3D_M_vMulScalarVector ( &stVector, xV, &stV );
					MTH3D_M_vAddVector ( &stResultantVector, &stResultantVector, &stVector );
					MTH3D_M_vMulScalarVector ( &stVector, xN, &stN );
					MTH3D_M_vAddVector ( &stResultantVector, &stResultantVector, &stVector );
				}
			}
		}
	}
	xRate = DNM_M_xObstacleGetRate (p_stObstacle);
	MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, a_stObstacle, lObstacleCounter);
	if (DNM_M_bDynamicsIsHanging(p_stDynamic))
		MTH3D_M_vSetZofVector (&stAdjustVector,MTH_C_ZERO);
	if ( DNM_M_bDynamicsIsSwim(p_stDynamic) && MEC_fn_bIsEdge(p_stObstacle) && MEC_fn_bIsCollide(p_stObstacle)
	  && MTH_M_bLess(MTH3D_M_xDotProductVector(p_stNormal,&stNormalizeIncidentVector),MTH_M_xConstFloatToReal(-0.42f)) )
	{
		MTH3D_M_vCopyVector (&stPosition, p_stPreviousPosition);
	}
	else
	{
		MTH3D_M_vAddVector (&stPosition, p_stCurrentPosition, &stAdjustVector);
	}
	if (DNM_M_bDynamicsIsSwim(p_stDynamic))
	{
		if (MTH_M_bGreater(MTH3D_M_xGetZofVector(&stPosition),MTH_M_xSub ( g_xZWater, MTH_M_xConstFloatToReal(1.2f) )))
		{
			MTH3D_M_vSetZofVector ( &stPosition, MTH3D_M_xGetZofVector(p_stPreviousPosition) );
			bWaterBlock = TRUE;
		}
	}
	if (MTH_M_bGreaterEqual (xRate, MTH_C_ZERO))
		xOneMinusRate = MTH_M_xSub (MTH_C_ONE,xRate);
	else
			xOneMinusRate = MTH_C_ZERO;
	MTH3D_M_vMulScalarVector (&stVector, xOneMinusRate,&stResultantVector);
	if ( MTH_M_bGreater ( MTH3D_M_xNormVector(&stVector), DNM_M_xObstacleGetZoneRadius(p_stObstacle) ) )
	{
		MTH3D_M_vNormalizeVector ( &stVector, &stVector );
		MTH3D_M_vMulScalarVector ( &stVector, DNM_M_xObstacleGetZoneRadius(p_stObstacle), &stVector );
	}
	if (bWaterBlock)
	{
		xDotProd = MTH3D_M_xNormVector (&stVector);
		MTH3D_M_vSetZofVector ( &stVector, MTH_C_ZERO );
		if (!MEC_fn_bIsNullVector(&stVector))
		{
			MTH3D_M_vNormalizeVector (&stVector,&stVector);
			MTH3D_M_vMulScalarVector (&stVector,xDotProd,&stVector);
		}
	}
	MTH3D_M_vAddVector (&stExtremPosition, &stPosition, &stVector);
	MTH3D_M_vSubVector (&stMoveVector, &stExtremPosition, p_stPreviousPosition);
	xDotProd = MTH3D_M_xDotProductVector (p_stNormal,&stMoveVector);
	if ( ( ( ((MTH_M_bGreater(xDotProd,C_xDNM_MTH_EPSILON) && bGroundObstacle && MTH_M_bGreaterZero(xRebound)) || ( p_stGroundObstacle && !MEC_fn_bGroundObstacle(p_stDynamic,p_stObstacle) ) ) && !DNM_M_bDynamicsIsCanFall(p_stDynamic) ) ) )
	{
		POS_fn_vSetTranslationVector (hCurrentMatrix,&stPosition);
	}
	else
	{
		POS_fn_vSetTranslationVector (hCurrentMatrix,&stExtremPosition);
	}
	{
		struct MTH3D_tdstVector_ stResult;
		MTH3D_M_vSubVector (&stResult, p_stCurrentPosition, &stResultantVector);
		POS_fn_vSetTranslationVector (hPreviousMatrix,&stResult);
	}
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) POS_fn_vSetTranslationVector ( hAbsolutePreviousMatrix, p_stPreviousPosition );
	MEC_fn_vComputeSpeed (p_stDynamic,xDT);
}

void MEC_fn_vWallObstacleManagement
(
	struct MTH3D_tdstVector_* pstResultMove,
	struct DNM_stDynamics* p_stDynamic,
	struct MTH3D_tdstVector_* pstMove,
	struct MTH3D_tdstVector_* pstGroundNormal,
	struct MTH3D_tdstVector_* pstWallNormal,
	MTH_tdxReal xDT,
	unsigned char bAngleLimit
)
{
	struct MTH3D_tdstVector_ stDirection;
	struct MTH3D_tdstVector_ stWallNormalAdjust;
	struct MTH3D_tdstVector_ stVector;
	struct MAT_tdstTransformation_* hCurrentMatrix;
	MTH_tdxReal xDotProd1, xDotProd2, xFactor;

	if ( MEC_fn_bIsNullVector(pstMove) )
	{
		MTH3D_M_vNullVector (pstResultMove);
		return;
	}

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	MTH3D_M_vCrossProductVectorWithoutBuffer ( &stDirection, pstGroundNormal, pstWallNormal );

	if (MEC_fn_bIsNullVector(&stDirection))
	{
		MTH3D_M_vNullVector (pstResultMove);
		return;
	}

	MTH3D_M_vNormalizeVector (&stDirection,&stDirection);
	xDotProd1 = MTH3D_M_xDotProductVector (&stDirection, pstMove);

	if (bAngleLimit && (g_lCallCounter==1))
	{
		if (!MEC_fn_bIsNullVector(pstMove))
		{
			MTH3D_M_vNormalizeVector (&stVector,pstMove);
		}
		else
			MTH3D_M_vNullVector(&stVector);

		xDotProd2 = MTH_M_xNeg(MTH3D_M_xDotProductVector (&stVector,pstWallNormal));

		xFactor = MTH_M_xMul(MTH3D_M_xNormVector(pstMove),MTH_M_xSign(xDotProd1));
		if (MTH_M_bGreater(xDotProd2,C_xDNM_CLIMB_COS_ANGLE_LIMIT))
			xFactor = MTH_M_xMul ( xFactor, MTH_M_xDiv(MTH_M_xSub(MTH_C_ONE,xDotProd2),MTH_M_xSub(MTH_C_ONE,C_xDNM_CLIMB_COS_ANGLE_LIMIT)) );
	}
	else
		xFactor = xDotProd1;

	MTH3D_M_vMulScalarVector ( pstResultMove, xFactor, &stDirection);

	MTH3D_M_vMulScalarVector ( &stWallNormalAdjust, MTH_M_xMul(MTH3D_M_xNormVector(pstResultMove),MTH_M_xConstFloatToReal(0.01f)), pstWallNormal );
	MTH3D_M_vAddVector ( pstResultMove, pstResultMove, &stWallNormalAdjust );

	MAT_fn_vTranslate ( hCurrentMatrix, pstResultMove );
}

void MEC_fn_vOrient(struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_ *p_stNormal)
{
	struct MAT_tdstTransformation_ *hCurrentMatrix;
	struct MTH3D_tdstVector_ stVerticalVector;
	struct MTH3D_tdstVector_ stX, stY, stZ;
	struct MTH3D_tdstVector_ stOldZ, stVector;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
	MTH3D_M_vSetBaseKVector(&stVerticalVector);
	MAT_fn_vGetRotationVectorBaseK(hCurrentMatrix, &stZ);
	MTH3D_M_vMulScalarVector(&stOldZ, 0.7f, &stZ);
	MTH3D_M_vCopyVector(&stY, p_stNormal);
	MTH3D_M_vCrossProductVectorWithoutBuffer(&stX, &stY, &stVerticalVector);
	MTH3D_M_vNormalizeVector(&stX, &stX);
	MTH3D_M_vCrossProductVectorWithoutBuffer(&stZ, &stX, &stY);
	MTH3D_M_vMulScalarVector(&stVector, 0.7f, &stZ);
	MTH3D_M_vSubVector(&stVector, &stOldZ, &stVector);
	MAT_fn_vTranslate(hCurrentMatrix, &stVector);
	MAT_fn_vInitTransformationAndType(hCurrentMatrix, MAT_eTransform_Rotation, &stX, &stY, &stZ, POS_fn_p_stGetTranslationVector(hCurrentMatrix));
	MAT_fn_vSetScale(hCurrentMatrix, &DNM_M_pstGetBaseBlock(p_stDynamic)->m_stScale);
}

void MEC_fn_vBaseObstacleManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, float xDT)
{
    struct MAT_tdstTransformation_ stInitialMatrix;
    struct MAT_tdstTransformation_* hInitialMatrix;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    int lObstacle;

    hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
    p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags |= 0x10;
    if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj) > 1) {
        stInitialMatrix = p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
        hInitialMatrix = &stInitialMatrix;
        if (hInitialMatrix->eType == MAT_eTransform_Identity) {
            hInitialMatrix->eType = MAT_eTransform_Translation;
        }
        MTH3D_M_vCopyVector(&hInitialMatrix->stTransformMatrix.stCol_3, &p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stCollisionTranslation);
        hInitialMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    } else {
        hInitialMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
    }
    if (MEC_fn_bCollision(&lObstacle,
                          g_a_stObstacle,
                          p_stDynamic,
                          hSupObj,
                          hInitialMatrix,
                          hCurrentMatrix,
                          (unsigned char)((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x00400000) ? 1 : 0))) {
        MEC_fn_vEdgeAnalysis(p_stDynamic, lObstacle, g_a_stObstacle, NULL);
        MEC_fn_vCollideBaseMechanic(p_stDynamic, hSupObj, lObstacle, g_a_stObstacle, xDT);
    } else {
        p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags &= 0xFFFEFFFF;
    }
}

void MEC_fn_vGiObstacleManagement ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT )
{
	long lObstacle;
	long lCounter=0;
	long lCounter1=0;
	long lFace=0;
	ACP_tdxBool bGiFace = FALSE;

	MTH_tdxReal xNormalMove;
	MTH_tdxReal	xSlope;
	MTH_tdxReal	xDotProd;

	struct MTH3D_tdstVector_ *p_stCurrentTranslation;
	struct MTH3D_tdstVector_ *p_stPreviousTranslation;
	struct MTH3D_tdstVector_ *p_stDownTranslation;
	struct MTH3D_tdstVector_ *p_stGiNormal, *p_stGiContact;
	struct MTH3D_tdstVector_ stVector, stTmpVector;
	struct MTH3D_tdstVector_ stNormalMove, stTangentMove, stMove, stSlideMove;
	struct MTH3D_tdstVector_ stVerticalVector;
	struct MTH3D_tdstVector_ stAdjustVector;

	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct DNM_stMecObstacle *p_stGiObstacle, *p_stSlideObstacle;
	struct DNM_stObstacle *p_stPreviousCeilObstacle;

	struct MAT_tdstTransformation_ a2_stPosition[2];
	struct MAT_tdstTransformation_ *p_stPOS_UpPosition = a2_stPosition;
	struct MAT_tdstTransformation_ *p_stPOS_DownPosition = a2_stPosition+1;
 	struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;

	xSlope = MEC_fn_xMaxSlope (p_stDynamic);

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	MTH3D_M_vSetVectorElements( &stVerticalVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE );

	POS_fn_vCopyMatrix(p_stPOS_DownPosition, hCurrentMatrix);
	POS_fn_vCopyMatrix(p_stPOS_UpPosition, hCurrentMatrix);

	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	MTH3D_M_vSubVector (&stMove,p_stCurrentTranslation,p_stPreviousTranslation);

	g_lCallCounter++;
	if (g_lCallCounter>5)
	{

		POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
		return;
	}

	xNormalMove = MTH_M_xMul ( xSlope, MTH3D_M_xNormVector(&stMove) );

	if (MTH_M_bLess (xNormalMove,MTH_M_xConstFloatToReal(0.35f))) xNormalMove = MTH_M_xConstFloatToReal(0.35f);

	p_stGiNormal = NULL;
	p_stGiContact = NULL;
	p_stPreviousCeilObstacle = DNM_M_p_stReportGetCeil (DNM_M_p_stDynamicsGetReport(p_stDynamic));
	if (p_stPreviousCeilObstacle)
	{
		p_stGiNormal = DNM_M_p_stObstacleGetNorm(p_stPreviousCeilObstacle);
		p_stGiContact = DNM_M_p_stObstacleGetContact(p_stPreviousCeilObstacle);
	}
	else
	{
		p_stGiNormal = &stVerticalVector;
	}

	MTH3D_M_vMulScalarVector ( &stNormalMove, MTH3D_M_xDotProductVector( &stMove, p_stGiNormal ), p_stGiNormal);
	MTH3D_M_vSubVector ( &stTangentMove, &stMove, &stNormalMove );
	MTH3D_M_vMulScalarVector ( &stVector, xNormalMove, p_stGiNormal);

	MTH3D_M_vAddVector ( &stTmpVector, p_stPreviousTranslation, &stTangentMove );
	MTH3D_M_vAddVector ( &stTmpVector, &stTmpVector, &stVector );
	POS_fn_vSetTranslationVector ( p_stPOS_UpPosition, &stTmpVector );

	p_stDownTranslation = POS_fn_p_stGetTranslationVector ( p_stPOS_DownPosition );
	MTH3D_M_vAddVector ( &stTmpVector, p_stPreviousTranslation, &stTangentMove );
	MTH3D_M_vSubVector ( &stTmpVector, &stTmpVector, &stVector );
	POS_fn_vSetTranslationVector ( p_stPOS_DownPosition, &stTmpVector );

	p_stGiObstacle = NULL;
	p_stSlideObstacle = NULL;
	p_stPreviousCeilObstacle = NULL;

	if(MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,p_stPOS_UpPosition,p_stPOS_DownPosition,TRUE))
	{
		MEC_fn_vDeleteGiBackFace (lObstacle,g_a_stObstacle,p_stDynamic,&stMove);

		for (lCounter=0; lCounter<lObstacle && (!p_stGiObstacle || !bGiFace); lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle + lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if ( (MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_GI_TYPE_GAME_MATERIAL)) && !(MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)) && (MEC_fn_bCeilObstacle (p_stDynamic,p_stTmpObstacle)) )
				{
					if (!p_stGiObstacle)
						p_stGiObstacle = p_stTmpObstacle;
					if (!MEC_fn_bIsEdge(p_stTmpObstacle))
						bGiFace = TRUE;
				}
			}
		}

		if (p_stGiObstacle)
		{
			p_stGiNormal = DNM_M_p_stObstacleGetNorm(p_stGiObstacle);
			p_stGiContact = DNM_M_p_stObstacleGetContact(p_stGiObstacle);
		}

		for (lCounter1=0; lCounter1<lObstacle && !p_stSlideObstacle; lCounter1++)
		{
			p_stTmpObstacle = g_a_stObstacle + lCounter1;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if
				(
					!MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_GI_TYPE_GAME_MATERIAL)
				||	MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)
				)
				{
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stTmpObstacle), p_stGiNormal );
					if (MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(0.707f)))
					{
						MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), p_stGiContact );
						xDotProd = MTH3D_M_xDotProductVector ( &stVector, p_stGiNormal );
						if (MTH_M_bGreater ( xDotProd, MTH_M_xConstFloatToReal(-0.01f) ))
							p_stSlideObstacle = p_stTmpObstacle;
					}
				}
			}
		}

		if (p_stSlideObstacle && lCounter1>lCounter) lCounter=lCounter1;

		MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle,g_a_stObstacle,lCounter-1);

		if (p_stGiObstacle && MEC_fn_bIsEdge(p_stGiObstacle) && !p_stSlideObstacle && !bGiFace)
		{
			for ( lCounter1=0; lCounter1<lObstacle; lCounter1++ )
			{
				p_stTmpObstacle = g_a_stObstacle+lCounter1;

				if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
				{
					MTH3D_M_vSubVector ( &stVector, p_stGiContact, DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
					if (MEC_fn_bIsNullVector(&stVector))
					{
						lFace++;

					}
				}
			}

			if (lFace==1 && !MEC_fn_bIsDoubleEdge(p_stGiObstacle))
			{

				if (!DNM_M_bDynamicsIsMechanicChange(p_stDynamic)) DNM_M_vDynamicsSetStop (p_stDynamic,TRUE);
				POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );
				MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );

				if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
					DNM_M_ulReportSetSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic),DNM_M_ulReportGetPrevSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic)) );
				return;
			}
		}

		if (p_stGiObstacle)
		{
			if(!p_stSlideObstacle)
			{
				MTH3D_M_vAddVector (&stVector, p_stDownTranslation, DNM_M_xObstacleGetTranslation (p_stGiObstacle));
				POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
			}
			else
			{

				if ( p_stSlideObstacle && MEC_fn_bIsCollide(p_stSlideObstacle) && (g_lCallCounter>2) )
				{
					MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lCounter);
					{
						struct MTH3D_tdstVector_ stResult;
						MTH3D_M_vAddVector ( &stResult, p_stDownTranslation, &stAdjustVector );
						POS_fn_vSetTranslationVector ( hCurrentMatrix, &stResult );
					}
					MTH3D_M_vSubVector (&stVector, p_stCurrentTranslation, p_stPreviousTranslation);
					MTH3D_M_vSubVector (&stMove,&stMove,&stVector);
					POS_fn_vSetTranslationVector ( hPreviousMatrix, p_stCurrentTranslation );
				}
				else

					POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );

				MEC_fn_vWallObstacleManagement ( &stSlideMove, p_stDynamic, &stMove, DNM_M_p_stObstacleGetNorm(p_stGiObstacle), DNM_M_p_stObstacleGetNorm(p_stSlideObstacle), xDT, FALSE );

				if (!MEC_fn_bIsNullVector(&stSlideMove))
				{
					MEC_fn_vGiObstacleManagement (p_stDynamic, hSupObj, xDT);
					MEC_fn_vComputeSpeed (p_stDynamic,xDT);
					return;
				}
				else POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );
			}
		}
		else
		{
			if (p_stSlideObstacle)
			{

				if ( p_stSlideObstacle && MEC_fn_bIsCollide(p_stSlideObstacle)   )
				{
					MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lCounter);
					{
						struct MTH3D_tdstVector_ stResult;
						MTH3D_M_vAddVector ( &stResult, p_stDownTranslation, &stAdjustVector );
						POS_fn_vSetTranslationVector ( hCurrentMatrix, &stResult );
					}
					MTH3D_M_vSubVector (&stVector, p_stCurrentTranslation, p_stPreviousTranslation);
					MTH3D_M_vSubVector (&stMove,&stMove,&stVector);
					POS_fn_vSetTranslationVector ( hPreviousMatrix, p_stCurrentTranslation );
				}
				else

					POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );

				MEC_fn_vWallObstacleManagement ( &stSlideMove, p_stDynamic, &stMove, p_stGiNormal, DNM_M_p_stObstacleGetNorm(p_stSlideObstacle), xDT, FALSE );

				if (!MEC_fn_bIsNullVector(&stSlideMove))
				{
					MEC_fn_vGiObstacleManagement ( p_stDynamic, hSupObj, xDT );
					MEC_fn_vComputeSpeed (p_stDynamic,xDT);
					return;
				}
				else POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );
			}
			else
			{
				POS_fn_vCopyMatrix ( hCurrentMatrix, hPreviousMatrix );
				MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
				if (!DNM_M_bDynamicsIsMechanicChange(p_stDynamic)) DNM_M_vDynamicsSetStop ( p_stDynamic, TRUE );

				if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
					DNM_M_ulReportSetSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic),DNM_M_ulReportGetPrevSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic)) );
				return;
			}
		}

		MEC_fn_vComputeSpeed (p_stDynamic,xDT);
		return;
	}

	POS_fn_vCopyMatrix ( hCurrentMatrix, hPreviousMatrix );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
	if (!DNM_M_bDynamicsIsMechanicChange(p_stDynamic)) DNM_M_vDynamicsSetStop (p_stDynamic,TRUE);

	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		DNM_M_ulReportSetSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic),DNM_M_ulReportGetPrevSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic)) );

	return;
}

void MEC_fn_vClimbObstacleManagement ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT )
{
	long lObstacle;
	long lCounter=0;
	long lCounter1=0;
	long lCounter2=0;

	ACP_tdxBool bStop = FALSE;

	MTH_tdxReal xNormalMove;
	MTH_tdxReal	xSlope;
	MTH_tdxReal	xDotProd;
	MTH_tdxReal	xDotProdMin = MTH_C_ZERO;

	struct MTH3D_tdstVector_ stY;
	struct MTH3D_tdstVector_ *p_stCurrentTranslation;
	struct MTH3D_tdstVector_ *p_stPreviousTranslation;
	struct MTH3D_tdstVector_ *p_stFrontTranslation;
	struct MTH3D_tdstVector_ *p_stNormal;

	struct MTH3D_tdstVector_ stVector;
	struct MTH3D_tdstVector_ stAdjustVector;
	struct MTH3D_tdstVector_ stTmpVector;
	struct MTH3D_tdstVector_ stMove, stNormalMove, stTangentMove, stSlideMove;
	struct MTH3D_tdstVector_ stSafeTranslation;
	struct MTH3D_tdstVector_ stNormTangentMove;

	struct DNM_stMecObstacle *p_stTmpObstacle, *p_stCurrentObstacle;
	struct DNM_stMecObstacle *p_stClimbObstacle, *p_stSlideObstacle;
	struct DNM_stMecObstacle *p_stGroundObstacle;

	struct MAT_tdstTransformation_ a2_stPosition[2];
	struct MAT_tdstTransformation_ *p_stPOS_BackPosition = a2_stPosition;
	struct MAT_tdstTransformation_ *p_stPOS_FrontPosition = a2_stPosition+1;
 	struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;

	xSlope = C_xDNM_CLIMB_SLOPE_LIMIT;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	if (DNM_M_bDynamicsIsMechanicChange	(p_stDynamic))
	{
		p_stNormal = DNM_M_pDynamicsGetWallNormal (p_stDynamic);
		if (!MTH3D_M_bIsNullVector(p_stNormal))
			MEC_fn_vOrient ( p_stDynamic, p_stNormal );
	}

	POS_fn_vCopyMatrix(p_stPOS_FrontPosition, hCurrentMatrix);
	POS_fn_vCopyMatrix(p_stPOS_BackPosition, hCurrentMatrix);

	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	MTH3D_M_vSubVector (&stMove,p_stCurrentTranslation,p_stPreviousTranslation);

	g_lCallCounter++;
	if (g_lCallCounter>3)
	{

		POS_fn_vSetTranslationVector (hCurrentMatrix,p_stPreviousTranslation);
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
		return;
	}

	MAT_fn_vGetRotationVectorBaseJ(hCurrentMatrix, &stY);
	MTH3D_M_vMulScalarVector ( &stNormalMove, MTH3D_M_xDotProductVector( &stMove, DNM_M_pDynamicsGetWallNormal (p_stDynamic)), DNM_M_pDynamicsGetWallNormal (p_stDynamic));
	MTH3D_M_vSubVector ( &stTangentMove, &stMove, &stNormalMove );

	if (g_lCallCounter==1)
		MTH3D_M_vCopyVector ( &g_stFirstMove, &stTangentMove );

	if (!MEC_fn_bIsNullVector(&stTangentMove))
	{	MTH3D_M_vNormalizeVector(&stNormTangentMove,&stTangentMove);	}
	else
		MTH3D_M_vNullVector(&stNormTangentMove);

	if (DNM_M_bDynamicsIsMechanicChange	(p_stDynamic)) xNormalMove = C_xDNM_CLIMB_FIRST_NORMAL_MOVE;
	else xNormalMove = MTH_M_xMul ( xSlope, MTH3D_M_xNormVector(&stTangentMove) );

	if (MTH_M_bLess (xNormalMove,C_xDNM_CLIMB_DEFAULT_NORMAL_MOVE)) xNormalMove = C_xDNM_CLIMB_DEFAULT_NORMAL_MOVE;

	MTH3D_M_vAddVector ( &stTmpVector, p_stPreviousTranslation, &stTangentMove );
	MTH3D_M_vMulScalarVector (&stVector, xNormalMove, DNM_M_pDynamicsGetWallNormal (p_stDynamic));
	MTH3D_M_vAddVector ( &stTmpVector, &stTmpVector, &stVector );
	POS_fn_vSetTranslationVector ( p_stPOS_BackPosition, &stTmpVector );

	p_stFrontTranslation = POS_fn_p_stGetTranslationVector ( p_stPOS_FrontPosition );
	MTH3D_M_vAddVector ( &stTmpVector, p_stPreviousTranslation, &stTangentMove );
	MTH3D_M_vSubVector ( &stTmpVector, &stTmpVector, &stVector );
	POS_fn_vSetTranslationVector ( p_stPOS_FrontPosition, &stTmpVector );

	p_stClimbObstacle = NULL;
	p_stSlideObstacle = NULL;
	p_stGroundObstacle = NULL;

	if(MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,p_stPOS_BackPosition,p_stPOS_FrontPosition,TRUE))
	{

		MEC_fn_vDeleteClimbBackFace (lObstacle,g_a_stObstacle,p_stDynamic,&stNormTangentMove);

		for (lCounter=0; lCounter<lObstacle && !p_stClimbObstacle; lCounter++)
		{
			p_stCurrentObstacle = g_a_stObstacle + lCounter;
			if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
			{
				if ( (MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stCurrentObstacle), C_xDNM_CLIMB_TYPE_GAME_MATERIAL)) && !(MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stCurrentObstacle), C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)) && (MEC_fn_bWallObstacle (p_stDynamic,p_stCurrentObstacle)) )
					p_stClimbObstacle = p_stCurrentObstacle;
			}
		}

		for (lCounter=0; lCounter<lObstacle && !p_stGroundObstacle; lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle + lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
				{
					p_stGroundObstacle = p_stTmpObstacle;
					MEC_fn_vReportCollision (p_stDynamic,hSupObj,1,p_stGroundObstacle,0);
				}
			}
		}

		if (p_stClimbObstacle)
		{
			bStop = FALSE;
			for ( lCounter1=0; lCounter1<lObstacle && !bStop; lCounter1++)
			{
				p_stTmpObstacle = g_a_stObstacle + lCounter1;
				if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
				{
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stTmpObstacle), DNM_M_p_stObstacleGetNorm(p_stClimbObstacle) );
					if (MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(0.707f)))
					{
						MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), DNM_M_p_stObstacleGetContact(p_stClimbObstacle) );
						xDotProd = MTH3D_M_xDotProductVector ( &stVector, DNM_M_p_stObstacleGetNorm(p_stClimbObstacle) );
						if (MTH_M_bGreater ( xDotProd, MTH_M_xConstFloatToReal(0.1f) ))
						{
							xDotProd = MTH3D_M_xDotProductVector ( &stNormTangentMove, DNM_M_p_stObstacleGetNorm(p_stTmpObstacle));

							if
							(
								MEC_fn_bTypeOfGameMaterial ( DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_CLIMB_TYPE_GAME_MATERIAL )
							&&	!MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)
							)
							{
								p_stSlideObstacle=NULL;
								bStop = TRUE;

							}
							else if (MTH_M_bLess(xDotProd,xDotProdMin))
							{
								xDotProdMin = xDotProd;
								p_stSlideObstacle = p_stTmpObstacle;
							}
						}
					}
				}
			}
		}

		if
		(
			p_stSlideObstacle
		&&	MEC_fn_bTypeOfGameMaterial ( DNM_M_hObstacleGetCollidedMaterial(p_stSlideObstacle), C_xDNM_CLIMB_TYPE_GAME_MATERIAL )
		&&	!MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stSlideObstacle), C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)
		&&  MEC_fn_bWallObstacle (p_stDynamic,p_stSlideObstacle)
		)
		{
			xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stSlideObstacle), DNM_M_p_stObstacleGetNorm(p_stClimbObstacle) );
			if (!MTH_M_bEqual(xDotProd,MTH_C_ZERO))
				p_stSlideObstacle = NULL;
		}

		if
		(
			DNM_M_bDynamicsIsCollisionReport(p_stDynamic)
		&& ( (DNM_M_ulReportGetPrevSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic)) & C_WOT_ulGround) != C_WOT_ulGround )
		&& !DNM_M_bDynamicsIsMechanicChange(p_stDynamic)
		&& MTH_M_bLessZero (MTH3D_M_xGetZofVector(&stTangentMove))
		)
		{
			for (lCounter2=0; lCounter2<lObstacle; lCounter2++)
			{
				p_stTmpObstacle = g_a_stObstacle + lCounter2;
				if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
				{
					if
					(
						!MEC_fn_bTypeOfGameMaterial (DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle),C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)
						&&	MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle)
					)
					{
						POS_fn_vSetTranslationVector (hCurrentMatrix,p_stPreviousTranslation);
						MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
						DNM_M_vDynamicsSetStop (p_stDynamic,TRUE);
						MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle,g_a_stObstacle,lCounter1-1);
						return;
					}
				}
			}
		}

		if (p_stSlideObstacle && lCounter1>lCounter) lCounter=lCounter1;

		MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle,g_a_stObstacle,lCounter-1);

		if (p_stClimbObstacle)
		{
			DNM_M_vDynamicsSetWallNormal ( p_stDynamic, DNM_M_p_stObstacleGetNorm(p_stClimbObstacle) );

			if(!p_stSlideObstacle)
			{
				if (!MEC_fn_bIsEdge(p_stClimbObstacle))
				{
					MTH3D_M_vAddVector (&stVector, p_stFrontTranslation, DNM_M_xObstacleGetTranslation (p_stClimbObstacle));
					POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
				}
				else
				{

					for (lCounter=0; lCounter<lObstacle && !p_stSlideObstacle; lCounter++)
					{
						p_stTmpObstacle = g_a_stObstacle + lCounter;
						if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
						{
							if ( MEC_fn_bWallObstacle ( p_stDynamic, p_stTmpObstacle ) && !MEC_fn_bIsEdge( p_stTmpObstacle ) )
								p_stSlideObstacle = p_stTmpObstacle;
						}
					}

					if (p_stSlideObstacle)
					{
						MTH3D_M_vAddVector (&stVector, p_stFrontTranslation, DNM_M_xObstacleGetTranslation (p_stSlideObstacle));
						POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
						p_stSlideObstacle = NULL;
					}
					else
					{
						MTH3D_M_vAddVector (&stVector, p_stFrontTranslation, DNM_M_xObstacleGetTranslation (p_stClimbObstacle));
						POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
					}
				}
			}
			else
			{
				if ( p_stSlideObstacle && MEC_fn_bIsCollide(p_stSlideObstacle) && ( (g_lCallCounter>2) || DNM_M_bDynamicsIsMechanicChange(p_stDynamic) ) )
				{
					MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lCounter-1);

					xDotProd = MTH3D_M_xDotProductVector (&stAdjustVector,DNM_M_p_stObstacleGetNorm(p_stClimbObstacle));
					MTH3D_M_vMulScalarVector (&stVector,xDotProd,DNM_M_p_stObstacleGetNorm(p_stClimbObstacle));
					MTH3D_M_vSubVector (&stAdjustVector,&stAdjustVector,&stVector);
					MTH3D_M_vAddVector (&stAdjustVector,&stAdjustVector,DNM_M_xObstacleGetTranslation (p_stClimbObstacle));

					MTH3D_M_vAddVector (&stSafeTranslation, p_stFrontTranslation, &stAdjustVector);
					MTH3D_M_vSubVector (&stVector, &stSafeTranslation, p_stPreviousTranslation);
					MTH3D_M_vSubVector (&stMove,&stMove,&stVector);

				}
				else

					MTH3D_M_vCopyVector (&stSafeTranslation,p_stPreviousTranslation);

				POS_fn_vSetTranslationVector (hCurrentMatrix,&stSafeTranslation);

				MEC_fn_vWallObstacleManagement ( &stSlideMove, p_stDynamic, &stMove, DNM_M_p_stObstacleGetNorm(p_stClimbObstacle), DNM_M_p_stObstacleGetNorm(p_stSlideObstacle), xDT, TRUE );

				xDotProd = MTH3D_M_xDotProductVector (&g_stFirstMove,&stSlideMove);

				if (!MEC_fn_bIsNullVector(&stSlideMove)&&MTH_M_bGreaterEqualZero(xDotProd))
				{
					MEC_fn_vClimbObstacleManagement (p_stDynamic, hSupObj, xDT);
					MEC_fn_vComputeSpeed (p_stDynamic,xDT);
					return;
				}
				else
					POS_fn_vSetTranslationVector (hCurrentMatrix,&stSafeTranslation);
			}
		}
		else
		{
			if (p_stSlideObstacle)
			{
				{
					MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lCounter);

					MTH3D_M_vAddVector (&stSafeTranslation, p_stFrontTranslation, &stAdjustVector);
					MTH3D_M_vSubVector (&stVector, &stSafeTranslation, p_stPreviousTranslation);
					MTH3D_M_vSubVector (&stMove,&stMove,&stVector);

				}

				POS_fn_vSetTranslationVector (hCurrentMatrix,&stSafeTranslation);

				MEC_fn_vWallObstacleManagement ( &stSlideMove, p_stDynamic, &stMove, &stY, DNM_M_p_stObstacleGetNorm(p_stSlideObstacle), xDT, TRUE );

				xDotProd = MTH3D_M_xDotProductVector (&g_stFirstMove,&stSlideMove);
				if (MTH_M_bLessZero(xDotProd))
				{

					POS_fn_vSetTranslationVector (hCurrentMatrix,p_stPreviousTranslation);
					MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
					return;
				}

				if (!MEC_fn_bIsNullVector(&stSlideMove))
				{
					MEC_fn_vClimbObstacleManagement ( p_stDynamic, hSupObj, xDT );
					MEC_fn_vComputeSpeed (p_stDynamic,xDT);
					return;
				}
				else
					POS_fn_vSetTranslationVector (hCurrentMatrix,&stSafeTranslation);
			}
			else
			{
				POS_fn_vCopyMatrix ( hCurrentMatrix, hPreviousMatrix );
				MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
				DNM_M_vDynamicsSetStop ( p_stDynamic, TRUE );

				if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
					DNM_M_ulReportSetSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic),DNM_M_ulReportGetPrevSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic)) );
				return;
			}
		}

		if ( p_stClimbObstacle && !MEC_fn_bIsEdge(p_stClimbObstacle) )
		{
			p_stNormal = DNM_M_p_stObstacleGetNorm (p_stClimbObstacle);
			MTH3D_M_vSubVector (&stVector,p_stNormal,&stY);
			if (!MEC_fn_bIsNullVector(&stVector))
				MEC_fn_vOrient ( p_stDynamic, p_stNormal );
		}

		MEC_fn_vComputeSpeed (p_stDynamic,xDT);
		return;
	}

	POS_fn_vCopyMatrix ( hCurrentMatrix, hPreviousMatrix );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
	DNM_M_vDynamicsSetStop (p_stDynamic,TRUE);

	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		DNM_M_ulReportSetSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic),DNM_M_ulReportGetPrevSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic)) );

	return;
}

void MEC_fn_vGroundObstacleManagement ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT )
{
	long lObstacle, lObstacle2;
	long lCounter, lObstacleCounter;

	MTH_tdxReal xSlide;
	MTH_tdxReal xFactor;
	MTH_tdxReal	xSpeedZ;

	struct MAT_tdstTransformation_ a2_stPosition[2];
	struct MAT_tdstTransformation_ *p_stPOS_DownPosition = a2_stPosition;
	struct MAT_tdstTransformation_ *p_stPOS_UpPosition = a2_stPosition+1;
	struct MAT_tdstTransformation_ stPreviousMatrix;
	struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;

	struct MTH3D_tdstVector_ stVector;
	struct MTH3D_tdstVector_ stUpVector, stDownVector;
	struct MTH3D_tdstVector_ stMove;
	struct MTH3D_tdstVector_ stVertical;
	struct MTH3D_tdstVector_ stNormalMove;
	struct MTH3D_tdstVector_ stTangentMove;
	struct MTH3D_tdstVector_ stAbsoluteTangentMove;
	struct MTH3D_tdstVector_ stAdjustVector, stAdjustVector1;
	struct MTH3D_tdstVector_ stWallMove;
	struct MTH3D_tdstVector_ stSafeTranslation;
	struct MTH3D_tdstVector_ stGroundNormal;

	struct MTH3D_tdstVector_ *p_stCurrentTranslation;
	struct MTH3D_tdstVector_ *p_stPreviousTranslation;
	struct MTH3D_tdstVector_ *p_stDownTranslation;
	struct MTH3D_tdstVector_ *p_stNormal;

	ACP_tdxBool bStep;
	ACP_tdxBool bFirstGround;
	ACP_tdxBool bOk = TRUE;
	ACP_tdxBool bWallCheck = FALSE;

	MTH_tdxReal	xMinSlope;
	MTH_tdxReal	xMaxSlope;
	MTH_tdxReal xDotProduct;
	MTH_tdxReal xNormTangentMove;
	MTH_tdxReal xWallDistance = MTH_C_InfinitPlus;
	MTH_tdxReal xTmpReal;

	struct DNM_stMecObstacle *p_stGroundObstacle, *p_stWallObstacle, *p_stTmpObstacle, *p_stWallObstacle2, *p_stMobileObstacle;
	struct DNM_stObstacle *p_stObstacle;
	struct HIE_tdstSuperObject_* hSupObjCol;

	xMinSlope = MEC_fn_xMinSlope ( p_stDynamic);
	xMaxSlope = MEC_fn_xMaxSlope ( p_stDynamic);
	MTH3D_M_vSetVectorElements( &stVertical, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	MTH3D_M_vNullVector (&stAdjustVector);
	p_stGroundObstacle = NULL;
	p_stWallObstacle = NULL;
	p_stObstacle = NULL;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		p_stObstacle = DNM_M_p_stReportGetGround (DNM_M_p_stDynamicsGetReport (p_stDynamic));

	POS_fn_vCopyMatrix(p_stPOS_DownPosition, hCurrentMatrix);
	POS_fn_vCopyMatrix(p_stPOS_UpPosition, hPreviousMatrix);

	if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj)>1)
	{
		hPreviousMatrix = &stPreviousMatrix;
		POS_fn_vCopyMatrix (hPreviousMatrix,DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic));
		MEC_fn_vGetCollisionTranslation (p_stDynamic,hPreviousMatrix);
	}

	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	MTH3D_M_vSubVector (&stMove,p_stCurrentTranslation,p_stPreviousTranslation);

	if (DNM_M_bDynamicsIsMechanicChange(p_stDynamic) && !g_lCallCounter)
	{
		if (MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hPreviousMatrix,TRUE))
		{
			MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
			MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );
			MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lObstacle);
			MAT_fn_vTranslate (hPreviousMatrix,&stAdjustVector);
		}
	}

	g_lCallCounter++;
	if (g_lCallCounter>3)
	{
		DNM_M_vDynamicsSetForceSafeWalk (p_stDynamic,TRUE);

		if (MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hPreviousMatrix,TRUE))
		{
			MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
			MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );
			MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lObstacle);
			MAT_fn_vTranslate (hPreviousMatrix,&stAdjustVector);
		}

		POS_fn_vSetTranslationVector ( hCurrentMatrix, p_stPreviousTranslation );
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
		return;
	}

	p_stNormal = &stVertical;

	if (p_stObstacle && !DNM_M_bDynamicsIsMechanicChange(p_stDynamic))
	{
		p_stNormal = DNM_M_p_stObstacleGetNorm (p_stObstacle);
		if (MTH3D_M_bIsNullVector(p_stNormal))
		{
			p_stNormal = &stVertical;
		}
	}

	xDotProduct	= MTH3D_M_xDotProductVector (&stMove,p_stNormal);
	MTH3D_M_vMulScalarVector (&stNormalMove,xDotProduct,p_stNormal);
	MTH3D_M_vSubVector (&stTangentMove,&stMove,&stNormalMove);

	xNormTangentMove = MTH3D_M_xNormVector(&stTangentMove);

	if (g_lCallCounter==1)
	{
		g_bHighSpeed = MTH_M_bGreater(xNormTangentMove,C_ulDNM_RAYMAN_ZDM_RADIUS) || DNM_M_bDynamicsIsForceSafeWalk(p_stDynamic) || DNM_M_bDynamicsIsMechanicChange(p_stDynamic);
		DNM_M_vDynamicsSetForceSafeWalk ( p_stDynamic, FALSE );
	}
	else if (!g_bHighSpeed)
	{
		if (DNM_M_bDynamicsIsForceSafeWalk(p_stDynamic))
			g_bHighSpeed = TRUE;
	}

	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && MEC_fn_bIsPlatform(p_stDynamic))
	{
		MTH3D_M_vSubVector (&stAbsoluteTangentMove,p_stCurrentTranslation,POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(p_stDynamic)));
		xDotProduct	= MTH3D_M_xDotProductVector (&stAbsoluteTangentMove,p_stNormal);
		MTH3D_M_vMulScalarVector (&stVector,xDotProduct,p_stNormal);
		MTH3D_M_vSubVector (&stAbsoluteTangentMove,&stAbsoluteTangentMove,&stVector);
	}
	else
		MTH3D_M_vCopyVector ( &stAbsoluteTangentMove, &stTangentMove );

	if ( MTH_M_bLess(xNormTangentMove,C_xDNM_NUL_MOVE) && MTH_M_bGreater(MTH3D_M_xNormVector(&stNormalMove),C_xDNM_NUL_MOVE) && ( !DNM_M_bDynamicsIsComplexSize(p_stDynamic) || !MEC_fn_bIsPlatform(p_stDynamic) ) && !DNM_M_bDynamicsIsMechanicChange(p_stDynamic) )
	{
		MEC_fn_vBaseObstacleManagement ( p_stDynamic, hSupObj, xDT );
		DNM_M_bDynamicsSetMechanicChange ( p_stDynamic, FALSE );

		if (DNM_M_ulReportGetSurfaceState(&g_stReport)&C_WOT_ulGround)
		{
			p_stGroundObstacle = DNM_M_p_stReportGetGround (&g_stReport);
			xSlide = MEC_fn_xGetSlide (p_stDynamic,p_stGroundObstacle);
			if (MTH_M_bEqual(xSlide,MTH_C_ZERO)) DNM_M_vDynamicsSetNoGravity (p_stDynamic,TRUE);
		}

		return;
	}

	xSpeedZ = MTH_M_xMul ( MTH3D_M_xGetZofVector (DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), xDT );

	xFactor = MTH_M_xMul (xMinSlope, xNormTangentMove);
	if (MTH_M_bGreater (xFactor,MTH_M_xNeg(C_xDNM_ON_GROUND_DEFAULT_NORMAL_MOVE))) xFactor = MTH_M_xNeg(C_xDNM_ON_GROUND_DEFAULT_NORMAL_MOVE);

	if (DNM_M_bDynamicsIsMechanicChange(p_stDynamic))
	if (MTH_M_bGreater (xFactor,xSpeedZ)) xFactor = xSpeedZ;

	p_stDownTranslation = POS_fn_p_stGetTranslationVector ( p_stPOS_DownPosition );
	POS_fn_vSetTranslationVector ( p_stPOS_DownPosition, p_stPreviousTranslation );
	MTH3D_M_vAddVector (p_stDownTranslation,p_stDownTranslation,&stTangentMove);
	MTH3D_M_vMulScalarVector (&stDownVector,xFactor,p_stNormal);
	MAT_fn_vTranslate (p_stPOS_DownPosition,&stDownVector);

	lObstacle2 = 0;
	{
		struct MTH3D_tdstVector_ stTmpVector;
		MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stTangentMove);
		POS_fn_vSetTranslationVector ( p_stPOS_UpPosition, &stTmpVector );
	}

	if (MEC_fn_bCollision(&lObstacle2,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,p_stPOS_UpPosition,TRUE))
	{
		for (lCounter=0; lCounter<lObstacle2; lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if (!MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
					MEC_fn_vInvalidateObstacle (p_stTmpObstacle);
			}
		}
		MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle2,g_a_stObstacle,lObstacle2);
	}

	xFactor = MTH_M_xMul (xMaxSlope, xNormTangentMove);
	if (MTH_M_bLess (xFactor,C_xDNM_ON_GROUND_DEFAULT_NORMAL_MOVE)) xFactor = C_xDNM_ON_GROUND_DEFAULT_NORMAL_MOVE;

	{
		struct MTH3D_tdstVector_ stTmpVector;
		MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stTangentMove);
		POS_fn_vSetTranslationVector ( p_stPOS_UpPosition, &stTmpVector );
	}
	MTH3D_M_vMulScalarVector (&stUpVector,xFactor,p_stNormal);
	MAT_fn_vTranslate (p_stPOS_UpPosition,&stUpVector);

	COL_g_lMaxNumberOfCollisions = COL_C_xMaxNumberOfCollisions - lObstacle2;
	MEC_fn_bCollision(&lObstacle,g_a_stObstacle+lObstacle2,p_stDynamic,hSupObj,p_stPOS_UpPosition,p_stPOS_DownPosition,TRUE);
	lObstacle += lObstacle2;
	COL_g_lMaxNumberOfCollisions = COL_C_xMaxNumberOfCollisions;

	if (lObstacle)
	{
		p_stGroundObstacle = MEC_fn_pSelectGround (p_stDynamic,lObstacle-lObstacle2,g_a_stObstacle+lObstacle2,&stTangentMove,&bFirstGround);

		if (p_stGroundObstacle)
			bStep = MEC_fn_bDetectStep (p_stDynamic, lObstacle-lObstacle2, g_a_stObstacle+lObstacle2, p_stGroundObstacle, &stAbsoluteTangentMove );
		else
			bStep = FALSE;

		if (!bStep && (g_lCallCounter==1)) MEC_fn_vEdgeAnalysis (p_stDynamic, lObstacle-lObstacle2, g_a_stObstacle+lObstacle2, p_stGroundObstacle);

		if (bFirstGround) MEC_fn_vDeleteWallEdge (lObstacle, g_a_stObstacle, p_stDynamic);
		MEC_fn_vDeleteUnderGroundWall (lObstacle, g_a_stObstacle, p_stDynamic,p_stGroundObstacle);
		MEC_fn_vDeleteOnGroundBackFace (lObstacle, g_a_stObstacle, p_stDynamic, &stAbsoluteTangentMove, p_stGroundObstacle );

		if (MEC_fn_bMainActor(hSupObj) && (g_lCallCounter==1))
			MEC_fn_vCrashAnalysis ( p_stDynamic,lObstacle, g_a_stObstacle );

		p_stWallObstacle = NULL;
		p_stMobileObstacle = NULL;
		lObstacleCounter = 0;

		if (lObstacle2)
		{
			for (lCounter=0; lCounter<lObstacle2; lCounter++)
			{
				p_stWallObstacle2 = g_a_stObstacle+lCounter;
				if (MEC_fn_bIsObstacleValid(p_stWallObstacle2))
				{
					if ( MEC_fn_bIsCollide(p_stWallObstacle2) && !MEC_fn_bGroundObstacle(p_stDynamic,p_stWallObstacle2) )
						bWallCheck = TRUE;
				}
			}
		}

		for (lCounter=0; lCounter<lObstacle; lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if (MEC_fn_bGroundObstacle (p_stDynamic,p_stTmpObstacle))
				{
					if (p_stGroundObstacle==p_stTmpObstacle)
						lObstacleCounter = lCounter;
				}
				else
				{
					if ( ((DNM_M_eObstacleGetType(p_stTmpObstacle)&DNM_ObsType_Mobile)==DNM_ObsType_Mobile) && !p_stMobileObstacle )
					{
						hSupObjCol = DNM_M_p_stObstacleGetObject (p_stTmpObstacle);

						if (HIE_fn_bIsSuperObjectValid(hSupObjCol) && !MEC_fn_bMainActor(hSupObjCol))
						{
							hSupObjCol = MEC_fn_hGetFatherActor (hSupObjCol);
							if ((fn_ulStandardGameGetCustomBitsSO(hSupObjCol) & C_ulDNM_CAN_PUSH_RAYMAN_CUSTOM_BIT) == C_ulDNM_CAN_PUSH_RAYMAN_CUSTOM_BIT)
							{
								if (!MEC_fn_bGroundObstacle (p_stDynamic,p_stTmpObstacle))
									p_stMobileObstacle = p_stTmpObstacle;
								if (MEC_fn_bCeilObstacle (p_stDynamic,p_stTmpObstacle) && (g_lCallCounter==1))
									MEC_fn_vInvalidateObstacle (p_stTmpObstacle);
							}
						}
					}

					if (MEC_fn_bWallObstacle (p_stDynamic,p_stTmpObstacle))
					{
						MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), p_stPreviousTranslation );

						xTmpReal = MTH_M_xAdd ( MTH_M_xSqr(MTH3D_M_xGetXofVector(&stVector)),MTH_M_xSqr(MTH3D_M_xGetYofVector(&stVector)) );

						if (MTH_M_bLess(xTmpReal,xWallDistance))
						{
							p_stWallObstacle = p_stTmpObstacle;
							lObstacleCounter = lCounter;
							xWallDistance = xTmpReal;
						}
					}
					else
					{

						if (!p_stWallObstacle)
						{
							p_stWallObstacle = p_stTmpObstacle;
							lObstacleCounter = lCounter;
						}
					}
				}
			}
		}

		MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle-lObstacle2,g_a_stObstacle+lObstacle2,lObstacleCounter);

		if (DNM_M_bDynamicsIsCanFall(p_stDynamic) && DNM_M_bDynamicsIsNeverFall(p_stDynamic) && !p_stWallObstacle)
		{
			{
				struct MTH3D_tdstVector_ stTmpVector;
				MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stTangentMove);
				POS_fn_vSetTranslationVector ( hCurrentMatrix, &stTmpVector );
			}
			MEC_fn_vComputeSpeed (p_stDynamic,xDT);
			return;
		}

		if (p_stGroundObstacle)
		{
			xSlide = MEC_fn_xGetSlide (p_stDynamic,p_stGroundObstacle);
			if (MTH_M_bEqual(xSlide,MTH_C_ZERO)) DNM_M_vDynamicsSetNoGravity (p_stDynamic,TRUE);

			if(!p_stWallObstacle)
			{

				MTH3D_M_vAddVector (&stVector, p_stDownTranslation, DNM_M_xObstacleGetTranslation (p_stGroundObstacle));
				POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
				MTH3D_M_vSubVector (&stVector, POS_fn_p_stGetTranslationVector(hCurrentMatrix), &stTangentMove);
				POS_fn_vSetTranslationVector ( hPreviousMatrix, &stVector );

				if ( (g_lCallCounter==1) && ( DNM_M_bDynamicsIsCollisionReport(p_stDynamic) && ((DNM_M_ulReportGetPrevSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic))&C_WOT_ulWall)!=C_WOT_ulWall) ))
					DNM_M_vDynamicsSetWallAdjust(p_stDynamic,TRUE);
			}
			else
			{
				if ( p_stMobileObstacle && (g_lCallCounter==1) )
				{
					DNM_M_vDynamicsSetForceSafeWalk (p_stDynamic,TRUE);
					MTH3D_M_vCopyVector (&stGroundNormal,DNM_M_p_stObstacleGetNorm(p_stGroundObstacle));
					p_stWallObstacle2 = NULL;

					if(MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hPreviousMatrix,TRUE))
					{
						MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
						MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );

						for (lCounter=0; lCounter<lObstacle && !p_stWallObstacle2; lCounter++)
						{
							p_stTmpObstacle = g_a_stObstacle + lCounter;
							if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) )
							{
								if ((DNM_M_eObstacleGetType(p_stTmpObstacle)&DNM_ObsType_Mobile)==DNM_ObsType_Mobile)
									p_stWallObstacle2 = p_stTmpObstacle;
							}
						}

						if (p_stWallObstacle2)
						{
							xDotProduct = MTH_M_xSub (MTH3D_M_xDotProductVector (DNM_M_xObstacleGetTranslation(p_stWallObstacle2),&stGroundNormal),C_xDNM_MTH_EPSILON);
							MTH3D_M_vMulScalarVector (&stVector,xDotProduct,&stGroundNormal);
							MTH3D_M_vSubVector (&stVector,DNM_M_xObstacleGetTranslation(p_stWallObstacle2),&stVector);
							{
								struct MTH3D_tdstVector_ stTmpVector;
								MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stVector);
								POS_fn_vSetTranslationVector ( hCurrentMatrix, &stTmpVector );
							}

							if(MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hCurrentMatrix,TRUE))
							{
								MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
								MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );
								MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lObstacle);
								{
									struct MTH3D_tdstVector_ stTmpVector;
									MTH3D_M_vAddVector (&stTmpVector,p_stCurrentTranslation,&stAdjustVector);
									POS_fn_vSetTranslationVector ( hPreviousMatrix, &stTmpVector );
								}
								{
									struct MTH3D_tdstVector_ stTmpVector;
									MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stMove);
									POS_fn_vSetTranslationVector ( hCurrentMatrix, &stTmpVector );
								}
							}
						}
					}

					if (!MEC_fn_bIsNullVector(&stMove))
						MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
				}
				else
				{
					if (DNM_M_bDynamicsIsWallAdjust(p_stDynamic) && ( DNM_M_bDynamicsIsCollisionReport(p_stDynamic) && ((DNM_M_ulReportGetPrevSurfaceState(DNM_M_p_stDynamicsGetReport(p_stDynamic))&C_WOT_ulWall)!=C_WOT_ulWall) ) )
					{
						bWallCheck=TRUE;
						DNM_M_vDynamicsSetWallAdjust(p_stDynamic,FALSE);
					}

					DNM_M_vDynamicsSetForceSafeWalk (p_stDynamic,TRUE);

					MTH3D_M_vCopyVector (&stSafeTranslation,p_stPreviousTranslation);
					POS_fn_vSetTranslationVector ( hCurrentMatrix, &stSafeTranslation );

					MEC_fn_vWallObstacleManagement ( &stWallMove, p_stDynamic, &stMove, DNM_M_p_stObstacleGetNorm(p_stGroundObstacle), DNM_M_p_stObstacleGetNorm(p_stWallObstacle), xDT, FALSE );

					if (bOk && !(DNM_M_bDynamicsIsComplexSize(p_stDynamic) && MEC_fn_bIsPlatform(p_stDynamic)))
					{

						MTH3D_M_vSubVector ( &stVector, &stMove, &stWallMove );
						if (!MEC_fn_bIsNullVector(&stWallMove))
							MEC_fn_vGroundObstacleManagement (p_stDynamic, hSupObj, xDT);
						else
						{

							POS_fn_vSetTranslationVector ( hCurrentMatrix, &stSafeTranslation );
						}
					}
					else
					{
						if (MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hCurrentMatrix,hCurrentMatrix,TRUE))
						{
							MEC_fn_vDeleteBaseBackFace ( lObstacle,g_a_stObstacle, p_stDynamic );
							MEC_fn_vDeleteNullTranslationObstacle ( lObstacle, g_a_stObstacle );
							for (lCounter=0; lCounter<lObstacle; lCounter++)
							{
								p_stTmpObstacle = g_a_stObstacle+lCounter;
								if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
								{
									if ( ((DNM_M_eObstacleGetType(p_stTmpObstacle)&DNM_ObsType_Mobile)==DNM_ObsType_Mobile) && !p_stMobileObstacle )
									{
										hSupObjCol = DNM_M_p_stObstacleGetObject (p_stTmpObstacle);

										if (HIE_fn_bIsSuperObjectValid(hSupObjCol) && !MEC_fn_bMainActor(hSupObjCol))
										{
											hSupObjCol = MEC_fn_hGetFatherActor (hSupObjCol);
											if ((fn_ulStandardGameGetCustomBitsSO(hSupObjCol) & C_ulDNM_CAN_PUSH_RAYMAN_CUSTOM_BIT) == C_ulDNM_CAN_PUSH_RAYMAN_CUSTOM_BIT)
											{
												if (MEC_fn_bCeilObstacle (p_stDynamic,p_stTmpObstacle))
													MEC_fn_vInvalidateObstacle (p_stTmpObstacle);
											}
										}
									}
								}
							}
							MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lObstacle);
							MAT_fn_vTranslate (hCurrentMatrix,&stAdjustVector);
						}

						MEC_fn_vComputeSpeed (p_stDynamic,xDT);
						return;
					}
				}
			}
		}
		else
		{
			if ( p_stWallObstacle )
			{

				MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle-lObstacle2, g_a_stObstacle+lObstacle2, lObstacle-lObstacle2);
				if (lObstacle2)
					MEC_fn_vComputeAdjustVector (&stAdjustVector1, p_stDynamic, lObstacle2, g_a_stObstacle, lObstacle2);
				else
					MTH3D_M_vNullVector (&stAdjustVector1);

				if ( !lObstacle2 || MEC_fn_bIsNullVector(&stAdjustVector) || MEC_fn_bIsNullVector(&stAdjustVector1) )
				{
					MTH3D_M_vAddVector ( &stAdjustVector, &stAdjustVector, &stAdjustVector1 );
				}
				else
				{
					MTH3D_M_vNormalizeVector ( &stVector, &stAdjustVector1 );
					xDotProduct = MTH3D_M_xDotProductVector (&stAdjustVector,&stVector);
					if (MTH_M_bLess(xDotProduct,MTH3D_M_xNormVector(&stAdjustVector1)))
					{
						MTH3D_M_vMulScalarVector (&stVector,xDotProduct,&stVector);
						MTH3D_M_vSubVector (&stAdjustVector,&stAdjustVector,&stVector);
						MTH3D_M_vAddVector (&stAdjustVector,&stAdjustVector,&stAdjustVector1);
					}
				}

				MTH3D_M_vAddVector (&stSafeTranslation,  p_stDownTranslation, &stAdjustVector);

				MTH3D_M_vSubVector (&stVector, &stSafeTranslation, p_stPreviousTranslation);
				MTH3D_M_vSubVector (&stMove,&stMove,&stVector);

				DNM_M_vDynamicsSetForceSafeWalk (p_stDynamic,TRUE);

				POS_fn_vSetTranslationVector ( hCurrentMatrix, &stSafeTranslation );

				MEC_fn_vWallObstacleManagement ( &stWallMove, p_stDynamic, &stMove, p_stNormal, DNM_M_p_stObstacleGetNorm(p_stWallObstacle), xDT, FALSE );

				if (!MEC_fn_bIsNullVector(&stWallMove)) MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
				else
					POS_fn_vSetTranslationVector ( hCurrentMatrix, &stSafeTranslation );
			}
			else
			{
				DNM_M_vDynamicsSetForceSafeWalk (p_stDynamic,TRUE);

				if ( MTH_M_bGreater(MTH3D_M_xNormVector(&stNormalMove),C_ulDNM_RAYMAN_ZDM_RADIUS) && MTH_M_bLessZero(MTH3D_M_xGetZofVector(&stNormalMove)) )
					POS_fn_vCopyMatrix ( hCurrentMatrix, p_stPOS_DownPosition );

				if (DNM_M_bDynamicsIsNeverFall(p_stDynamic))
				{
					{
						struct MTH3D_tdstVector_ stTmpVector;
						MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stTangentMove);
						POS_fn_vSetTranslationVector ( hCurrentMatrix, &stTmpVector );
					}
				}

				if (g_lCallCounter>1)
					POS_fn_vUnknownCopyTranslation ( hCurrentMatrix, hPreviousMatrix );

				DNM_M_vDynamicsSetStop (p_stDynamic,FALSE);
			}
		}

		MEC_fn_vComputeSpeed (p_stDynamic,xDT);
		return;
	}
	DNM_M_vDynamicsSetForceSafeWalk (p_stDynamic,TRUE);

	if ( MTH_M_bGreater(MTH3D_M_xNormVector(&stNormalMove),C_ulDNM_RAYMAN_ZDM_RADIUS) && MTH_M_bLessZero(MTH3D_M_xGetZofVector(&stNormalMove)) )
		POS_fn_vCopyMatrix ( hCurrentMatrix, p_stPOS_DownPosition );

	if (DNM_M_bDynamicsIsNeverFall(p_stDynamic))
	{
		{
			struct MTH3D_tdstVector_ stTmpVector;
			MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stTangentMove);
			POS_fn_vSetTranslationVector ( hCurrentMatrix, &stTmpVector );
		}
	}

	if (g_lCallCounter>1)
		POS_fn_vUnknownCopyTranslation ( hCurrentMatrix, hPreviousMatrix );

	DNM_M_vDynamicsSetStop (p_stDynamic,FALSE);
	MEC_fn_vComputeSpeed (p_stDynamic,xDT);
	return;
}

void MTH4D_fn_vCopy3DTo4DVector(struct MTH4D_tdstVector_ *p_stDest, struct MTH3D_tdstVector_ *p_stSrc)
{
    p_stDest->xX = p_stSrc->xX;
    p_stDest->xY = p_stSrc->xY;
    p_stDest->xZ = p_stSrc->xZ;
    p_stDest->xW = 1.0f;
}

void MEC_fn_vGroundGuess (struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT)
{
	struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;
	struct MTH3D_tdstVector_* p_stNormal;
	struct MTH3D_tdstVector_ *p_stCurrentTranslation, *p_stPreviousTranslation;
	struct MTH3D_tdstVector_ stMove, stVector, stTmpVector;
	MTH_tdxReal xDotProd;
	p_stNormal = DNM_M_pDynamicsGetGroundNormal (p_stDynamic);
	if (MTH3D_M_bIsNullVector(p_stNormal)) return;
	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	MTH3D_M_vSubVector (&stMove,p_stCurrentTranslation,p_stPreviousTranslation);
	xDotProd = MTH3D_M_xDotProductVector (&stMove,p_stNormal);
	MTH3D_M_vNormalizeVector (&stVector,p_stNormal);
	MTH3D_M_vMulScalarVector (&stVector,xDotProd,&stVector);
	MTH3D_M_vSubVector (&stMove,&stMove,&stVector);
	MTH3D_M_vAddVector (&stTmpVector,p_stPreviousTranslation,&stMove);
	POS_fn_vSetTranslationVector (hCurrentMatrix,&stTmpVector);
	MEC_fn_vComputeSpeed (p_stDynamic,xDT);
}

void MEC_fn_vSwimObstacleManagement ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT )
{
	long lObstacle;
	struct MAT_tdstTransformation_ *hCurrentMatrix, *hInitialMatrix;
	struct MAT_tdstTransformation_ stInitialMatrix;
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hAbsolutePreviousMatrix = NULL;
	struct MTH3D_tdstVector_ stIncidentVector, stResultantVector;
	struct MTH3D_tdstVector_ stNormalizeIncidentVector;
	struct MTH3D_tdstVector_ stPosition;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stBaseRebound, stBaseSlide;
	struct MTH3D_tdstVector_ stVector;
	struct MTH3D_tdstVector_ stExtremPosition;
	struct MTH3D_tdstVector_ stAdjustVector;
	struct MTH3D_tdstVector_ stNormalVector;
	struct MTH3D_tdstVector_ stNormalObstacle;
	struct MTH3D_tdstVector_ stNormalPart;
	struct MTH3D_tdstVector_* p_stNormal;
	MTH_tdxReal xDotProd;
	MTH_tdxReal xNorm;
	MTH_tdxReal xRealTmp;
	MTH_tdxReal xRate;
	MTH_tdxReal xZWater;
	MTH_tdxReal xOneMinusRate;
	ACP_tdxBool bOnlyEdge;
	ACP_tdxBool bEdge = FALSE;
	ACP_tdxBool bWaterSurface = FALSE;
	MTH_tdxReal xSlide, xRebound;
	ACP_tdxBool bWaterBlock = FALSE;
	struct DNM_stMecObstacle *p_stObstacle, *p_stTmpObstacle, *p_stGroundObstacle;
	long lCounter;
	long lObstacleCounter = 0;
	long lGroundObstacle = 0;
	long lWaterObstacle;

	MTH3D_M_vNullVector (&stNormalizeIncidentVector);

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj)>1)
	{
		hInitialMatrix = &stInitialMatrix;
		stInitialMatrix = *DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
		MEC_fn_vGetCollisionTranslation (p_stDynamic,&stInitialMatrix);
	}
	else hInitialMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	if (MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hInitialMatrix,hCurrentMatrix,(ACP_tdxBool)DNM_M_bDynamicsIsHanging(p_stDynamic)))
	{
		hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
		hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix (p_stDynamic);
		p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
		p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );

		p_stObstacle = NULL;
		p_stGroundObstacle = NULL;
		MTH3D_M_vNullVector (&stNormalVector);
		lWaterObstacle = 0;

		for (lCounter=0; lCounter<lObstacle && !p_stGroundObstacle; lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
				{
					p_stGroundObstacle = p_stTmpObstacle;
					lGroundObstacle = lCounter;
				}
			}
		}

		if (p_stGroundObstacle)
		{
			if ( ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulWater ) != C_WOT_ulWater )
			{
				MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
				DNM_M_ulReportSetSurfaceState (&g_stReport,DNM_M_ulReportGetSurfaceState(&g_stReport)&(~C_WOT_ulWater));
				return;
			}
		}

		bOnlyEdge = TRUE;
		for (lCounter=0; lCounter<lObstacle && !p_stObstacle; lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle+lCounter;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				p_stObstacle = p_stTmpObstacle;
				lObstacleCounter = lCounter;
			}
		}

		for (lCounter=0; lCounter<lObstacle; lCounter++)
		{
			p_stTmpObstacle = g_a_stObstacle+lCounter;
			if (MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stTmpObstacle), C_xDNM_WATER_TYPE_GAME_MATERIAL))
				bWaterSurface = TRUE;
			if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
			{
				if ( MEC_fn_bIsWater(p_stTmpObstacle) && !lWaterObstacle )
					lWaterObstacle = lCounter;
				if (!MEC_fn_bIsEdge(p_stTmpObstacle))
					bOnlyEdge = FALSE;
				else
					bEdge = TRUE;
			}
		}

		if (!p_stObstacle)
			return;

		if (p_stGroundObstacle && lGroundObstacle>lObstacleCounter)
			lObstacleCounter = lGroundObstacle;
		if (lWaterObstacle>lObstacleCounter)
			lObstacleCounter = lWaterObstacle;

		MEC_fn_vReportCollision (p_stDynamic,hSupObj,lObstacle,g_a_stObstacle,lObstacleCounter);

		if (!bOnlyEdge)
			p_stNormal = DNM_M_p_stObstacleGetNorm (p_stObstacle);
		else
		{
			p_stNormal = &stNormalVector;
			for (lCounter=0; lCounter<lObstacle; lCounter++)
			{
				p_stTmpObstacle = g_a_stObstacle+lCounter;
				if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
					MTH3D_M_vAddVector ( p_stNormal, p_stNormal, DNM_M_p_stObstacleGetNorm(p_stTmpObstacle) );
			}
			if (!MTH3D_M_bIsNullVector(p_stNormal))
			{	MTH3D_M_vNormalizeVector ( p_stNormal, p_stNormal );	}
			else
				p_stNormal = DNM_M_p_stObstacleGetNorm(p_stObstacle);
		}

		xSlide = MEC_fn_xGetSlide (p_stDynamic,p_stObstacle);
		xRebound = MEC_fn_xGetRebound (p_stDynamic,p_stObstacle);
		MTH3D_M_vNullVector (&stAdjustVector);

		MTH3D_M_vSubVector ( &stIncidentVector, p_stCurrentPosition, p_stPreviousPosition );
		xNorm = MTH3D_M_xNormVector ( &stIncidentVector );
		xDotProd = MTH3D_M_xDotProductVector ( &stIncidentVector, p_stNormal );
		MTH3D_M_vMulScalarVector ( &stVector, MTH_M_xNeg(xDotProd), p_stNormal );
		MTH3D_M_vAddVector ( &stBaseSlide, &stIncidentVector, &stVector);
		MTH3D_M_vAddVector ( &stBaseRebound, &stBaseSlide, &stVector);
		MTH3D_M_vMulScalarVector ( &stResultantVector, xSlide, &stBaseSlide );
		MTH3D_M_vMulScalarVector ( &stVector, xRebound, &stBaseRebound );
		MTH3D_M_vAddVector ( &stResultantVector, &stResultantVector, &stVector );
		if (!MEC_fn_bIsNullVector(&stIncidentVector))
			MTH3D_M_vMulScalarVector(&stNormalizeIncidentVector,MTH_M_xInv(xNorm),&stIncidentVector);

		if (bOnlyEdge)
		{
			xDotProd = MTH3D_M_xDotProductVector(p_stNormal,&stNormalizeIncidentVector);
			if (MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(-0.866f)))
			{
				POS_fn_vSetTranslationVector (hCurrentMatrix,p_stPreviousPosition);
				MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
				return;
			}
		}

		xRate = DNM_M_xObstacleGetRate (p_stObstacle);
		MEC_fn_vComputeAdjustVector (&stAdjustVector, p_stDynamic, lObstacle, g_a_stObstacle, lObstacleCounter);
		MTH3D_M_vAddVector (&stPosition, p_stCurrentPosition, &stAdjustVector);

		if (lZWaterValidity<10)
		{
			xZWater = MTH_M_xSub ( g_xZWater, MTH_M_xConstFloatToReal(1.2f) );
			if (MTH_M_bGreater(MTH3D_M_xGetZofVector(&stPosition),xZWater))
			{
				bWaterBlock = TRUE;
				if (!MEC_fn_bIsWater(p_stObstacle))
				{
					MTH3D_M_vSetVectorElements (&stVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
					xDotProd = MTH3D_M_xDotProductVector (DNM_M_p_stObstacleGetNorm(p_stObstacle),&stVector);
					MTH3D_M_vMulScalarVector (&stNormalPart, xDotProd, DNM_M_p_stObstacleGetNorm(p_stObstacle));
					MTH3D_M_vSubVector (&stVector, &stVector, &stNormalPart);
					xRealTmp = MTH3D_M_xNormVector (&stVector);
					if (MTH_M_bDifferentZero(xRealTmp))
					{
						xRealTmp = MTH_M_xInv(xRealTmp);
						xRealTmp = MTH_M_xMul ( MTH_M_xSqr(xRealTmp), MTH_M_xSub(xZWater,MTH3D_M_xGetZofVector(&stPosition)) );
						MTH3D_M_vMulScalarVector (&stVector, xRealTmp, &stVector);
					}
					else
						MTH3D_M_vSetVectorElements (&stVector, MTH_C_ZERO, MTH_C_ZERO, MTH_M_xSub(xZWater,MTH3D_M_xGetZofVector(&stPosition)));
				}
				else
					MTH3D_M_vSetVectorElements (&stVector, MTH_C_ZERO, MTH_C_ZERO, MTH_M_xSub(xZWater,MTH3D_M_xGetZofVector(&stPosition)));
				MTH3D_M_vAddVector (&stPosition, &stPosition, &stVector);
			}
		}

		if (MTH_M_bGreaterEqual (xRate, MTH_C_ZERO))
			xOneMinusRate = MTH_M_xSub (MTH_C_ONE,xRate);
		else
			xOneMinusRate = MTH_C_ZERO;
		MTH3D_M_vMulScalarVector (&stVector, xOneMinusRate,&stResultantVector);

		if (bWaterBlock || bWaterSurface)
		{
			xRealTmp = MTH3D_M_xNormVector (&stVector);
			MTH3D_M_vSetZofVector ( &stVector, MTH_C_ZERO );
			if (!MEC_fn_bIsNullVector(&stVector))
			{
				MTH3D_M_vNormalizeVector (&stVector,&stVector);
				MTH3D_M_vMulScalarVector (&stVector,xRealTmp,&stVector);
			}
			MTH3D_M_vSetZofVector ( &stResultantVector, MTH_C_ZERO );
		}
		MTH3D_M_vAddVector (&stExtremPosition, &stPosition, &stVector);

		MTH3D_M_vCopyVector (&stPosition, p_stPreviousPosition);
		MTH3D_M_vCopyVector (p_stCurrentPosition, &stExtremPosition);
		POS_fn_vSetTranslationVector (hCurrentMatrix,&stExtremPosition);
		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) POS_fn_vSetTranslationVector ( hAbsolutePreviousMatrix, p_stPreviousPosition );

		MTH3D_M_vCopyVector (&stNormalObstacle, DNM_M_p_stObstacleGetNorm(p_stObstacle));
		if (!bEdge && MEC_fn_bCollision(&lObstacle,g_a_stObstacle,p_stDynamic,hSupObj,hPreviousMatrix,hCurrentMatrix,FALSE))
		{
			for (lCounter=0; lCounter<lObstacle; lCounter++)
			{
				p_stTmpObstacle = g_a_stObstacle+lCounter;
				if (MEC_fn_bIsObstacleValid(p_stTmpObstacle) && !MEC_fn_bIsWater(p_stTmpObstacle))
				{
					MTH3D_M_vSubVector (&stVector, &stNormalObstacle, DNM_M_p_stObstacleGetNorm(p_stTmpObstacle));
					if (!MEC_fn_bIsNullVector(&stVector))
					{
						POS_fn_vSetTranslationVector (hCurrentMatrix,&stPosition);
						MTH3D_M_vCopyVector (p_stPreviousPosition, &stPosition);
					}
				}
			}
		}
		MEC_fn_vComputeSpeed (p_stDynamic,xDT);
		return;
	}
	else
	{
		DNM_M_vDynamicsSetStop (p_stDynamic,FALSE);
		p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
		if (lZWaterValidity<10)
		{
			xZWater = MTH_M_xSub ( g_xZWater, MTH_M_xConstFloatToReal(1.2f) );
			if (MTH_M_bGreater(MTH3D_M_xGetZofVector(p_stCurrentPosition),xZWater))
			{
				MTH3D_M_vSetVectorElements (&stVector, MTH_C_ZERO, MTH_C_ZERO, MTH_M_xSub(xZWater,MTH3D_M_xGetZofVector(p_stCurrentPosition)));
				MAT_fn_vTranslate (hCurrentMatrix,&stVector);
			}
		}
	}
}

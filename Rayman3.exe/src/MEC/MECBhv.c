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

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

#define MTH3D_M_vNormalizeVector(VectDest, VectA)                                  \
         {																		   \
			register MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA);         \
			MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                \
         }
#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )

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

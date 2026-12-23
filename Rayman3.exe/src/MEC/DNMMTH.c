#include "MEC.h"
#include "MTH.h"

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

void __cdecl MTH_fn_vVectorPlaneProjection (struct MTH3D_tdstVector_ *_p_stResult, struct MTH3D_tdstVector_ *_p_stSource, struct MTH3D_tdstVector_ *_p_stPlaneNorm, struct MTH3D_tdstVector_ *_p_stProjDirection)
{
	struct MTH3D_tdstVector_ a_stVector[1];
	struct MTH3D_tdstVector_ *p_stTmp = a_stVector;

	MTH_tdxReal xAlpha;
	MTH_tdxReal xDotProduct;

	if (_p_stProjDirection != _p_stPlaneNorm)
		xDotProduct = MTH3D_M_xDotProductVector(_p_stProjDirection, _p_stPlaneNorm);
	else
		xDotProduct = MTH_C_ONE;

	if (!MTH_M_bEqualZero(xDotProduct))
	{
		xAlpha = MTH_M_xNeg(MTH3D_M_xDotProductVector(_p_stSource, _p_stPlaneNorm));

		xAlpha = MTH_M_xDiv(xAlpha, xDotProduct);

		MTH3D_M_vCopyVector(p_stTmp, _p_stProjDirection);
		MTH3D_M_vMulScalarVector(p_stTmp, xAlpha, p_stTmp);

		if (_p_stResult != _p_stSource)
			MTH3D_M_vCopyVector(_p_stResult, _p_stSource);

		MTH3D_M_vAddVector(_p_stResult, _p_stResult, p_stTmp);
	}
}

struct MTH_stRotation * __cdecl MTH_p_stRotationComputeRotationWith2Vectors (struct MTH_stRotation *_p_stResult, struct MTH3D_tdstVector_ *_p_stSrcUnitVector, struct MTH3D_tdstVector_ *_p_stImaUnitVector)
{
	struct MTH3D_tdstVector_ *p_stAxis;
	MTH_tdxReal xCos;
	MTH_tdxReal xEpsilon = MTH_M_xConstFloatToReal(1.0e-5f);

	p_stAxis = MTH_M_p_stRotationGetAxis(_p_stResult);
	MTH3D_M_vCrossProductVectorWithoutBuffer(p_stAxis, _p_stSrcUnitVector, _p_stImaUnitVector);

	if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(p_stAxis), xEpsilon) &&
	    MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(p_stAxis), xEpsilon) &&
	    MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(p_stAxis), xEpsilon))
	{
		if (MTH_M_bEqualWithEpsilon(MTH3D_M_xGetXofVector(_p_stSrcUnitVector), MTH3D_M_xGetXofVector(_p_stImaUnitVector), xEpsilon) &&
		    MTH_M_bEqualWithEpsilon(MTH3D_M_xGetYofVector(_p_stSrcUnitVector), MTH3D_M_xGetYofVector(_p_stImaUnitVector), xEpsilon) &&
		    MTH_M_bEqualWithEpsilon(MTH3D_M_xGetZofVector(_p_stSrcUnitVector), MTH3D_M_xGetZofVector(_p_stImaUnitVector), xEpsilon))
			{ MTH_M_RotationSetNull(_p_stResult); }
		else
			MTH_M_xRotationSetAngle(_p_stResult, MTH_C_Pi);
	}
	else
	{
		MTH3D_M_vNormalizeVector(p_stAxis, p_stAxis);

		xCos = MTH3D_M_xDotProductVector(_p_stSrcUnitVector, _p_stImaUnitVector);
		if (MTH_M_bLessEqual(xCos, MTH_C_MinusONE))
			MTH_M_xRotationSetAngle(_p_stResult, MTH_C_Pi);
		else if (MTH_M_bGreaterEqual(xCos, MTH_C_ONE))
			{ MTH_M_RotationSetNull(_p_stResult); }
		else
			MTH_M_xRotationSetAngle(_p_stResult, MTH_M_xACos(xCos));
	}

	return _p_stResult;
}

struct MTH3D_tdstVector_ * __cdecl MTH_p_stRotationMulVector (struct MTH_stRotation *_p_stRotation, struct MTH3D_tdstVector_ *_p_stSource, struct MTH3D_tdstVector_ *_p_stResult)
{
	struct MTH3D_tdstVector_ stTmp0, stTmp1;
	struct MTH3D_tdstVector_ *p_stAxis;
	MTH_tdxReal xCos, xSin, xValue, xAngle;

	xAngle = MTH_M_xRotationGetAngle(_p_stRotation);
	xCos = MTH_M_xCos(xAngle);
	xSin = MTH_M_xSin(xAngle);
	p_stAxis = MTH_M_p_stRotationGetAxis(_p_stRotation);

	MTH3D_M_vCrossProductVector(&stTmp0, p_stAxis, _p_stSource);
	MTH3D_M_vMulScalarVector(&stTmp0, xSin, &stTmp0);

	xValue = MTH_M_xMul(MTH3D_M_xDotProductVector(p_stAxis, _p_stSource), MTH_M_xSub(MTH_C_ONE, xCos));
	MTH3D_M_vCopyVector(&stTmp1, p_stAxis);
	MTH3D_M_vMulScalarVector(&stTmp1, xValue, &stTmp1);

	if(_p_stSource != _p_stResult)
		MTH3D_M_vCopyVector(_p_stResult, _p_stSource);
	MTH3D_M_vMulScalarVector(_p_stResult, xCos, _p_stResult);

	MTH3D_M_vAddVector(_p_stResult, _p_stResult, &stTmp1);
	MTH3D_M_vAddVector(_p_stResult, _p_stResult, &stTmp0);

	return _p_stResult;
}

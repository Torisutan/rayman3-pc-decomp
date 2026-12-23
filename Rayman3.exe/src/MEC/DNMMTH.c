#include "MEC.h"
#include "MTH.h"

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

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

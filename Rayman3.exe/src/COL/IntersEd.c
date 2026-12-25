#include "COL.h"

#include "MTH.h"

#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

ACP_tdxBool INT_fn_bFastRejectIntersectSemiaxeWithSphere(struct MTH3D_tdstVector_ *p_stVertex1, struct MTH3D_tdstVector_ *p_stVect12, struct MTH3D_tdstVector_ *p_stSphereCenter, MTH_tdxReal xSphereRadius)
{
	struct MTH3D_tdstVector_ stVertex2;
	MTH_tdxReal xMin, xMax;

	MTH3D_M_vAddVector(&stVertex2, p_stVertex1, p_stVect12);

	if (MTH_M_bGreaterZero(p_stVect12->xX))
	{
		xMin = p_stVertex1->xX;
		xMax = MTH_M_xAdd(p_stSphereCenter->xX, xSphereRadius);
	}
	else
	{
		xMin = p_stSphereCenter->xX - xSphereRadius;
		xMax = p_stVertex1->xX;
	}
	if (xMax < xMin)
		return FALSE;

	if (MTH_M_bGreaterZero(p_stVect12->xY))
	{
		xMin = p_stVertex1->xY;
		xMax = MTH_M_xAdd(p_stSphereCenter->xY, xSphereRadius);
	}
	else
	{
		xMin = p_stSphereCenter->xY - xSphereRadius;
		xMax = p_stVertex1->xY;
	}
	if (xMax < xMin)
		return FALSE;

	if (MTH_M_bGreaterZero(p_stVect12->xZ))
	{
		xMin = p_stVertex1->xZ;
		xMax = MTH_M_xAdd(p_stSphereCenter->xZ, xSphereRadius);
	}
	else
	{
		xMin = p_stSphereCenter->xZ - xSphereRadius;
		xMax = p_stVertex1->xZ;
	}
	if (xMax < xMin)
		return FALSE;

	return TRUE;
}

ACP_tdxBool INT_fn_bIntersectSemiAxeWithSphere(struct MTH3D_tdstVector_ *p_stVertex1, struct MTH3D_tdstVector_ *p_stVect12, struct MTH3D_tdstVector_ *p_stSphereCenter, MTH_tdxReal xSphereRadius, ACP_tdxBool *p_bBack, MTH_tdxReal *p_xT, struct MTH3D_tdstVector_ *p_stHit, struct MTH3D_tdstVector_ *p_stNormal)
{
	struct MTH3D_tdstVector_ stVectS1;
	MTH_tdxReal xA, xB, xC, xT1, xT2, xInvR;

	if (!INT_fn_bFastRejectIntersectSemiaxeWithSphere(p_stVertex1, p_stVect12, p_stSphereCenter, xSphereRadius))
		return FALSE;

	MTH3D_M_vSubVector(&stVectS1, p_stVertex1, p_stSphereCenter);
	xA = MTH3D_M_xSqrVector(p_stVect12);
	xB = MTH3D_M_xDotProductVector(p_stVect12, &stVectS1);
	xB = MTH_M_xAdd(xB, xB);
	xC = MTH_M_xSub(MTH3D_M_xSqrVector(&stVectS1), MTH_M_xSqr(xSphereRadius));

	switch (INT_fn_xTrinomeResolution(xA, xB, xC, &xT1, &xT2))
	{
		case 2:
			*p_xT = MTH_M_xMin(xT1, xT2);
			if (0.0f <= *p_xT)
			{
				*p_bBack = FALSE;
				MTH3D_M_vMulAddVector(p_stHit, *p_xT, p_stVect12, p_stVertex1);
				MTH3D_M_vSubVector(p_stNormal, p_stHit, p_stSphereCenter);
				xInvR = MTH_M_xInv(xSphereRadius);
				MTH3D_M_vMulScalarVector(p_stNormal, xInvR, p_stNormal);
				return TRUE;
			}
			*p_xT = MTH_M_xMax(xT1, xT2);
			if (0.0f <= *p_xT)
			{
				*p_bBack = TRUE;
				MTH3D_M_vMulAddVector(p_stHit, *p_xT, p_stVect12, p_stVertex1);
				MTH3D_M_vSubVector(p_stNormal, p_stHit, p_stSphereCenter);
				xInvR = MTH_M_xInv(xSphereRadius);
				MTH3D_M_vMulScalarVector(p_stNormal, xInvR, p_stNormal);
				return TRUE;
			}
			break;
		case 1:
			if (0.0f <= xT1)
			{
				*p_bBack = TRUE;
				*p_xT = xT1;
				MTH3D_M_vMulAddVector(p_stHit, *p_xT, p_stVect12, p_stVertex1);
				MTH3D_M_vSubVector(p_stNormal, p_stHit, p_stSphereCenter);
				xInvR = MTH_M_xInv(xSphereRadius);
				MTH3D_M_vMulScalarVector(p_stNormal, xInvR, p_stNormal);
				return TRUE;
			}
			break;
	}
	return FALSE;
}

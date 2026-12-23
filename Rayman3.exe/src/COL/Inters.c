#include <stddef.h>
#include <math.h>
#include "MTH.h"
#include "AI.h"
#include "MAT.h"
#include "acp_base.h"
#include "COL.h"
#include "IPT.h"
#include "MEC.h"
#include "GAM.h"

__inline float MTH_xSqrtNoHazard(float _x)
{
    return (float)sqrt((double)(_x));
}

__inline float MTH_xDot3R(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2)
{
    float _r;
    _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2;
    return _r;
}

__inline float MTH_xDot3MinusMul(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2, float _a, float _b)
{
    float _r;
    _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2 - _a * _b;
    return _r;
}

__inline unsigned char INT_fn_bInYZRange(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (p_stPoint->xY < p_stMinPoint->xY)
        return 0;
    if (p_stPoint->xY > p_stMaxPoint->xY)
        return 0;
    if (p_stPoint->xZ < p_stMinPoint->xZ)
        return 0;
    if (p_stPoint->xZ > p_stMaxPoint->xZ)
        return 0;
    return 1;
}

__inline unsigned char INT_fn_bInXZRange(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (p_stPoint->xX < p_stMinPoint->xX)
        return 0;
    if (p_stPoint->xX > p_stMaxPoint->xX)
        return 0;
    if (p_stPoint->xZ < p_stMinPoint->xZ)
        return 0;
    if (p_stPoint->xZ > p_stMaxPoint->xZ)
        return 0;
    return 1;
}

__inline unsigned char INT_fn_bInXYRange(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (p_stPoint->xX < p_stMinPoint->xX)
        return 0;
    if (p_stPoint->xX > p_stMaxPoint->xX)
        return 0;
    if (p_stPoint->xY < p_stMinPoint->xY)
        return 0;
    if (p_stPoint->xY > p_stMaxPoint->xY)
        return 0;
    return 1;
}

ACP_tdxBool INT_fn_bIntersectSphereWithSphere(struct MTH3D_tdstVector_* p_stCenter1, float xRadius1, struct MTH3D_tdstVector_* p_stCenter2, float xRadius2)
{
    float xDX; float xDY; float xDZ; float xDist;
    xDX = p_stCenter1->xX - p_stCenter2->xX; xDY = p_stCenter1->xY - p_stCenter2->xY; xDZ = p_stCenter1->xZ - p_stCenter2->xZ; MTH_SQR3_TO(xDist, xDX, xDY, xDZ); return xDist <= (xRadius1 + xRadius2) * (xRadius1 + xRadius2);
}

unsigned int INT_fn_ulGetPositionPointWithBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    unsigned int ulOutCode;

    ulOutCode = 0;
    if (MTH3D_M_xGetXofVector(p_stPoint) < MTH3D_M_xGetXofVector(p_stMinPoint))
        ulOutCode |= 1;
    else if (MTH3D_M_xGetXofVector(p_stPoint) > MTH3D_M_xGetXofVector(p_stMaxPoint))
        ulOutCode |= 2;
    if (MTH3D_M_xGetYofVector(p_stPoint) < MTH3D_M_xGetYofVector(p_stMinPoint))
        ulOutCode |= 4;
    else if (MTH3D_M_xGetYofVector(p_stPoint) > MTH3D_M_xGetYofVector(p_stMaxPoint))
        ulOutCode |= 8;
    if (MTH3D_M_xGetZofVector(p_stPoint) < MTH3D_M_xGetZofVector(p_stMinPoint))
        ulOutCode |= 16;
    else if (MTH3D_M_xGetZofVector(p_stPoint) > MTH3D_M_xGetZofVector(p_stMaxPoint))
        ulOutCode |= 32;
    return ulOutCode;
}

ACP_tdxBool INT_fn_bGetInclusionPointInBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint)
{
    if (MTH3D_M_xGetXofVector(p_stPoint) < MTH3D_M_xGetXofVector(p_stMinPoint))
        return 0;
    if (MTH3D_M_xGetXofVector(p_stPoint) > MTH3D_M_xGetXofVector(p_stMaxPoint))
        return 0;
    if (MTH3D_M_xGetYofVector(p_stPoint) < MTH3D_M_xGetYofVector(p_stMinPoint))
        return 0;
    if (MTH3D_M_xGetYofVector(p_stPoint) > MTH3D_M_xGetYofVector(p_stMaxPoint))
        return 0;
    if (MTH3D_M_xGetZofVector(p_stPoint) < MTH3D_M_xGetZofVector(p_stMinPoint))
        return 0;
    if (MTH3D_M_xGetZofVector(p_stPoint) > MTH3D_M_xGetZofVector(p_stMaxPoint))
        return 0;
    return 1;
}

ACP_tdxBool
INT_fn_bDetectIntersectSegmentWithBox(struct MTH3D_tdstVector_ *p_stVertex1,
                                      struct MTH3D_tdstVector_ *p_stVect12,
                                      struct MTH3D_tdstVector_ *p_stMinPoint,
                                      struct MTH3D_tdstVector_ *p_stMaxPoint,
                                      MTH_tdxReal      *_p_xT)
{
    unsigned long      ulVertex1Test;
    unsigned long      ulVertex2Test;
    unsigned long      ulExploredPlan;
    MTH_tdxReal        xT;
    MTH_tdxReal       *p_xT;
    struct MTH3D_tdstVector_   stVertex2;
    ACP_tdxBool        bResult;
    ACP_tdxBool        bWithxT;

    if (_p_xT == NULL) {
        bWithxT = FALSE;
        p_xT    = &xT;
    } else {
        p_xT    = _p_xT;
        bWithxT = TRUE;
    }

    ulVertex1Test = INT_fn_ulGetPositionPointWithBox(p_stVertex1, p_stMinPoint, p_stMaxPoint);
    if (ulVertex1Test == COL_C_ulNullMask) {
        *p_xT = MTH_C_ZERO;
        return TRUE;
    }

    MTH3D_M_vAddVector(&stVertex2, p_stVertex1, p_stVect12);

    ulVertex2Test = INT_fn_ulGetPositionPointWithBox(&stVertex2, p_stMinPoint, p_stMaxPoint);
    if (ulVertex2Test == COL_C_ulNullMask) {
        *p_xT = 1;
        return TRUE;
    }

    if (ulVertex1Test & ulVertex2Test) {

        return FALSE;
    }

    ulExploredPlan = ulVertex1Test | ulVertex2Test;

    if (!(ulExploredPlan & (COL_C_ulXMinMask | COL_C_ulXMaxMask | COL_C_ulYMinMask | COL_C_ulYMaxMask))) {
        if (!bWithxT) return TRUE;
        if (ulVertex1Test & COL_C_ulZMinMask)
            *p_xT = MTH_M_xSub(p_stMinPoint->xZ, p_stVertex1->xZ);
        else
            *p_xT = MTH_M_xSub(p_stMaxPoint->xZ, p_stVertex1->xZ);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xZ);
        return TRUE;
    }
    if (!(ulExploredPlan & (COL_C_ulXMinMask | COL_C_ulXMaxMask | COL_C_ulZMinMask | COL_C_ulZMaxMask))) {
        if (!bWithxT) return TRUE;
        if (ulVertex1Test & COL_C_ulYMinMask)
            *p_xT = MTH_M_xSub(p_stMinPoint->xY, p_stVertex1->xY);
        else
            *p_xT = MTH_M_xSub(p_stMaxPoint->xY, p_stVertex1->xY);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xY);
        return TRUE;
    }
    if (!(ulExploredPlan & (COL_C_ulZMinMask | COL_C_ulZMaxMask | COL_C_ulYMinMask | COL_C_ulYMaxMask))) {
        if (!bWithxT) return TRUE;
        if (ulVertex1Test & COL_C_ulXMinMask)
            *p_xT = MTH_M_xSub(p_stMinPoint->xX, p_stVertex1->xX);
        else
            *p_xT = MTH_M_xSub(p_stMaxPoint->xX, p_stVertex1->xX);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xX);
        return TRUE;
    }

    ulExploredPlan = ulVertex1Test;

    if (ulExploredPlan & COL_C_ulXMinMask) {
        *p_xT = MTH_M_xSub(p_stMinPoint->xX, p_stVertex1->xX);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xX);
        if ((bResult = ucPlaneCrossingdetect(p_stVertex1, p_stVect12, p_stMinPoint, p_stMaxPoint, *p_xT, 'X')) < 2)
            return bResult;
    }
    if (ulExploredPlan & COL_C_ulXMaxMask) {
        *p_xT = MTH_M_xSub(p_stMaxPoint->xX, p_stVertex1->xX);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xX);
        if ((bResult = ucPlaneCrossingdetect(p_stVertex1, p_stVect12, p_stMinPoint, p_stMaxPoint, *p_xT, 'X')) < 2)
            return bResult;
    }
    if (ulExploredPlan & COL_C_ulYMinMask) {
        *p_xT = MTH_M_xSub(p_stMinPoint->xY, p_stVertex1->xY);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xY);
        if ((bResult = ucPlaneCrossingdetect(p_stVertex1, p_stVect12, p_stMinPoint, p_stMaxPoint, *p_xT, 'Y')) < 2)
            return bResult;
    }
    if (ulExploredPlan & COL_C_ulYMaxMask) {
        *p_xT = MTH_M_xSub(p_stMaxPoint->xY, p_stVertex1->xY);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xY);
        if ((bResult = ucPlaneCrossingdetect(p_stVertex1, p_stVect12, p_stMinPoint, p_stMaxPoint, *p_xT, 'Y')) < 2)
            return bResult;
    }
    if (ulExploredPlan & COL_C_ulZMinMask) {
        *p_xT = MTH_M_xSub(p_stMinPoint->xZ, p_stVertex1->xZ);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xZ);
        if ((bResult = ucPlaneCrossingdetect(p_stVertex1, p_stVect12, p_stMinPoint, p_stMaxPoint, *p_xT, 'Z')) < 2)
            return bResult;
    }
    if (ulExploredPlan & COL_C_ulZMaxMask) {
        *p_xT = MTH_M_xSub(p_stMaxPoint->xZ, p_stVertex1->xZ);
        *p_xT = MTH_M_xDiv(*p_xT, p_stVect12->xZ);
        if ((bResult = ucPlaneCrossingdetect(p_stVertex1, p_stVect12, p_stMinPoint, p_stMaxPoint, *p_xT, 'Z')) < 2)
            return bResult;
    }
    return FALSE;
}

ACP_tdxBool INT_fn_bGetPointInTriangle ( struct MTH3D_tdstVector_ *p_stPoint,
                                         struct MTH3D_tdstVector_ *p_stVertex0,
                                         struct MTH3D_tdstVector_ *p_stVertex1,
                                         struct MTH3D_tdstVector_ *p_stVertex2,
                                         struct MTH3D_tdstVector_ *p_stNormal )
{
	struct MTH3D_tdstVector_ stVectP0;
	struct MTH3D_tdstVector_ stVectP1;
	struct MTH3D_tdstVector_ stVectP2;
	MTH_tdxReal xDet;

	MTH3D_M_vSubVector ( &stVectP0, p_stVertex0, p_stPoint );
	MTH3D_M_vSubVector ( &stVectP1, p_stVertex1, p_stPoint );
	MTH3D_M_vSubVector ( &stVectP2, p_stVertex2, p_stPoint );

	if ( MTH_M_xAbs ( p_stNormal->xZ ) >= MTH_C_InvSqrt3 )
	{
		xDet = MTH3D_M_xDetXYVector ( &stVectP0, &stVectP1 );
		if ( FUT_M_bSameSign ( xDet, p_stNormal->xZ ) )
		{
			xDet = MTH3D_M_xDetXYVector ( &stVectP1, &stVectP2 );
			if ( FUT_M_bSameSign ( xDet, p_stNormal->xZ ) )
			{
				xDet = MTH3D_M_xDetXYVector ( &stVectP2, &stVectP0 );
				return FUT_M_bSameSign ( xDet, p_stNormal->xZ );
			}
			else
			{
				return FALSE;
			}
		}
		else
		{
			return FALSE;
		}
	}
	else if ( MTH_M_xAbs ( p_stNormal->xX ) >= MTH_C_InvSqrt3 )
	{
		xDet = MTH3D_M_xDetYZVector ( &stVectP0, &stVectP1 );
		if ( FUT_M_bSameSign ( xDet, p_stNormal->xX ) )
		{
			xDet = MTH3D_M_xDetYZVector ( &stVectP1, &stVectP2 );
			if ( FUT_M_bSameSign ( xDet, p_stNormal->xX ) )
			{
				xDet = MTH3D_M_xDetYZVector ( &stVectP2, &stVectP0 );
				return FUT_M_bSameSign ( xDet, p_stNormal->xX );
			}
			else
			{
				return FALSE;
			}
		}
		else
		{
			return FALSE;
		}
	}
	else
	{
		xDet = MTH3D_M_xDetZXVector ( &stVectP0, &stVectP1 );
		if ( FUT_M_bSameSign ( xDet, p_stNormal->xY ) )
		{
			xDet = MTH3D_M_xDetZXVector ( &stVectP1, &stVectP2 );
			if ( FUT_M_bSameSign ( xDet, p_stNormal->xY ) )
			{
				xDet = MTH3D_M_xDetZXVector ( &stVectP2, &stVectP0 );
				return FUT_M_bSameSign ( xDet, p_stNormal->xY );
			}
			else
			{
				return FALSE;
			}
		}
		else
		{
			return FALSE;
		}
	}
}

ACP_tdxBool
INT_fn_bFastRejectIntersectSegmentWithTriangle(struct MTH3D_tdstVector_ *p_stVertexA,
                                               struct MTH3D_tdstVector_ *p_stVectAB,
                                               struct MTH3D_tdstVector_ *p_stVertex1,
                                               struct MTH3D_tdstVector_ *p_stVertex2,
                                               struct MTH3D_tdstVector_ *p_stVertex3)
{
    MTH_tdxReal      xMin;
    MTH_tdxReal      xMax;
    struct MTH3D_tdstVector_ stVertexB;
    ACP_tdxBool      bGreaterZero;

    MTH3D_M_vAddVector(&stVertexB, p_stVertexA, p_stVectAB);

    bGreaterZero = MTH_M_bGreaterZero(p_stVectAB->xX);
    xMin = bGreaterZero ? p_stVertexA->xX : stVertexB.xX;
    xMax = FUT_M_xMaxValue3(p_stVertex1->xX, p_stVertex2->xX, p_stVertex3->xX);
    if (MTH_M_bLess(xMax, xMin)) return FALSE;
    xMax = bGreaterZero ? stVertexB.xX : p_stVertexA->xX;
    xMin = FUT_M_xMinValue3(p_stVertex1->xX, p_stVertex2->xX, p_stVertex3->xX);
    if (MTH_M_bLess(xMax, xMin)) return FALSE;

    bGreaterZero = MTH_M_bGreaterZero(p_stVectAB->xY);
    xMin = bGreaterZero ? p_stVertexA->xY : stVertexB.xY;
    xMax = FUT_M_xMaxValue3(p_stVertex1->xY, p_stVertex2->xY, p_stVertex3->xY);
    if (MTH_M_bLess(xMax, xMin)) return FALSE;
    xMax = bGreaterZero ? stVertexB.xY : p_stVertexA->xY;
    xMin = FUT_M_xMinValue3(p_stVertex1->xY, p_stVertex2->xY, p_stVertex3->xY);
    if (MTH_M_bLess(xMax, xMin)) return FALSE;

    bGreaterZero = MTH_M_bGreaterZero(p_stVectAB->xZ);
    xMin = bGreaterZero ? p_stVertexA->xZ : stVertexB.xZ;
    xMax = FUT_M_xMaxValue3(p_stVertex1->xZ, p_stVertex2->xZ, p_stVertex3->xZ);
    if (MTH_M_bLess(xMax, xMin)) return FALSE;
    xMax = bGreaterZero ? stVertexB.xZ : p_stVertexA->xZ;
    xMin = FUT_M_xMinValue3(p_stVertex1->xZ, p_stVertex2->xZ, p_stVertex3->xZ);
    if (MTH_M_bLess(xMax, xMin)) return FALSE;

    return TRUE;
}

ACP_tdxBool INT_fn_bGetInclusionPointInSphere(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius)
{
    float xDx, xDy, xDz, xSqrNorm;
    xDx = p_stPoint->xX - p_stSphereCenter->xX; xDy = p_stPoint->xY - p_stSphereCenter->xY; xDz = p_stPoint->xZ - p_stSphereCenter->xZ; MTH_SQR3_TO(xSqrNorm, xDx, xDy, xDz); return (xSqrNorm <= xSphereRadius * xSphereRadius);
}

ACP_tdxBool
INT_fn_bFastRejectIntersectSegmentWithSphere(struct MTH3D_tdstVector_ *p_stVertex1,
                                             struct MTH3D_tdstVector_ *p_stVect12,
                                             struct MTH3D_tdstVector_ *p_stSphereCenter,
                                             MTH_tdxReal       xSphereRadius)
{
    struct MTH3D_tdstVector_ stM;
    struct MTH3D_tdstVector_ stMP;
    MTH_tdxReal      xNegSphereRadius;

    MTH3D_M_vSubVector(&stM, p_stVertex1, p_stSphereCenter);
    MTH3D_M_vAddVector(&stMP, &stM, p_stVect12);
    xNegSphereRadius = MTH_M_xNeg(xSphereRadius);

    if (MTH_M_bGreaterZero(p_stVect12->xX))
    {
        if (MTH_M_bGreater(stM.xX, xSphereRadius))    return FALSE;
        if (MTH_M_bLess(stMP.xX, xNegSphereRadius))   return FALSE;
    }
    else
    {
        if (MTH_M_bLess(stM.xX, xNegSphereRadius))    return FALSE;
        if (MTH_M_bGreater(stMP.xX, xSphereRadius))   return FALSE;
    }

    if (MTH_M_bGreaterZero(p_stVect12->xY))
    {
        if (MTH_M_bGreater(stM.xY, xSphereRadius))    return FALSE;
        if (MTH_M_bLess(stMP.xY, xNegSphereRadius))   return FALSE;
    }
    else
    {
        if (MTH_M_bLess(stM.xY, xNegSphereRadius))    return FALSE;
        if (MTH_M_bGreater(stMP.xY, xSphereRadius))   return FALSE;
    }

    if (MTH_M_bGreaterZero(p_stVect12->xZ))
    {
        if (MTH_M_bGreater(stM.xZ, xSphereRadius))    return FALSE;
        if (MTH_M_bLess(stMP.xZ, xNegSphereRadius))   return FALSE;
    }
    else
    {
        if (MTH_M_bLess(stM.xZ, xNegSphereRadius))    return FALSE;
        if (MTH_M_bGreater(stMP.xZ, xSphereRadius))   return FALSE;
    }

    return TRUE;
}

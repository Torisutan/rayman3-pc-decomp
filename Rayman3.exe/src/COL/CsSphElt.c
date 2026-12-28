#include <stddef.h>
#include <math.h>
#include "MTH.h"
#include "AI.h"
#include "COL.h"
#include "MAT.h"
#include "GEO.h"
#include "GMT.h"
#include "POS.h"

#define min(a,b)            (((a) < (b)) ? (a) : (b))

#define COL_M_vSetBitOfLong( lValue, lBitNumber )		(lValue) |= ( 1 << (lBitNumber) )
#define COL_M_bIsSetBitOfLong( lValue, lBitNumber )		( (lValue) & ( 1 << (lBitNumber) ) )

static float COL_g_xEdgeCoeffForNewComputations;
struct MTH3D_tdstVector_* COL_g_p_stEdgeNormalForNewComputations;

#define COL_M_vUseEnlargeSphere(_p_stGV)                         \
    if (!(_p_stGV)->bUseEnlargeSphere)                           \
    {                                                            \
        float _xRadius;                                          \
        volatile int _stCenter[3];                               \
        _xRadius = (_p_stGV)->xDynamicRadius;                    \
        (_p_stGV)->xDynamicRadius = (_p_stGV)->xSwapRadius;      \
        (_p_stGV)->xSwapRadius = _xRadius;                       \
        _stCenter[0] = *(int*)&(_p_stGV)->stDinST0Point.xX; \
        _stCenter[1] = *(int*)&(_p_stGV)->stDinST0Point.xY; \
        _stCenter[2] = *(int*)&(_p_stGV)->stDinST0Point.xZ; \
        *(int*)&(_p_stGV)->stDinST0Point.xX = *(int*)&(_p_stGV)->stSwapDinST0Point.xX; \
        *(int*)&(_p_stGV)->stDinST0Point.xY = *(int*)&(_p_stGV)->stSwapDinST0Point.xY; \
        *(int*)&(_p_stGV)->stDinST0Point.xZ = *(int*)&(_p_stGV)->stSwapDinST0Point.xZ; \
        *(int*)&(_p_stGV)->stSwapDinST0Point.xX = _stCenter[0]; \
        *(int*)&(_p_stGV)->stSwapDinST0Point.xY = _stCenter[1]; \
        *(int*)&(_p_stGV)->stSwapDinST0Point.xZ = _stCenter[2]; \
        (_p_stGV)->bUseEnlargeSphere = 1;                        \
    }

ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( struct COL_tdstGVForCollision_ *p_stGV , int *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( struct COL_tdstGVForCollision_ *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox(struct COL_tdstGVForCollision_ * p_stGV);

__inline float MTH_M_xSqrNorm(float _xX, float _xY, float _xZ)
{
    float _xResult;
    _xResult = _xX * _xX + _xY * _xY + _xZ * _xZ;
    return _xResult;
}

__inline void COL_fn_vUseRealSphere(struct COL_tdstGVForCollision_* p_stGV)
{
    if (p_stGV->bUseEnlargeSphere)
    {
        float xRadius;
        struct MTH3D_tdstVector_ stCenter;
        xRadius = p_stGV->xDynamicRadius;
        p_stGV->xDynamicRadius = p_stGV->xSwapRadius;
        p_stGV->xSwapRadius = xRadius;
        MTH3D_M_vCopyVector(&stCenter, &p_stGV->stDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stDinST0Point, &p_stGV->stSwapDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stSwapDinST0Point, &stCenter);
        p_stGV->bUseEnlargeSphere = 0;
    }
}

void COL_fn_vEnlargeSphereIfNecessary (struct COL_tdstGVForCollision_ * p_stGV)
{

    MTH_tdxReal xSqrDistance;
    MTH_tdxReal xDistance;
    MTH_tdxReal xNewRadius;
    struct MTH3D_tdstVector_ stDeplacement;

	p_stGV->xSwapRadius = p_stGV->xDynamicRadius;
	MTH3D_M_vCopyVector (&p_stGV->stSwapDinST0Point, &p_stGV->stDinST0Point);

    xSqrDistance = MTH3D_M_xSqrVector (&p_stGV->stDinST01Vector);

	if (MTH_M_bLess(xSqrDistance, MTH_M_xConstFloatToReal(0.001f)))
	{
		p_stGV->bUseEnlargeSphere = FALSE;
		return;
    }

    xDistance  = MTH_M_xSqrt (xSqrDistance);

	xNewRadius = MTH_M_xDiv ( MTH_M_xAdd(xDistance, MTH_M_xMul(p_stGV->xDynamicRadius, MTH_C_2)), MTH_C_2 );

	MTH3D_M_vMulScalarVector (&stDeplacement , MTH_M_xConstFloatToReal(0.5f) , &p_stGV->stDinST01Vector);
	MTH3D_M_vAddVector (&p_stGV->stDinST0Point , &p_stGV->stDinST0Point , &stDeplacement);

    p_stGV->xDynamicRadius = xNewRadius;

	p_stGV->bUseEnlargeSphere=TRUE;
}

void __cdecl COL_fn_vUseInitialSphere(struct COL_tdstGVForCollision_ *p_stGV)
{
    MTH_tdxReal      xTmpRadius;
    struct MTH3D_tdstVector_ stTmpVector;

    if (p_stGV->bUseEnlargeSphere)
    {
        xTmpRadius          = p_stGV->xDynamicRadius;
        p_stGV->xDynamicRadius = p_stGV->xSwapRadius;
        p_stGV->xSwapRadius = xTmpRadius;

        MTH3D_M_vCopyVector(&stTmpVector, &p_stGV->stDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stDinST0Point, &p_stGV->stSwapDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stSwapDinST0Point, &stTmpVector);

        p_stGV->bUseEnlargeSphere = FALSE;
    }
}

void __cdecl COL_fn_vUseEnlargeSphere(struct COL_tdstGVForCollision_ *p_stGV)
{
    MTH_tdxReal      xTmpRadius;
    struct MTH3D_tdstVector_ stTmpVector;

    if (!p_stGV->bUseEnlargeSphere)
    {
        xTmpRadius          = p_stGV->xDynamicRadius;
        p_stGV->xDynamicRadius = p_stGV->xSwapRadius;
        p_stGV->xSwapRadius = xTmpRadius;

        MTH3D_M_vCopyVector(&stTmpVector, &p_stGV->stDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stDinST0Point, &p_stGV->stSwapDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stSwapDinST0Point, &stTmpVector);

        p_stGV->bUseEnlargeSphere = TRUE;
    }
}

void COL_fn_vCollideStaticSphereWithStaticEdge(struct COL_tdstGVForCollision_ *p_stGV,
                                          struct MTH3D_tdstVector_       *p_stNormal)
{
    COL_fn_vUseEnlargeSphere(p_stGV);

    if (MTH3D_M_bIsNullVector(&p_stGV->stEdgeVector))
        return;

    if (INT_fn_bDetectIntersectSegmentWithSphere(p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                 &p_stGV->stDinST0Point, p_stGV->xDynamicRadius))
    {
        struct MTH3D_tdstVector_ stMovementVector;

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

        COL_fn_vUseInitialSphere(p_stGV);

        if (INT_fn_bDetectIntersectSegmentWithSphere(p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                     &p_stGV->stDinST1Point, p_stGV->xDynamicRadius))
        {

            struct MTH3D_tdstVector_ stVertex1ToCenter;
            struct MTH3D_tdstVector_ stNormalizedDistance;
            MTH_tdxReal      xDotProduct;
            struct MTH3D_tdstVector_ stTempHit;
            struct MTH3D_tdstVector_ stTempNormal;
            struct MTH3D_tdstVector_ stTempDistance;
            struct MTH3D_tdstVector_ stEndPosition;
            ACP_tdxIndex     xEdgeEntity;

            MTH3D_M_vSubVector(&stVertex1ToCenter, &p_stGV->stDinST0Point, p_stGV->p_stVertex1);
            xDotProduct = MTH3D_M_xDotProductVector(&stVertex1ToCenter, &p_stGV->stEdgeVector);
            xDotProduct = MTH_M_xDiv(xDotProduct, MTH3D_M_xSqrVector(&p_stGV->stEdgeVector));

            if (MTH_M_bLess(xDotProduct, MTH_M_xConstFloatToReal(0.002f)))
                xDotProduct = MTH_M_xConstFloatToReal(0.002f);
            else if (MTH_M_bGreater(xDotProduct, MTH_M_xConstFloatToReal(0.998f)))
                xDotProduct = MTH_M_xConstFloatToReal(0.998f);

            MTH3D_M_vMulAddVector(&stTempHit, xDotProduct, &p_stGV->stEdgeVector, p_stGV->p_stVertex1);

            MTH3D_M_vSubVector(&stTempDistance, &p_stGV->stDinST0Point, &stTempHit);
            MTH3D_M_vNormalizeVector(&stNormalizedDistance, &stTempDistance);
            if (COL_g_p_stEdgeNormalForNewComputations->xZ > 0.7)
            {
                if (MTH_M_bLess(MTH3D_M_xDotProductVector(&stNormalizedDistance, p_stNormal), COL_g_xEdgeCoeffForNewComputations))
                    POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);
                else
                    POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stNormalizedDistance);
            }
            else
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);
            POS_fn_vMulMatrixVector(&stTempDistance, p_stGV->p_stStaticGeomObjMatrix, &stTempDistance);

            xDotProduct = MTH_M_xSub(MTH_M_xMul(p_stGV->xDynamicRadius, p_stGV->xStaticScale),
                                     MTH3D_M_xDotProductVector(&stTempDistance, &stTempNormal));
            MTH3D_M_vMulScalarVector(&stTempDistance, xDotProduct, &stTempNormal);

            if (MTH_M_bGreaterEqual(MTH3D_M_xGetZofVector(p_stGV->p_stVertex2),
                                    MTH3D_M_xGetZofVector(&stTempHit)))
                xEdgeEntity = COL_C_xHighEdgeEntity;
            else
                xEdgeEntity = COL_C_xLowEdgeEntity;

            POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stTempHit);
            POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
            POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(MTH_C_MinusONE, &stTempDistance, &stTempHit, &stTempNormal,
                                              p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                              COL_C_xSphereEntity, xEdgeEntity,
                                              p_stGV->p_vParameter1, p_stGV->sParameter2,
                                              &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
        }
        else
        {

            MTH_tdxReal      xT;
            struct MTH3D_tdstVector_ stTempVector;
            struct MTH3D_tdstVector_ stHit;
            struct MTH3D_tdstVector_ stNormal;
            struct MTH3D_tdstVector_ stTempHit;
            struct MTH3D_tdstVector_ stTempDistance;
            struct MTH3D_tdstVector_ stTempNormal;
            struct MTH3D_tdstVector_ stEndPosition;
            ACP_tdxIndex     xEdgeEntity;

            if (INT_fn_bIntersectSegmentWithCylinder(&p_stGV->stDinST1Point, &stMovementVector,
                                                     p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                     p_stGV->xDynamicRadius, &xT, &stHit, &stNormal))
            {

                if (MTH_M_bGreaterEqual(MTH3D_M_xGetZofVector(p_stGV->p_stVertex2),
                                        MTH3D_M_xGetZofVector(&stNormal)))
                    xEdgeEntity = COL_C_xHighEdgeEntity;
                else
                    xEdgeEntity = COL_C_xLowEdgeEntity;

                POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stNormal);

                MTH3D_M_vSubVector(&stTempVector, &stHit, &stNormal);
                MTH3D_M_vDivScalarVector(&stTempVector, &stTempVector, p_stGV->xDynamicRadius);

                if (COL_g_p_stEdgeNormalForNewComputations->xZ > 0.7)
            {
                if (MTH_M_bLess(MTH3D_M_xDotProductVector(&stTempVector, p_stNormal), COL_g_xEdgeCoeffForNewComputations))
                    POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);
                else
                    POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stTempVector);
            }
            else
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);

                MTH3D_M_vNullVector(&stTempDistance);

                POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
                POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

                COL_fn_vAddInStaticCollisionTable(xT, &stTempDistance, &stTempHit, &stTempNormal,
                                                  p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                  COL_C_xSphereEntity, xEdgeEntity,
                                                  p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                  &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
            }
        }
    }
}

ACP_tdxBool COL_fn_bCollideStaticSphereWithStaticIndexedTriangle(struct COL_tdstGVForCollision_ *p_stGV,
                                                     ACP_tdxBool bFaceMapInsteadOfIndexedTriangle)
{
    struct MTH3D_tdstVector_ *p_stVertex1;
    struct MTH3D_tdstVector_ *p_stVertex2;
    struct MTH3D_tdstVector_ *p_stVertex3;
    struct MTH3D_tdstVector_ *p_stNormal;
    MTH_tdxReal       xDPlan;
    struct MTH3D_tdstVector_  stTempNormal;
    struct MTH3D_tdstVector_  stSegmentStartPoint;
    struct MTH3D_tdstVector_  stSegmentVector;

    p_stVertex1 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[0];
    p_stVertex2 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[1];
    p_stVertex3 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[2];
    p_stNormal = &p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesNormals[p_stGV->xStaticIndexedTriangleIndex];

    xDPlan = MTH_M_xNeg(MTH3D_M_xDotProductVector(p_stNormal, p_stVertex1));

    COL_fn_vUseEnlargeSphere(p_stGV);

    MTH3D_M_vMulScalarVector(&stTempNormal, p_stGV->xDynamicRadius, p_stNormal);
    MTH3D_M_vAddVector(&stSegmentStartPoint, &p_stGV->stDinST0Point, &stTempNormal);
    MTH3D_M_vMulScalarVector(&stSegmentVector, MTH_C_Minus2, &stTempNormal);

    if (INT_fn_bDetectIntersectSegmentWithTriangle(&stSegmentStartPoint, &stSegmentVector,
                                                   p_stVertex1, p_stVertex2, p_stVertex3, p_stNormal, xDPlan))
    {
        struct MTH3D_tdstVector_ stMovementVector;

        COL_fn_vUseInitialSphere(p_stGV);
        MTH3D_M_vMulScalarVector(&stTempNormal, p_stGV->xDynamicRadius, p_stNormal);
        MTH3D_M_vMulScalarVector(&stSegmentVector, MTH_C_Minus2, &stTempNormal);

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);
        MTH3D_M_vAddVector(&stSegmentStartPoint, &p_stGV->stDinST1Point, &stTempNormal);

        if (INT_fn_bDetectIntersectSegmentWithTriangle(&stSegmentStartPoint, &stSegmentVector,
                                                       p_stVertex1, p_stVertex2, p_stVertex3, p_stNormal, xDPlan))
        {

            struct MTH3D_tdstVector_ stT0AVector;
            struct MTH3D_tdstVector_ stT1AVector;
            MTH_tdxReal      xDotProduct;
            MTH_tdxReal      xDistance;
            struct MTH3D_tdstVector_ stTempDistance;
            struct MTH3D_tdstVector_ stTempHit;
            struct MTH3D_tdstVector_ stTempNormal;
            struct MTH3D_tdstVector_ stEndPosition;

            MTH3D_M_vSubVector(&stT0AVector, p_stVertex1, &p_stGV->stDinST0Point);
            MTH3D_M_vSubVector(&stT1AVector, p_stVertex1, &p_stGV->stDinST1Point);
            xDotProduct = MTH3D_M_xDotProductVector(&stT0AVector, p_stNormal);
            xDistance   = MTH_M_xAdd(xDotProduct, p_stGV->xDynamicRadius);

            if (MTH_M_bLessEqualZero(xDistance))
                return FALSE;

            MTH3D_M_vMulScalarVector(&stTempDistance, xDistance, p_stNormal);
            POS_fn_vMulMatrixVector(&stTempDistance, p_stGV->p_stStaticGeomObjMatrix, &stTempDistance);

            MTH3D_M_vMulScalarVector(&stTempHit, xDotProduct, p_stNormal);
            MTH3D_M_vAddVector(&stTempHit, &p_stGV->stDinST0Point, &stTempHit);

            if (!INT_fn_bGetPointInTriangle(&stTempHit, p_stVertex1, p_stVertex2, p_stVertex3, p_stNormal))
                return FALSE;

            POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stTempHit);
            POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, p_stNormal);
            POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
            POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(MTH_C_MinusONE, &stTempDistance, &stTempHit, &stTempNormal,
                                              p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                              COL_C_xSphereEntity, COL_C_xTriangleEntity,
                                              p_stGV->p_vParameter1, p_stGV->sParameter2,
                                              &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
        }
        else
        {

            struct MTH3D_tdstVector_ stT1Center;
            MTH_tdxReal      xDotProduct;
            MTH_tdxReal      xT;
            struct MTH3D_tdstVector_ stHit;

            xDotProduct = MTH3D_M_xDotProductVector(p_stNormal, &stMovementVector);
            MTH3D_M_vMulAddVector(&stT1Center, MTH_M_xNeg(p_stGV->xDynamicRadius), p_stNormal, &p_stGV->stDinST1Point);

            if (INT_fn_bIntersectSegmentWithTriangle2(&stT1Center, &stMovementVector,
                                                      p_stVertex1, p_stVertex2, p_stVertex3,
                                                      p_stNormal, xDPlan, xDotProduct, &xT, &stHit))
            {
                struct MTH3D_tdstVector_ stTempHit;
                struct MTH3D_tdstVector_ stTempNormal;
                struct MTH3D_tdstVector_ stTempDistance;
                struct MTH3D_tdstVector_ stEndPosition;

                POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stHit);
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, p_stNormal);
                MTH3D_M_vNullVector(&stTempDistance);
                POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
                POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

                COL_fn_vAddInStaticCollisionTable(xT, &stTempDistance, &stTempHit, &stTempNormal,
                                                  p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                  COL_C_xSphereEntity, COL_C_xTriangleEntity,
                                                  p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                  &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
                return TRUE;
            }
            return FALSE;
        }
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void COL_fn_vCollideStaticElementSpheresWithStaticElementIndexedTriangles(struct COL_tdstGVForCollision_* p_stGV)
{
    struct MTH3D_tdstVector_* p_stCenter;
    int* pSrc;
    struct MTH3D_tdstVector_* p_stEdgeNormal;
    short xDynamicIndexedSphereIndex;
    short xStaticEdgeIndex;

    for (xDynamicIndexedSphereIndex = 0; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres; xDynamicIndexedSphereIndex++)
    {
        if (p_stGV->lBitsFieldOfIndexedSpheresInCollision == -1 || (p_stGV->lBitsFieldOfIndexedSpheresInCollision & (1 << xDynamicIndexedSphereIndex)))
        {
            p_stGV->p_stDynamicIndexedSphere = &p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres[xDynamicIndexedSphereIndex];
            p_stGV->p_stDynamicCenter = &p_stGV->p_stDynamicColObj->d_stListOfPoints[p_stGV->p_stDynamicIndexedSphere->xCenterPoint];

            MAT_fn_vApplyOnVertex(&p_stGV->stDinST0Point, &p_stGV->stD2ST0TransformMatrix, p_stGV->p_stDynamicCenter);

            MAT_fn_vApplyOnVertex(&p_stGV->stDinST1Point, &p_stGV->stD2ST1TransformMatrix, p_stGV->p_stDynamicCenter);
            MTH3D_M_vSubVector(&p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point);

            p_stGV->xDynamicRadius = p_stGV->p_stDynamicIndexedSphere->xRadius / p_stGV->xStaticScale;

            COL_fn_vEnlargeSphereIfNecessary(p_stGV);

            for (p_stGV->xStaticIndexedTriangleIndex = 0; p_stGV->xStaticIndexedTriangleIndex < p_stGV->p_stStaticElementIndexedTriangles->xNbFaces; p_stGV->xStaticIndexedTriangleIndex++)
            {
                p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
                p_stGV->hStaticMaterial = p_stGV->p_stStaticElementIndexedTriangles->hMaterial;

                COL_fn_bCollideStaticSphereWithStaticIndexedTriangle(p_stGV, 0);

                for (xStaticEdgeIndex = 0; xStaticEdgeIndex < 3; xStaticEdgeIndex++)
                {
                    p_stGV->p_stVertex1 = &p_stGV->p_stStaticColObj->d_stListOfPoints[p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled[p_stGV->xStaticIndexedTriangleIndex].a3_xIndex[xStaticEdgeIndex]];
                    p_stGV->p_stVertex2 = &p_stGV->p_stStaticColObj->d_stListOfPoints[p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled[p_stGV->xStaticIndexedTriangleIndex].a3_xIndex[(xStaticEdgeIndex + 1) % 3]];
                    MTH3D_M_vSubVector(&p_stGV->stEdgeVector, p_stGV->p_stVertex2, p_stGV->p_stVertex1);
                    p_stGV->p_stVertex2 = &p_stGV->p_stStaticColObj->d_stListOfPoints[p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled[p_stGV->xStaticIndexedTriangleIndex].a3_xIndex[(xStaticEdgeIndex + 2) % 3]];

                    p_stEdgeNormal = &p_stGV->p_stStaticElementIndexedTriangles->d_stListOfEdgesNormals[p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesEdges[p_stGV->xStaticIndexedTriangleIndex].a3_xIndex[xStaticEdgeIndex]];
                    COL_g_xEdgeCoeffForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_xListOfEdgesCoeff[p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesEdges[p_stGV->xStaticIndexedTriangleIndex].a3_xIndex[xStaticEdgeIndex]];
                    COL_g_p_stEdgeNormalForNewComputations = &p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesNormals[p_stGV->xStaticIndexedTriangleIndex];

                    COL_fn_vCollideStaticSphereWithStaticEdge(p_stGV, p_stEdgeNormal);
                }
            }
        }
    }
}

void COL_fn_vCollideStaticSphereWithStaticSphere(struct COL_tdstGVForCollision_ *p_stGV)
{
    MTH_tdxReal xRadiusSum;

    p_stGV->p_stStaticCenter = p_stGV->p_stStaticColObj->d_stListOfPoints + p_stGV->p_stStaticIndexedSphere->xCenterPoint;

    xRadiusSum = MTH_M_xAdd(p_stGV->xDynamicRadius, p_stGV->p_stStaticIndexedSphere->xRadius);

    if (INT_fn_bGetInclusionPointInSphere(&p_stGV->stDinST0Point, p_stGV->p_stStaticCenter, xRadiusSum))
    {

        struct MTH3D_tdstVector_ stMovementVector;

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

        COL_fn_vUseInitialSphere(p_stGV);
        xRadiusSum = MTH_M_xAdd(p_stGV->xDynamicRadius, p_stGV->p_stStaticIndexedSphere->xRadius);

        if (INT_fn_bGetInclusionPointInSphere(&p_stGV->stDinST1Point, p_stGV->p_stStaticCenter, xRadiusSum))
        {

            struct MTH3D_tdstVector_ stCenterToCenter;
            struct MTH3D_tdstVector_ stTempNormal;
            struct MTH3D_tdstVector_ stTempHit;
            struct MTH3D_tdstVector_ stTempDistance;
            struct MTH3D_tdstVector_ stEndPosition;

            MTH3D_M_vSubVector(&stCenterToCenter, &p_stGV->stDinST0Point, p_stGV->p_stStaticCenter);
            if (MTH3D_M_bIsNullVector(&stCenterToCenter))
                return;
            MAT_fn_vApplyOnVector(&stCenterToCenter, p_stGV->p_stStaticGeomObjMatrix, &stCenterToCenter);
            MTH3D_M_vNormalizeVector(&stTempNormal, &stCenterToCenter);

            MAT_fn_vApplyOnVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, p_stGV->p_stStaticCenter);
            MTH3D_M_vMulAddVector(&stTempHit, p_stGV->p_stStaticIndexedSphere->xRadius, &stTempNormal, &stTempHit);

            MTH3D_M_vMulScalarVector(&stTempDistance, MTH_M_xAdd(xRadiusSum, MTH_M_xConstFloatToReal(0.001f)), &stTempNormal);
            MTH3D_M_vSubVector(&stTempDistance, &stTempDistance, &stCenterToCenter);

            MAT_fn_vApplyOnVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
            MAT_fn_vApplyOnVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(MTH_C_MinusONE, &stTempDistance, &stTempHit, &stTempNormal,
                                              p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                              COL_C_xSphereEntity, COL_C_xSphereEntity,
                                              p_stGV->p_vParameter1, p_stGV->sParameter2,
                                              &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
        }
        else
        {

            MTH_tdxReal      xT;
            struct MTH3D_tdstVector_ stHit;
            struct MTH3D_tdstVector_ stNormal;

            struct MTH3D_tdstVector_ stTempHit;
            struct MTH3D_tdstVector_ stTempNormal;
            struct MTH3D_tdstVector_ stTempDistance;
            struct MTH3D_tdstVector_ stEndPosition;

            MAT_fn_vApplyOnVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            if (INT_fn_bIntersectSegmentWithSphere(&p_stGV->stDinST1Point, &stMovementVector,
                                                   p_stGV->p_stStaticCenter, xRadiusSum, &xT, &stHit, &stNormal))
            {

                MTH3D_M_vLinearInterpolVector(&stHit, &stHit, p_stGV->p_stStaticCenter,
                                              MTH_M_xDiv(p_stGV->xDynamicRadius, xRadiusSum));
                MAT_fn_vApplyOnVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stHit);

                MAT_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stNormal);

                MTH3D_M_vNullVector(&stTempDistance);

                MAT_fn_vApplyOnVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);

                COL_fn_vAddInStaticCollisionTable(xT, &stTempDistance, &stTempHit, &stTempNormal,
                                                  p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                  COL_C_xSphereEntity, COL_C_xSphereEntity,
                                                  p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                  &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
            }
        }
    }
}

void COL_fn_vCollideStaticElementSpheresWithStaticElementSpheres(struct COL_tdstGVForCollision_* p_stGV)
{
    short xDynamicIndexedSphereIndex;
    short xStaticIndexedSphereIndex;

    g_pstGV = p_stGV;

    for (xDynamicIndexedSphereIndex = 0; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres; xDynamicIndexedSphereIndex++)
    {
        p_stGV->p_stDynamicIndexedSphere = &p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres[xDynamicIndexedSphereIndex];
        p_stGV->p_stDynamicCenter = &p_stGV->p_stDynamicColObj->d_stListOfPoints[p_stGV->p_stDynamicIndexedSphere->xCenterPoint];
        p_stGV->xDynamicRadius = p_stGV->p_stDynamicIndexedSphere->xRadius / p_stGV->xStaticScale;

        MAT_fn_vApplyOnVertex(&p_stGV->stDinST0Point, &p_stGV->stD2ST0TransformMatrix, p_stGV->p_stDynamicCenter);

        MAT_fn_vApplyOnVertex(&p_stGV->stDinST1Point, &p_stGV->stD2ST1TransformMatrix, p_stGV->p_stDynamicCenter);
        MTH3D_M_vSubVector(&p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point);

        COL_fn_vEnlargeSphereIfNecessary(p_stGV);

        for (xStaticIndexedSphereIndex = 0; xStaticIndexedSphereIndex < p_stGV->p_stStaticElementSpheres->xNbSpheres; xStaticIndexedSphereIndex++)
        {
            p_stGV->p_stStaticIndexedSphere = &p_stGV->p_stStaticElementSpheres->d_stListOfSpheres[xStaticIndexedSphereIndex];
            p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
            p_stGV->hStaticMaterial = p_stGV->p_stStaticIndexedSphere->hMaterial;
            COL_fn_vCollideStaticSphereWithStaticSphere(p_stGV);
        }
    }
}

void COL_fn_vCollideStaticElementSpheresWithStaticOctree ( struct COL_tdstGVForCollision_ *p_stGV )
{
	ACP_tdxIndex xStaticEdgeIndex;
	ACP_tdxIndex xDynamicIndexedSphereIndex;
	COL_tdxFaceIndex	*p_xListIndex;

	ACP_tdxIndex		xNodeIndex;
	COL_tdxFaceIndex	xIndex;
	ACP_tdxIndex		xDataElementIndex;

	struct MTH3D_tdstVector_	stMinPoint;
	struct MTH3D_tdstVector_	stMaxPoint;
	ACP_tdxIndex		xNbElements;

	for ( xDynamicIndexedSphereIndex = 0 ; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres ; xDynamicIndexedSphereIndex++ )
	{

		p_stGV->p_stDynamicIndexedSphere = p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres + xDynamicIndexedSphereIndex;

		p_stGV->p_stDynamicCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV->p_stDynamicIndexedSphere->xCenterPoint;

		p_stGV->xDynamicRadius = MTH_M_xDiv ( p_stGV->p_stDynamicIndexedSphere->xRadius, p_stGV->xStaticScale );

		POS_fn_vMulMatrixVertex ( &p_stGV->stDinST0Point, &p_stGV->stD2ST0TransformMatrix, p_stGV->p_stDynamicCenter );

		POS_fn_vMulMatrixVertex ( &p_stGV->stDinST1Point, &p_stGV->stD2ST1TransformMatrix, p_stGV->p_stDynamicCenter );
		MTH3D_M_vSubVector ( &p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point );

		COL_fn_vEnlargeSphereIfNecessary (p_stGV);

		COL_fn_vComputeBoundingBoxOfSphere ( &stMinPoint, &stMaxPoint, &p_stGV->stDinST0Point, p_stGV->xDynamicRadius );

		COL_fn_vExploreOctreeWithBox ( p_stGV->p_stOctree, &stMinPoint, &stMaxPoint,
			p_stGV->aDEF_pstSelectedNode, &p_stGV->xNumberOfSelectedNodes );

		COL_g_lFacesTagCounter ++;

		for ( xNodeIndex = 0 ; xNodeIndex < p_stGV->xNumberOfSelectedNodes ; xNodeIndex++ )
		{

			xNbElements  = *((COL_tdxFaceIndexDouble*)p_stGV->aDEF_pstSelectedNode[xNodeIndex]->d_xFaceIndexList);
			p_xListIndex = (COL_tdxFaceIndex*)(((COL_tdxFaceIndexDouble*)p_stGV->aDEF_pstSelectedNode[xNodeIndex]->d_xFaceIndexList)+1);

			for (xIndex = 0 ; xIndex < xNbElements ; xIndex++)
			{
				if ((*p_xListIndex) < COL_C_MaxIndex)
					p_stGV->xStaticElementIndex = (ACP_tdxIndex) (* (p_xListIndex ++));
				else
				{
					ACP_tdxIndex xData;

					xData=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData<<=8;
					xData+=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData&=~COL_C_OverflowIndex;
					p_stGV->xStaticElementIndex = xData;
				}

				if ((*p_xListIndex) < COL_C_MaxIndex)
					xDataElementIndex = (ACP_tdxIndex) (* (p_xListIndex ++));
				else
				{
					ACP_tdxIndex xData;

					xData=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData<<=8;
					xData+=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData&=~COL_C_OverflowIndex;
					xDataElementIndex = xData;
				}

				if
					(
					COL_g_d_lTaggedFacesTable[p_stGV->p_stOctree->d_xElementBasesTable[p_stGV->xStaticElementIndex] + xDataElementIndex]
					!= COL_g_lFacesTagCounter
					)
				{
					switch ( p_stGV->p_stStaticColObj->d_xListOfElementsTypes[p_stGV->xStaticElementIndex] )
					{
					case GEO_C_xElementIndexedTriangles :
						if ( p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticITr )
						{
							p_stGV->p_stStaticElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_ *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);

							p_stGV->xStaticIndexedTriangleIndex = xDataElementIndex;

							p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
							p_stGV->hStaticMaterial = p_stGV->p_stStaticElementIndexedTriangles->hMaterial;

							if (COL_fn_bCollideStaticSphereWithStaticIndexedTriangle ( p_stGV , FALSE))  break;
						}

						if ( p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticEdg )
						{

							struct MTH3D_tdstVector_ *p_stEdgeNormal;
							long xEdgeIndex;
							struct MTH3D_tdstVector_ *p_stVertexA, *p_stVertexB, *p_stVertexC, *p_stVertexTmp;

							p_stVertexA = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[0];
							p_stVertexB = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[1];
							p_stVertexC = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[2];

							for ( xStaticEdgeIndex = 0 ; xStaticEdgeIndex < 3 ; xStaticEdgeIndex++ )
							{
								p_stGV->p_stVertex1 = p_stVertexA;
								p_stGV->p_stVertex2 = p_stVertexB;
								MTH3D_M_vSubVector ( &p_stGV->stEdgeVector, p_stGV->p_stVertex2, p_stGV->p_stVertex1 );
								p_stGV->p_stVertex2 = p_stVertexC;

								p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
								p_stGV->hStaticMaterial = p_stGV->p_stStaticElementIndexedTriangles->hMaterial;
								xEdgeIndex = (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesEdges + xDataElementIndex)->a3_xIndex[xStaticEdgeIndex];
								p_stEdgeNormal = p_stGV->p_stStaticElementIndexedTriangles->d_stListOfEdgesNormals + xEdgeIndex;
								COL_g_xEdgeCoeffForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_xListOfEdgesCoeff[xEdgeIndex];
								COL_g_p_stEdgeNormalForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex;
								COL_fn_vCollideStaticSphereWithStaticEdge (p_stGV, p_stEdgeNormal);

								p_stVertexTmp = p_stVertexA;
								p_stVertexA = p_stVertexB;
								p_stVertexB = p_stVertexC;
								p_stVertexC = p_stVertexTmp;
							}
						}
						break;

					case GEO_C_xElementSpheres :
						if ( p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticSph )
						{
							p_stGV->p_stStaticElementSpheres = (struct COL_tdstElementSpheres_ *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);

							p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
							p_stGV->hStaticMaterial = p_stGV->p_stStaticIndexedSphere->hMaterial;
							COL_fn_vCollideStaticSphereWithStaticSphere ( p_stGV );
						}
						break;
					}

					COL_g_d_lTaggedFacesTable[p_stGV->p_stOctree->d_xElementBasesTable[p_stGV->xStaticElementIndex] + xDataElementIndex]
						= COL_g_lFacesTagCounter;
				}
				}
    }
  }
}

void COL_fn_vCollideStaticElementSpheresWithStaticElements(struct COL_tdstGVForCollision_* p_stGV)
{
    short xIndexBox;
    int a_DEF_lBitsFieldOfCollisionsWithBoundingBox[50];

    g_pstGV = p_stGV;

    if ((p_stGV->p_stStaticColObj->xNbParallelBoxes == 0) || COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes(p_stGV, a_DEF_lBitsFieldOfCollisionsWithBoundingBox, p_stGV->p_stOctree != NULL))
    {
        if (p_stGV->p_stOctree == NULL)
        {
            for (p_stGV->xStaticElementIndex = 0; p_stGV->xStaticElementIndex < p_stGV->p_stStaticColObj->xNbElements; p_stGV->xStaticElementIndex++)
            {
                if (p_stGV->p_stStaticColObj->xNbParallelBoxes != 0)
                {
                    xIndexBox = COL_xGetParallelBoxIndexOfElement(p_stGV->p_stStaticColObj, p_stGV->xStaticElementIndex);
                    p_stGV->lBitsFieldOfIndexedSpheresInCollision = (xIndexBox == -1) ? -1 : *(int*)((unsigned int)a_DEF_lBitsFieldOfCollisionsWithBoundingBox + xIndexBox * 4);
                    if (p_stGV->lBitsFieldOfIndexedSpheresInCollision == 0)
                        continue;
                }
                else
                    p_stGV->lBitsFieldOfIndexedSpheresInCollision = -1;

                switch (p_stGV->p_stStaticColObj->d_xListOfElementsTypes[p_stGV->xStaticElementIndex])
                {
                    case 1:
                        if (p_stGV->ulSelectedCollisionCases & 0x20000)
                        {
                            p_stGV->p_stStaticElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_*)p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex];
                            COL_fn_vCollideStaticElementSpheresWithStaticElementIndexedTriangles(p_stGV);
                        }
                        break;
                    case 7:
                        if (p_stGV->ulSelectedCollisionCases & 0x80000)
                        {
                            p_stGV->p_stStaticElementSpheres = (struct COL_tdstElementSpheres_*)p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex];
                            COL_fn_vCollideStaticElementSpheresWithStaticElementSpheres(p_stGV);
                        }
                        break;
                    case 8:
                        if (p_stGV->ulSelectedCollisionCases & 0x100000)
                        {
                            p_stGV->p_stStaticElementAlignedBoxes = (struct COL_tdstElementAlignedBoxes_*)p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex];
                            COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes(p_stGV);
                        }
                        break;
                }
            }
        }
        else if (p_stGV->ulSelectedCollisionCases & 0x1E0000)
        {
            COL_fn_vCollideStaticElementSpheresWithStaticOctree(p_stGV);
        }
    }
}

ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( struct COL_tdstGVForCollision_ *p_stGV , int *_aDEF_lBitsFieldInCollision,
                                                                          ACP_tdxBool _bPartialResult)
{
	ACP_tdxIndex				xIndexBox , xIndexSphere;
	int						*p_lCurrentBitsField;
	struct COL_tdstParallelBox_ *	hBox;
	struct MTH3D_tdstVector_			*p_stMinPointBox , *p_stMaxPointBox;
	struct MTH3D_tdstVector_			*p_stCenter , stFirstCenter ,
								 stMinPointSphere , stMaxPointSphere ,
								 stMinPointLocalSphere , stMaxPointLocalSphere ;
	MTH_tdxReal					xRadius;
	ACP_tdxBool					bResult;

	bResult = FALSE;

	p_stCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ 0 ] . xCenterPoint;
	POS_fn_vMulMatrixVertex ( & stFirstCenter , & p_stGV -> stD2ST0TransformMatrix , p_stCenter );

	xRadius = MTH_M_xDiv ( p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ 0 ] . xRadius, p_stGV -> xStaticScale );

	COL_fn_vComputeBoundingBoxOfSphere ( & stMinPointSphere , & stMaxPointSphere , & stFirstCenter , xRadius );

	for ( xIndexSphere = 1 ; xIndexSphere < p_stGV -> p_stDynamicElementSpheres -> xNbSpheres ; xIndexSphere++ )
	{

		p_stCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xCenterPoint;
		POS_fn_vMulMatrixVertex ( & stFirstCenter , & p_stGV -> stD2ST0TransformMatrix , p_stCenter );

		xRadius = MTH_M_xDiv ( p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xRadius, p_stGV -> xStaticScale );

		COL_fn_vComputeBoundingBoxOfSphereAndBox ( & stMinPointSphere , & stMaxPointSphere , & stFirstCenter , xRadius ,
                                                   & stMinPointSphere , & stMaxPointSphere );
	}

	for ( xIndexBox = 0 , hBox = p_stGV->p_stStaticColObj->d_stListOfParallelBoxes , p_lCurrentBitsField = _aDEF_lBitsFieldInCollision ;
		  xIndexBox < p_stGV->p_stStaticColObj->xNbParallelBoxes ;
		  xIndexBox++ , hBox++, p_lCurrentBitsField++ )
	{
		*p_lCurrentBitsField = 0;

		p_stMinPointBox = & hBox -> stMinPoint ;
		p_stMaxPointBox = & hBox -> stMaxPoint ;

		if( COL_fn_bDetectCollisionBetweenTwoParallelBoxes( & stMaxPointSphere , & stMinPointSphere , p_stMaxPointBox , p_stMinPointBox ) )
		{
			for ( xIndexSphere = 0 ; xIndexSphere < p_stGV -> p_stDynamicElementSpheres -> xNbSpheres ; xIndexSphere++ )
			{

				p_stCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xCenterPoint;
				POS_fn_vMulMatrixVertex ( & stFirstCenter , & p_stGV -> stD2ST0TransformMatrix , p_stCenter );

				xRadius = MTH_M_xDiv ( p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xRadius, p_stGV -> xStaticScale );

				COL_fn_vComputeBoundingBoxOfSphere ( & stMinPointLocalSphere , & stMaxPointLocalSphere , & stFirstCenter , xRadius );
				if( COL_fn_bDetectCollisionBetweenTwoParallelBoxes( & stMaxPointLocalSphere , & stMinPointLocalSphere , p_stMaxPointBox , p_stMinPointBox ) )
				{
					COL_M_vSetBitOfLong( *p_lCurrentBitsField, xIndexSphere );
					bResult = TRUE;
                    if (_bPartialResult)  return TRUE;
				}
			}
		}
	}
	return bResult;
}

void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( struct COL_tdstGVForCollision_ *p_stGV )
{
	ACP_tdxIndex xDynamicIndexedSphereIndex;
	ACP_tdxIndex xStaticIndexedBoxIndex;

	for ( xDynamicIndexedSphereIndex = 0 ; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres ; xDynamicIndexedSphereIndex++ )
	{
		struct MTH3D_tdstVector_ *p_stStaticTranslation;
		struct MTH3D_tdstVector_ stT0, stT1;

		p_stGV->p_stDynamicIndexedSphere = p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres + xDynamicIndexedSphereIndex;
		p_stGV->p_stDynamicCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV->p_stDynamicIndexedSphere->xCenterPoint;
		p_stGV->xDynamicRadius = MTH_M_xDiv ( p_stGV->p_stDynamicIndexedSphere->xRadius, p_stGV->xStaticScale );

		p_stStaticTranslation = POS_fn_vGetTranslationVectorReadOnly(p_stGV->p_stStaticGeomObjMatrix);
		MTH3D_M_vSubVector ( &stT0, POS_fn_vGetTranslationVectorReadOnly(p_stGV->p_stT0DynamicGeomObjMatrix), p_stStaticTranslation );
		MTH3D_M_vSubVector ( &stT1, POS_fn_vGetTranslationVectorReadOnly(p_stGV->p_stT1DynamicGeomObjMatrix), p_stStaticTranslation );
		MTH3D_M_vAddVector ( &p_stGV->stDinST0Point, &stT0, p_stGV->p_stDynamicCenter );
		MTH3D_M_vAddVector ( &p_stGV->stDinST1Point, &stT1, p_stGV->p_stDynamicCenter );
		MTH3D_M_vSubVector ( &p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point );

		COL_fn_vEnlargeSphereIfNecessary (p_stGV);

		for ( xStaticIndexedBoxIndex = 0 ; xStaticIndexedBoxIndex < p_stGV->p_stStaticElementAlignedBoxes->xNbAlignedBoxes ; xStaticIndexedBoxIndex++ )
		{
			p_stGV->p_stStaticIndexedBox = p_stGV->p_stStaticElementAlignedBoxes->d_stListOfAlignedBoxes + xStaticIndexedBoxIndex;
			p_stGV->p_stStaticMinPoint = p_stGV->p_stStaticColObj->d_stListOfPoints + p_stGV->p_stStaticIndexedBox->xMinPoint;
			p_stGV->p_stStaticMaxPoint = p_stGV->p_stStaticColObj->d_stListOfPoints + p_stGV->p_stStaticIndexedBox->xMaxPoint;
			p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
			p_stGV->hStaticMaterial = p_stGV->p_stStaticIndexedBox->hMaterial;
			COL_fn_vCollideStaticSphereWithStaticAlignedBox ( p_stGV );
		}
	}
}

void COL_fn_vCollideStaticSphereWithStaticAlignedBox(struct COL_tdstGVForCollision_ * p_stGV)
{
    struct MTH3D_tdstVector_ stHitPoint;
    struct MTH3D_tdstVector_ stVectCenterHit;
    struct MTH3D_tdstVector_ stPointBox;
    struct MTH3D_tdstVector_ stNormal;
    struct MTH3D_tdstVector_ stTrans;
    struct MTH3D_tdstVector_ stMovementVector;
    float xTrans;
    float a6_Distance[6];
    short xIndexClosest;
    short xIndex;
    struct MTH3D_tdstVector_ stEndPosition;
    float xHalfEdge;
    float yHalfEdge;
    float zHalfEdge;
    unsigned char bCollide = 0;
    float tempTime = 0.0f;
    struct MTH3D_tdstVector_ tempHit;
    struct MTH3D_tdstVector_ tempNormal;
    struct MTH3D_tdstVector_ stCenterPoint;
    struct MTH3D_tdstVector_ * p_stTranslation;

    MTH3D_M_vAddVector(&stCenterPoint, p_stGV->p_stStaticMinPoint, p_stGV->p_stStaticMaxPoint);
    MTH3D_M_vMulScalarVector(&stCenterPoint, 0.5f, &stCenterPoint);

    xHalfEdge = MTH_M_xSub(p_stGV->p_stStaticMaxPoint->xX, stCenterPoint.xX);
    yHalfEdge = MTH_M_xSub(p_stGV->p_stStaticMaxPoint->xY, stCenterPoint.xY);
    zHalfEdge = MTH_M_xSub(p_stGV->p_stStaticMaxPoint->xZ, stCenterPoint.xZ);

    p_stGV->StaticMaxPoint.xX = stCenterPoint.xX + xHalfEdge;
    p_stGV->StaticMinPoint.xX = stCenterPoint.xX - xHalfEdge;
    p_stGV->StaticMaxPoint.xY = stCenterPoint.xY + yHalfEdge;
    p_stGV->StaticMinPoint.xY = stCenterPoint.xY - yHalfEdge;
    p_stGV->StaticMaxPoint.xZ = stCenterPoint.xZ + zHalfEdge;
    p_stGV->StaticMinPoint.xZ = stCenterPoint.xZ - zHalfEdge;

    COL_fn_vMinMaxBox2VerticesBox(p_stGV->a8_stStatic8VBox, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint);

    if (INT_fn_bIntersectSphereWithBox(&p_stGV->stDinST0Point, p_stGV->xDynamicRadius, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint))
    {
        COL_fn_vUseInitialSphere(p_stGV);

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

        if (INT_fn_bIntersectSphereWithBox(&p_stGV->stDinST1Point, p_stGV->xDynamicRadius, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint))
        {
            bCollide = 0xFF;
        }
        else if (INT_fn_bIntersectSphereWithBox(&p_stGV->stDinST0Point, p_stGV->xDynamicRadius, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint))
        {
            bCollide = 0xFF;
        }
        else if (INT_fn_bIntersectSegmentWithBox(&p_stGV->stDinST1Point, &p_stGV->stDinST0Point, &stMovementVector, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint, &tempTime, &tempHit, &tempNormal))
        {
            if (tempTime >= 0.0f && tempTime <= 1.0f)
            {
                bCollide = 0xFF;
            }
        }

        if (bCollide)
        {
            xIndex = 0;
            if (MTH_M_bGreater(p_stGV->stDinST0Point.xX, p_stGV->StaticMaxPoint.xX))
                stHitPoint.xX = p_stGV->StaticMaxPoint.xX;
            else if (MTH_M_bLess(p_stGV->stDinST0Point.xX, p_stGV->StaticMinPoint.xX))
                stHitPoint.xX = p_stGV->StaticMinPoint.xX;
            else
            {
                stHitPoint.xX = p_stGV->stDinST0Point.xX;
                xIndex++;
            }

            if (MTH_M_bGreater(p_stGV->stDinST0Point.xY, p_stGV->StaticMaxPoint.xY))
                stHitPoint.xY = p_stGV->StaticMaxPoint.xY;
            else if (MTH_M_bLess(p_stGV->stDinST0Point.xY, p_stGV->StaticMinPoint.xY))
                stHitPoint.xY = p_stGV->StaticMinPoint.xY;
            else
            {
                stHitPoint.xY = p_stGV->stDinST0Point.xY;
                xIndex++;
            }

            if (MTH_M_bGreater(p_stGV->stDinST0Point.xZ, p_stGV->StaticMaxPoint.xZ))
                stHitPoint.xZ = p_stGV->StaticMaxPoint.xZ;
            else if (MTH_M_bLess(p_stGV->stDinST0Point.xZ, p_stGV->StaticMinPoint.xZ))
                stHitPoint.xZ = p_stGV->StaticMinPoint.xZ;
            else
            {
                stHitPoint.xZ = p_stGV->stDinST0Point.xZ;
                xIndex++;
            }

            MTH3D_M_vCopyVector(&stPointBox, &stHitPoint);

            if (xIndex == 3)
            {
                a6_Distance[0] = MTH_M_xSub(p_stGV->StaticMaxPoint.xX, p_stGV->stDinST0Point.xX);
                xIndexClosest = 0;
                a6_Distance[1] = MTH_M_xSub(p_stGV->stDinST0Point.xX, p_stGV->StaticMinPoint.xX);
                if (MTH_M_bLess(a6_Distance[1], a6_Distance[xIndexClosest]))
                    xIndexClosest = 1;
                a6_Distance[2] = MTH_M_xSub(p_stGV->StaticMaxPoint.xY, p_stGV->stDinST0Point.xY);
                if (MTH_M_bLess(a6_Distance[2], a6_Distance[xIndexClosest]))
                    xIndexClosest = 2;
                a6_Distance[3] = MTH_M_xSub(p_stGV->stDinST0Point.xY, p_stGV->StaticMinPoint.xY);
                if (MTH_M_bLess(a6_Distance[3], a6_Distance[xIndexClosest]))
                    xIndexClosest = 3;
                a6_Distance[4] = MTH_M_xSub(p_stGV->StaticMaxPoint.xZ, p_stGV->stDinST0Point.xZ);
                if (MTH_M_bLess(a6_Distance[4], a6_Distance[xIndexClosest]))
                    xIndexClosest = 4;
                a6_Distance[5] = MTH_M_xSub(p_stGV->stDinST0Point.xZ, p_stGV->StaticMinPoint.xZ);
                if (MTH_M_bLess(a6_Distance[5], a6_Distance[xIndexClosest]))
                    xIndexClosest = 5;

                switch (xIndexClosest)
                {
                    case 0:
                        stPointBox.xX = p_stGV->StaticMaxPoint.xX;
                        break;
                    case 1:
                        stPointBox.xX = p_stGV->StaticMinPoint.xX;
                        break;
                    case 2:
                        stPointBox.xY = p_stGV->StaticMaxPoint.xY;
                        break;
                    case 3:
                        stPointBox.xY = p_stGV->StaticMinPoint.xY;
                        break;
                    case 4:
                        stPointBox.xZ = p_stGV->StaticMaxPoint.xZ;
                        break;
                    case 5:
                        stPointBox.xZ = p_stGV->StaticMinPoint.xZ;
                        break;
                }

                MTH3D_M_vSubVector(&stVectCenterHit, &stPointBox, &p_stGV->stDinST0Point);

                MTH3D_M_vNormalizeVector(&stNormal, &stVectCenterHit);

                xTrans = MTH3D_M_xDotProductVector(&stNormal, &stVectCenterHit) + p_stGV->xDynamicRadius;

                MTH3D_M_vMulScalarVector(&stTrans, xTrans, &stNormal);
            }
            else
            {
                MTH3D_M_vSubVector(&stVectCenterHit, &stPointBox, &p_stGV->stDinST0Point);

                MTH3D_M_vNormalizeVector(&stNormal, &stVectCenterHit);

                MTH3D_M_vNegVector(&stNormal, &stNormal);

                xTrans = MTH3D_M_xDotProductVector(&stNormal, &stVectCenterHit) + p_stGV->xDynamicRadius;

                MTH3D_M_vMulScalarVector(&stTrans, xTrans, &stNormal);
            }

            MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

            p_stTranslation = (struct MTH3D_tdstVector_ *)&p_stGV->p_stStaticGeomObjMatrix->stTransformMatrix.stCol_3;

            MTH3D_M_vAddVector(&stHitPoint, &stHitPoint, p_stTranslation);

            MAT_fn_vApplyOnVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(-1.0f, &stTrans, &stHitPoint, &stNormal, p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial, 3, 4, (void*)p_stGV->p_vParameter1, p_stGV->sParameter2, &stMovementVector, p_stGV->xDynamicRadius, &stEndPosition);
        }
    }
}

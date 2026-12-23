#include <stddef.h>
#include <math.h>
#include "MTH.h"
#include "AI.h"
#include "COL.h"
#include "MAT.h"
#include "GEO.h"
#include "GMT.h"
#include "POS.h"

#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

static float COL_g_xEdgeCoeffForNewComputations;

#define COL_VU_MUL_MATRIX(_vec, _mat) PS2_ASM_UNPORTED()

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

void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( struct COL_tdstGVForCollision_ *p_stGV );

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

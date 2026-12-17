#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "COL.h"
#include "MAT.h"
#include "GEO.h"
#include "GMT.h"

static float COL_g_xEdgeCoeffForNewComputations;

#define COL_VU_MUL_MATRIX(_vec, _mat) PS2_ASM_UNPORTED()

__inline float MTH_M_xSqrNorm(float _xX, float _xY, float _xZ)
{
    float _xResult;
    _xResult = _xX * _xX + _xY * _xY + _xZ * _xZ;
    return _xResult;
}

__inline float MTH_M_xSqrt(float _xA)
{
    float _xResult;
    _xResult = (float)sqrt((double)(_xA));
    return _xResult;
}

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

__inline void COL_fn_vUseRealSphere(struct COL_tdstGVForCollision_* p_stGV)
{
    if (p_stGV->bUseEnlargeSphere)
    {
        float xRadius;
        struct MTH3D_tdstVector_ stCenter;
        xRadius = p_stGV->xDynamicRadius;
        p_stGV->xDynamicRadius = p_stGV->xSwapRadius;
        p_stGV->xSwapRadius = xRadius;
        *(int*)&stCenter.xX = *(int*)&p_stGV->stDinST0Point.xX;
        *(int*)&stCenter.xY = *(int*)&p_stGV->stDinST0Point.xY;
        *(int*)&stCenter.xZ = *(int*)&p_stGV->stDinST0Point.xZ;
        *(int*)&p_stGV->stDinST0Point.xX = *(int*)&p_stGV->stSwapDinST0Point.xX;
        *(int*)&p_stGV->stDinST0Point.xY = *(int*)&p_stGV->stSwapDinST0Point.xY;
        *(int*)&p_stGV->stDinST0Point.xZ = *(int*)&p_stGV->stSwapDinST0Point.xZ;
        *(int*)&p_stGV->stSwapDinST0Point.xX = *(int*)&stCenter.xX;
        *(int*)&p_stGV->stSwapDinST0Point.xY = *(int*)&stCenter.xY;
        *(int*)&p_stGV->stSwapDinST0Point.xZ = *(int*)&stCenter.xZ;
        p_stGV->bUseEnlargeSphere = 0;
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

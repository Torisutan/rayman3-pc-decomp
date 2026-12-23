#include "COL.h"
#include "GEO.h"
#include <stddef.h>

#define COL_C_ulDynamicEdgWithStaticEdg 0x00000100
#define COL_C_ulDynamicEdgWithStaticElt 0x00000600
#define COL_C_ulDynamicEltWithStaticEdg 0x00001800
#define COL_C_ulDynamicEltWithStaticPts 0x000000F0
ACP_tdxBool __cdecl COL_fn_bGetSurfaceInGeometricObject(ACP_tdxHandleOfObject _hGeometricObject);
void POS_fn_vInvertMatrix ( struct MAT_tdstTransformation_* _hDest , struct MAT_tdstTransformation_* _hSource );
void POS_fn_vMulMatrixMatrix ( struct MAT_tdstTransformation_* _hDest , struct MAT_tdstTransformation_* _hA , struct MAT_tdstTransformation_* _hB ) ;
void POS_fn_vSetIdentityMatrix ( struct MAT_tdstTransformation_* _hMatrix );
MTH_tdxReal POS_fn_xGetMaxScale(struct MAT_tdstTransformation_* _hMatrix );

void __cdecl COL_fn_vInitCollideStaticGeomObjWithStaticGeomObj(struct COL_tdstGVForCollision_ *p_stGV)
{

    POS_fn_vSetIdentityMatrix(&p_stGV->stInvMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stD2ST0TransformMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stD2ST1TransformMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stS2DT0TransformMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stS2DT1TransformMatrix);

    POS_fn_vInvertMatrix(&p_stGV->stInvMatrix, p_stGV->p_stStaticGeomObjMatrix);
    POS_fn_vMulMatrixMatrix(&p_stGV->stD2ST0TransformMatrix, &p_stGV->stInvMatrix, p_stGV->p_stT0DynamicGeomObjMatrix);
    POS_fn_vMulMatrixMatrix(&p_stGV->stD2ST1TransformMatrix, &p_stGV->stInvMatrix, p_stGV->p_stT1DynamicGeomObjMatrix);

    if (!COL_fn_bGetSurfaceInGeometricObject(p_stGV->p_stDynamicColObj))
    {
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEltWithStaticPts;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEdgWithStaticEdg;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEdgWithStaticElt;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEltWithStaticEdg;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEltWithStaticElt;
    }

    p_stGV->p_stOctree = p_stGV->p_stStaticColObj->p_stOctree;

    if (p_stGV->bStaticGeomObjHasNoTransformationMatrix)
    {
        p_stGV->xStaticScale = MTH_C_ONE;
    }
    else
    {
        p_stGV->xStaticScale = POS_fn_xGetMaxScale(p_stGV->p_stStaticGeomObjMatrix);
    }
}

void __cdecl COL_fn_vComputeCollisionStaticGeomObjWithStaticGeomObj(struct COL_tdstGVForCollision_ *p_stGV)
{
	ACP_tdxIndex xDynamicElementIndex;
    COL_fn_vInitCollideStaticGeomObjWithStaticGeomObj(p_stGV);

    if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicEltWithStaticElt)
    {
        for (xDynamicElementIndex = 0;
             xDynamicElementIndex < p_stGV->p_stDynamicColObj->xNbElements;
             xDynamicElementIndex++)
        {
            switch (p_stGV->p_stDynamicColObj->d_xListOfElementsTypes[xDynamicElementIndex])
            {
            case GEO_C_xElementSpheres:
                if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticElt)
                {
                    p_stGV->p_stDynamicElementSpheres =
                        (struct COL_tdstElementSpheres_ *)(p_stGV->p_stDynamicColObj->d_stListOfElements[xDynamicElementIndex]);

                    if (p_stGV->p_stDynamicElementSpheres->xNbSpheres)
                        COL_fn_vCollideStaticElementSpheresWithStaticElements(p_stGV);
                }
                break;
            }
        }
    }
}

void __cdecl COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(
    struct COL_tdstCollideObject_ *     _hGeometricObject1,
    struct MAT_tdstTransformation_ *_p_stGeometricObjectStartMatrix1,
    struct MAT_tdstTransformation_ *_p_stGeometricObjectEndMatrix1,
    struct COL_tdstCollideObject_ *     _hGeometricObject2,
    struct MAT_tdstTransformation_ *_p_stGeometricObjectMatrix2,
    void                     *_p_vParameter1,
    short                     _sParameter2,
    ACP_tdxBool               _bStaticGeomObjHasNoTransformationMatrix,
    ACP_tdxBool               _bDynamicGeomObjHasZoomInsteadOfScale)
{
    COL_g_stGVForCol.bStaticGeomObjHasNoTransformationMatrix = _bStaticGeomObjHasNoTransformationMatrix;
    COL_g_stGVForCol.bDynamicGeomObjHasZoomInsteadOfScale    = _bDynamicGeomObjHasZoomInsteadOfScale;
    COL_g_stGVForCol.p_stDynamicColObj                      = _hGeometricObject1;
    COL_g_stGVForCol.p_stT0DynamicGeomObjMatrix             = _p_stGeometricObjectEndMatrix1;
    COL_g_stGVForCol.p_stT1DynamicGeomObjMatrix             = _p_stGeometricObjectStartMatrix1;
    COL_g_stGVForCol.p_stStaticColObj                      = _hGeometricObject2;
    COL_g_stGVForCol.p_stStaticGeomObjMatrix               = _p_stGeometricObjectMatrix2;
    COL_g_stGVForCol.ulSelectedCollisionCases              = COL_C_ulDynamicAllWithStaticAll;
    COL_g_stGVForCol.p_vParameter1                         = _p_vParameter1;
    COL_g_stGVForCol.sParameter2                           = _sParameter2;

    if (_hGeometricObject1 == NULL ||
        _hGeometricObject2 == NULL ||
        _hGeometricObject1->xNbPoints   == 0 ||
        _hGeometricObject2->xNbPoints   == 0 ||
        _hGeometricObject1->xNbElements == 0 ||
        _hGeometricObject2->xNbElements == 0)
    {
        return;
    }

    COL_fn_vComputeCollisionStaticGeomObjWithStaticGeomObj(&COL_g_stGVForCol);
}

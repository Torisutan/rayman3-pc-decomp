#include "COL.h"
#include "GEO.h"
#include <stddef.h>

void __cdecl COL_fn_vComputeCollisionStaticGeomObjWithStaticGeomObj(struct COL_tdstGVForCollision_ *p_stGV);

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

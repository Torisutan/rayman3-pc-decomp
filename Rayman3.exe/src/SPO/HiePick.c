#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "PO.h"
#include "SCT.h"
#include "MEC.h"
#include "SPO.h"

#define HIE_M_hGetGeoOfVisualSet(_hVisualSet) (GLI_vGetVisualSetLOD(_hVisualSet, 0, &VoidReal, &GeoHandle), GeoHandle)

MTH_tdxReal COL_fn_xGetRadiusOfBoundingSphere(struct COL_tdstBoundingSphere_ *_hBoundingSphere);
float MAT_fn_xGetMaxScale(struct MAT_tdstTransformation_ *_hTransform);

short fn_xIntersectSegmentWithRepositioningSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstPickInfo_* p_stPickInfo, short* p_xNbPickInfo);

struct MAT_tdstTransformation_* GEO_fn_hCreateMatrix(void)
{
    struct MAT_tdstTransformation_* hReturn;

    hReturn = (struct MAT_tdstTransformation_ *)HMU_fn_p_vMalloc(sizeof(struct MAT_tdstTransformation_), 0);
    MAT_fn_vSetIdentity(hReturn);
    return hReturn;
}

unsigned char fn_bDetectIntersectSegmentWithBoundingSphere(struct MAT_tdstTransformation_ *_p_stCurrentMatrix, struct MTH3D_tdstVector_ *_p_stVertexA, struct MTH3D_tdstVector_ *_p_stVectAB, void *_hBoundingSphere)
{
    struct MTH3D_tdstVector_ stGlobalSphereCenter;
    MTH_tdxReal xScaledRadius;

    MAT_fn_vApplyOnVertex(&stGlobalSphereCenter, _p_stCurrentMatrix, COL_fn_pGetMinPointOfParallelBox(_hBoundingSphere));
    xScaledRadius = COL_fn_xGetRadiusOfBoundingSphere(_hBoundingSphere);
    xScaledRadius *= MAT_fn_xGetMaxScale(_p_stCurrentMatrix);
    return INT_fn_bDetectIntersectSegmentWithSphere(_p_stVertexA, _p_stVectAB, &stGlobalSphereCenter, xScaledRadius);
}

short HIE_bIntersectSegmentWithSuperObject(
    struct MTH3D_tdstVector_    *p_stVertexA,
    struct MTH3D_tdstVector_    *p_stVectAB,
    struct HIE_tdstSuperObject_ *hSprObj,
    struct HIE_tdstPickInfo_    *p_stPickInfo)
{
    short xNbPickInfo = 0, xReturnValue;

    HIE_fn_bLoadIdentity();
    xReturnValue = fn_xIntersectSegmentWithRepositioningSuperObject(
        p_stVertexA, p_stVectAB, hSprObj, p_stPickInfo, &xNbPickInfo);
    HIE_fn_bPopMatrix();
    return xReturnValue;
}

short fn_xIntersectSegmentWithRepositioningSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstPickInfo_* p_stPickInfo, short* p_xNbPickInfo)
{
    static void* hBoundingSphere;
    static void* hParallelBox;
    static struct COL_tdstCollideObject_* hSentObject;
    static struct MTH3D_tdstVector_ stMinPoint;
    static struct MTH3D_tdstVector_ stMaxPoint;
    static unsigned char bBoxBoundingVolume;
    static unsigned char bIntersect;
    static long lType;
    static struct MTH3D_tdstVector_ stVertexALocal;
    static struct MTH3D_tdstVector_ stVectAB;
    static struct MAT_tdstTransformation_ stInvMatrix;
    static GLI_tdstPickedObject stPickedObject;
    void* hCollSet;
    struct MTH3D_tdstVector_* p_stMaxPoint;
    struct MTH3D_tdstVector_* p_stMinPoint;
    unsigned long ulSpoFlags;
    struct HIE_tdstSuperObject_* hChild;

    ulSpoFlags = _hSprObj->ulFlags;
    if (!SHW_g_bCurrentlyDrawingShadow && HIE_fn_SO_bIsNotPickable(_hSprObj))
        return *p_xNbPickInfo;

    lType = _hSprObj->ulTypeOfLinkedObject;
    if (lType != 2) {
        if (ulSpoFlags & g_ulSpoMask)
            return *p_xNbPickInfo;
    } else {
        if (!fn_ulStandardGameGetCustomBitsSO(_hSprObj) & 0x200)
            return *p_xNbPickInfo;
    }

    hBoundingSphere = NULL;
    hParallelBox = NULL;
    hSentObject = NULL;
    HIE_fn_vPushMatrix(_hSprObj);

    bBoxBoundingVolume = ulSpoFlags & 0x10;
    if (bBoxBoundingVolume) {
        hParallelBox = (void*)_hSprObj->hCollideBoundingVolume;
        if (hParallelBox) {
            struct MTH3D_tdstVector_* p_stTranslation;

            p_stMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
            p_stTranslation = (struct MTH3D_tdstVector_*)&_hSprObj->hGlobalMatrix->stTransformMatrix.stCol_3;
            MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint, p_stTranslation);
            MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint, p_stTranslation);
        }
    } else {
        hBoundingSphere = (void*)_hSprObj->hCollideBoundingVolume;
    }

    if (!hBoundingSphere && !hParallelBox) {
        bIntersect = 1;
    } else if (!bBoxBoundingVolume) {
        bIntersect = fn_bDetectIntersectSegmentWithBoundingSphere(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), p_stVertexA, p_stVectAB, hBoundingSphere);
    } else {
        bIntersect = INT_fn_bDetectIntersectSegmentWithBox(p_stVertexA, p_stVectAB, &stMinPoint, &stMaxPoint, NULL);
    }

    if (bIntersect) {
        if (lType & 0x600) {
            hSentObject = NULL;
        } else if (lType & 0x18) {
            hCollSet = PO_fn_hGetCollideSet((void *)HIE_fn_hGetSuperObjectObject(_hSprObj));
            hSentObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        } else if (lType & 0x60) {
            hCollSet = PO_fn_hGetCollideSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            hSentObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        } else if (lType == 2) {
            hSentObject = fn_hMakeOneObjectFromManyZdx(3, _hSprObj);
        }

        if (hSentObject) {
            if (ulSpoFlags & 4) {
                {
                    struct MTH3D_tdstVector_ *p_stTranslation = (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj)->stTransformMatrix.stCol_3;

                    MTH3D_M_vSubVector(&stVertexALocal, p_stVertexA, p_stTranslation);
                }
                MTH3D_M_vCopyVector(&stVectAB, p_stVectAB);
            } else {
                MAT_fn_vInvert(&stInvMatrix, _hSprObj->hGlobalMatrix);
                MAT_fn_vApplyOnVertex(&stVertexALocal, &stInvMatrix, p_stVertexA);
                MAT_fn_vApplyOnVector(&stVectAB, &stInvMatrix, p_stVectAB);
            }

            if (PIC_bIntersectSegmentWithGeometricObject(&stVertexALocal, &stVectAB, (ACP_tdxHandleOfObject)hSentObject, &stPickedObject)) {
                if (*p_xNbPickInfo == 0) {
                    p_stPickInfo->stPickedObject = stPickedObject;
                    p_stPickInfo->hSprObject = _hSprObj;
                    p_stPickInfo->hGeoObject = NULL;
                    p_stPickInfo->hCollideObject = hSentObject;
                    *p_xNbPickInfo = 1;
                    MTH3D_M_vSubVector(p_stVectAB, &stPickedObject.aDEF_stDataOfElement[0].stHit, p_stVertexA);
                } else if (stPickedObject.aDEF_stDataOfElement[0].xDistance < p_stPickInfo->stPickedObject.aDEF_stDataOfElement[0].xDistance) {
                    p_stPickInfo->stPickedObject = stPickedObject;
                    p_stPickInfo->hSprObject = _hSprObj;
                    p_stPickInfo->hGeoObject = NULL;
                    p_stPickInfo->hCollideObject = hSentObject;
                    MTH3D_M_vSubVector(p_stVectAB, &stPickedObject.aDEF_stDataOfElement[0].stHit, p_stVertexA);
                }
            }
        }
    }

    if (bIntersect || (unsigned char)((_hSprObj->ulFlags & 0x200) >> 8)) {
        for (hChild = _hSprObj->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
            fn_xIntersectSegmentWithRepositioningSuperObject(p_stVertexA, p_stVectAB, hChild, p_stPickInfo, p_xNbPickInfo);
    }

    HIE_fn_bPopMatrix();
    return *p_xNbPickInfo;
}

unsigned char HIE_bIntersectSegmentWithFirstSuperObject(struct MTH3D_tdstVector_ *_p_stVertexA, struct MTH3D_tdstVector_ *_p_stVectAB, struct HIE_tdstSuperObject_ *hSprObj, struct MTH3D_tdstVector_ *_p_stHit, struct MTH3D_tdstVector_ *_p_stNormal, struct HIE_tdstSuperObject_ **_p_hSprObjHit, struct GMT_tdstCollideMaterial_ **_p_hColMat)
{
    struct HIE_tdstPickInfo_ aDEF_stIntersInfo[HIE_C_DepthPickingObjects];
    struct COL_tdstCollideObject_ *p_stCollObject;
    struct GLI_tdstDataOfElement_ *p_stDataOfElement;
    struct MTH3D_tdstVector_ stNormal;

    if (HIE_bIntersectSegmentWithSuperObject(_p_stVertexA, _p_stVectAB, hSprObj, aDEF_stIntersInfo) > 0)
    {
        p_stCollObject = aDEF_stIntersInfo[0].hCollideObject;
        p_stDataOfElement = &aDEF_stIntersInfo[0].stPickedObject.aDEF_stDataOfElement[0];
        if (HIE_fn_ulGetSuperObjectType(aDEF_stIntersInfo[0].hSprObject) & 0x67A)
            *_p_hSprObjHit = aDEF_stIntersInfo[0].hSprObject;
        else
            *_p_hSprObjHit = NULL;
        MTH3D_M_vCopyVector(_p_stHit, &p_stDataOfElement->stHit);
        if (p_stCollObject->d_xListOfElementsTypes[p_stDataOfElement->xElements] == 7)
        {
            struct MTH3D_tdstVector_ stSphereCenter;
            struct COL_tdstElementSpheres_ *p_stElementSpheres = (struct COL_tdstElementSpheres_ *)p_stCollObject->d_stListOfElements[p_stDataOfElement->xElements];

            MAT_fn_vApplyOnVertex(&stSphereCenter, HIE_fn_hGetSuperObjectGlobalMatrix(*_p_hSprObjHit), &p_stCollObject->d_stListOfPoints[p_stElementSpheres->d_stListOfSpheres[p_stDataOfElement->xIndexOfFace].xCenterPoint]);
            MTH3D_M_vSubVector(_p_stNormal, _p_stHit, &stSphereCenter);
            MTH3D_M_vNormalizeVector(_p_stNormal, _p_stNormal);
        }
        else
        {
            COL_vGetNormalOfGeometricObjectElement(p_stCollObject, p_stDataOfElement->xElements, p_stDataOfElement->xIndexOfFace, &stNormal);
            MAT_fn_vApplyOnVector(_p_stNormal, HIE_fn_hGetSuperObjectGlobalMatrix(*_p_hSprObjHit), &stNormal);
            MTH3D_M_vNormalizeVector(_p_stNormal, _p_stNormal);
        }
        if (_p_hColMat)
        {
            struct GMT_tdstGameMaterial_ *hMaterial = NULL;

            COL_vGetGameMaterialOfIndexedTriangles(p_stCollObject, p_stDataOfElement->xElements, &hMaterial);
            if (hMaterial)
                *_p_hColMat = GMT_fn_hGetCollideMaterial(hMaterial);
        }
        return 1;
    }
    return 0;
}

char HIE_cDetectObjectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_ *p_stVertexA, struct MTH3D_tdstVector_ *p_stVectAB, struct HIE_tdstSuperObject_ *_hSprObj, char cTypeOfSearch, int *a_lHandleOnResult, short *p_NbOfObjectsFound)
{
    static void *hBoundingSphere;
    static void *hParallelBox;
    static ACP_tdxHandleOfObject hSentGeometricObject;
    static struct COL_tdstCollideObject_ *hSentCollideObject;
    static struct MTH3D_tdstVector_ *p_stTranslation;
    static unsigned char bBoxBoundingVolume;
    static struct MTH3D_tdstVector_ stMinPoint;
    static struct MTH3D_tdstVector_ stMaxPoint;
    static unsigned char bIntersect;
    static long lType;
    static struct MTH3D_tdstVector_ stVertexALocal, stVectAB;
    static struct MAT_tdstTransformation_ stInvMatrix;
    void *hCollSet;
    struct HIE_tdstSuperObject_ *hChild;
    GLI_tdstPickedObject stPickedObject;
    int a_lTempHandleOnResult[50];

    *p_NbOfObjectsFound = 0;
    hBoundingSphere = NULL;
    hParallelBox = NULL;
    hSentGeometricObject = NULL;
    hSentCollideObject = NULL;
    if (HIE_fn_SO_bIsHidden(_hSprObj) && HIE_fn_SO_bIsNotPickable(_hSprObj))
        return 0;
    p_stTranslation = (struct MTH3D_tdstVector_ *)&_hSprObj->hGlobalMatrix->stTransformMatrix.stCol_3;
    bBoxBoundingVolume = (unsigned char)(_hSprObj->ulFlags & 0x10);
    if (bBoxBoundingVolume)
    {
        hParallelBox = _hSprObj->hVisualBoundingVolume;
        if (hParallelBox)
        {
            struct MTH3D_tdstVector_ *p_stMinPoint;
            struct MTH3D_tdstVector_ *p_stMaxPoint;

            p_stMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
            MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint, p_stTranslation);
            MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint, p_stTranslation);
        }
    }
    else
        hBoundingSphere = _hSprObj->hVisualBoundingVolume;
    if (!hBoundingSphere && !hParallelBox)
        bIntersect = 1;
    else if (!bBoxBoundingVolume)
        bIntersect = fn_bDetectIntersectSegmentWithBoundingSphere(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), p_stVertexA, p_stVectAB, hBoundingSphere);
    else
        bIntersect = INT_fn_bDetectIntersectSegmentWithBox(p_stVertexA, p_stVectAB, &stMinPoint, &stMaxPoint, NULL);
    if (bIntersect)
    {
        lType = HIE_fn_ulGetSuperObjectType(_hSprObj);
        if (lType & 0x600)
        {
            hSentGeometricObject = NULL;
            hSentCollideObject = NULL;
        }
        else if (lType & 0x18)
        {
            hSentGeometricObject = HIE_M_hGetGeoOfVisualSet(PO_fn_hGetVisualSet(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            hSentCollideObject = NULL;
        }
        else if (lType & 0x60)
        {
            hCollSet = PO_fn_hGetCollideSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            hSentCollideObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        }
        else if (lType == 2)
        {
            hSentGeometricObject = NULL;
            hSentCollideObject = fn_hMakeOneObjectFromManyZdx(3, _hSprObj);
        }
        if (hSentGeometricObject || hSentCollideObject)
        {
            if (HIE_fn_SO_bHasNoTransformationMatrix(_hSprObj))
            {
                MTH3D_M_vSubVector(&stVertexALocal, p_stVertexA, p_stTranslation);
                MTH3D_M_vCopyVector(&stVectAB, p_stVectAB);
            }
            else
            {
                MAT_fn_vInvert(&stInvMatrix, _hSprObj->hGlobalMatrix);
                MAT_fn_vApplyOnVertex(&stVertexALocal, &stInvMatrix, p_stVertexA);
                MAT_fn_vApplyOnVector(&stVectAB, &stInvMatrix, p_stVectAB);
            }
            if (hSentCollideObject && PIC_bIntersectSegmentWithGeometricObject(&stVertexALocal, &stVectAB, (ACP_tdxHandleOfObject)hSentCollideObject, &stPickedObject))
            {
                if (cTypeOfSearch == 0)
                {
                    *a_lHandleOnResult = (int)hSentCollideObject;
                    *p_NbOfObjectsFound = 1;
                    return 1;
                }
                else if (*p_NbOfObjectsFound < 50)
                {
                    a_lHandleOnResult[*p_NbOfObjectsFound] = (int)hSentCollideObject;
                    (*p_NbOfObjectsFound)++;
                }
            }
            if (hSentCollideObject && INT_fn_bDetectIntersectSegmentWithFaceOfCollideObject(&stVertexALocal, &stVectAB, hSentCollideObject))
            {
                if (cTypeOfSearch == 0)
                {
                    *a_lHandleOnResult = (int)hSentCollideObject;
                    *p_NbOfObjectsFound = 1;
                    return 2;
                }
            }
        }
    }
    if (bIntersect || HIE_fn_SO_bCheckChildren(_hSprObj))
    {
        for (hChild = _hSprObj->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        {
            if (HIE_fn_ulGetSuperObjectType(hChild) != 2)
            {
                char cTempResult;
                short TempNb;
                short i;

                cTempResult = HIE_cDetectObjectIntersectSegmentWithSuperObject(p_stVertexA, p_stVectAB, hChild, cTypeOfSearch, a_lTempHandleOnResult, &TempNb);
                if (cTypeOfSearch == 0)
                {
                    if (cTempResult != 0)
                    {
                        *a_lHandleOnResult = a_lTempHandleOnResult[0];
                        return cTempResult;
                    }
                }
                else
                {
                    for (i = 0; i < TempNb; i++)
                    {
                        if (*p_NbOfObjectsFound < 50)
                        {
                            a_lHandleOnResult[*p_NbOfObjectsFound] = a_lTempHandleOnResult[i];
                            (*p_NbOfObjectsFound)++;
                        }
                        else
                            break;
                    }
                }
            }
        }
    }
    if (cTypeOfSearch == 0)
    {
        *a_lHandleOnResult = 0;
        *p_NbOfObjectsFound = 0;
        return 0;
    }
    return 3;
}

ACP_tdxBool HIE_bDetectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_ *p_stVertexA, struct MTH3D_tdstVector_ *p_stVectAB, struct HIE_tdstSuperObject_ *_hSprObj)
{
    short NumberOfObjectsFound = 0;
    long lResult;

    return (ACP_tdxBool)(HIE_cDetectObjectIntersectSegmentWithSuperObject(p_stVertexA, p_stVectAB, _hSprObj, 0, &lResult, &NumberOfObjectsFound) != 0);
}

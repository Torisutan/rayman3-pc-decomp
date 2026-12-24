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

float COL_fn_xGetRadiusOfBoundingSphere(void *_hSphere);
float MAT_fn_xGetMaxScale(struct MAT_tdstTransformation_ *_hTransform);

__inline struct MAT_tdstTransformation_* HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_* hSuperObj);

#define MTH3D_M_vNormalizeVector(p_stVector) \
    { \
        float xNorm = MTH3D_M_xNorm3((p_stVector)->xX, (p_stVector)->xY, (p_stVector)->xZ); \
        if (xNorm != 0.0f) \
            MTH3D_M_vMulScalarVector(p_stVector, 1.0f / xNorm, p_stVector); \
    }

short fn_xIntersectSegmentWithRepositioningSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstPickInfo_* p_stPickInfo, short* p_xNbPickInfo);

__inline struct MAT_tdstTransformation_* HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_* hSuperObj)
{
    return hSuperObj->hGlobalMatrix;
}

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

ACP_tdxBool HIE_bDetectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_ *p_stVertexA, struct MTH3D_tdstVector_ *p_stVectAB, struct HIE_tdstSuperObject_ *_hSprObj)
{
    short NumberOfObjectsFound = 0;
    long lResult;

    return (ACP_tdxBool)(HIE_cDetectObjectIntersectSegmentWithSuperObject(p_stVertexA, p_stVectAB, _hSprObj, 0, &lResult, &NumberOfObjectsFound) != 0);
}

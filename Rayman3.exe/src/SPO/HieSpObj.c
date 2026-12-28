#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "IPO.h"
#include "IPT.h"
#include "PO.h"
#include "MEC.h"
#include "HMU.h"
#include "LST.h"
#include "SPO.h"
#include "GLI.h"

unsigned char g_ucContext = 0;
int HIE_g_lNbMatrixInStack = 0;
short g_xFixIndex = 0;
short g_xFixIndexSave = 0;
int gd_hFixSPOSave[32];
int HIE_gs_lCurrentFrame;
struct MAT_tdstTransformation_* g_pstMatrix;
unsigned char gd_ucContextOfSPOSave[32];

#define HIE_M_vInvalidateOneGlobalMatrix(p_stSprObj) \
    if ((p_stSprObj)->lLastComputeFrame != -1) { \
        if (HIE_gs_lCurrentFrame != 0) \
            (p_stSprObj)->lLastComputeFrame = HIE_gs_lCurrentFrame - 1; \
        else \
            (p_stSprObj)->lLastComputeFrame = HIE_gs_lCurrentFrame - 2; \
    }

unsigned char HIE_fn_bIsSuperObjectValid(struct HIE_tdstSuperObject_* hSuperObject)
{
    return hSuperObject != NULL;
}

void HIE_fn_vSetSuperObjectObjectAndType(struct HIE_tdstSuperObject_ *_hSprObj,
                                         void *_hObj,
                                         unsigned long _ulType)
{

    if (_hObj == NULL)
        _ulType = HIE_C_ulSuperObject;

    HIE_M_vSetSuperObjectMember(_hSprObj, ulTypeOfLinkedObject, _ulType);
    HIE_M_vSetSuperObjectMember(_hSprObj, hLinkedObject.p_Void, _hObj);
}

struct HIE_tdstSuperObject_* HIE_fn_hGetElementFormFixViewport(ACP_tdxIndex xIndex)
{
    if (xIndex < g_xFixIndex) {
        return (struct HIE_tdstSuperObject_*)gd_hFixSPO[xIndex];
    }
    return NULL;
}

void HIE_fn_SO_vSetSuperimposedFlag(struct HIE_tdstSuperObject_* _hSO)
{
    if ((_hSO->ulFlags & 0x20) != 0x20) {
        _hSO->ulFlags |= 0x21;
        if (g_xFixIndex < 0x20) {
            gd_hFixSPO[g_xFixIndex] = (int)_hSO;
            g_xFixIndex++;
        }
    }
}

void HIE_fn_SO_vClearSuperimposedFlag(struct HIE_tdstSuperObject_ *_hSO)
{
    short xIndex;

    if ((_hSO->ulFlags & HIE_C_Flag_ulSuperimposed) != HIE_C_Flag_ulSuperimposed)
    {
        return;
    }

    _hSO->ulFlags &= ~(HIE_C_Flag_ulSuperimposed | HIE_C_Flag_ulNotPickable);

    if (g_xFixIndex == 0)
    {
        return;
    }

    for (xIndex = 0; xIndex < HIE_C_MaxNumberOfSPOInTheFix; xIndex++)
    {
        if (gd_hFixSPO[xIndex] == _hSO)
        {
            g_xFixIndex--;
            if (g_xFixIndex != 0)
            {
                gd_hFixSPO[xIndex] = gd_hFixSPO[g_xFixIndex];
            }
            gd_hFixSPO[g_xFixIndex] = NULL;
            break;
        }
    }
}

void HIE_fn_SO_vSetOutLineMode(struct HIE_tdstSuperObject_* _hSO, unsigned char bMode, unsigned int ulColor)
{
    if (bMode != 0) {
        _hSO->ulFlags |= 0x80000;
    } else {
        _hSO->ulFlags &= ~0x80000;
    }
    _hSO->ulOutlineColor = ulColor;
}

void HIE_fn_SO_SetSuperImposedClipping(struct HIE_tdstSuperObject_* _hSO, int _lTop, int _lLeft, int _lBottom, int _lRight)
{
    if ((_hSO->ulFlags & 0x20) == 0x20) {
        _hSO->ulFlags |= 0x40000;
        GAM_fn_vSetFixClippingCoordinates(_lTop, _lLeft, _lBottom, _lRight);
    }
}

void HIE_fn_SO_UnsetSuperImposedClipping(struct HIE_tdstSuperObject_* _hSO)
{
    _hSO->ulFlags &= ~0x40000;
}

void HIE_fn_SO_SwitchSuperImposedTab(int lParam)
{
    int i;

    if (lParam) {
        if (g_xFixIndex) {
            for (i = 0; i < g_xFixIndex; i++) {
                gd_hFixSPOSave[g_xFixIndexSave++] = gd_hFixSPO[i];
                gd_ucContextOfSPOSave[i] = g_ucContext;
            }
            g_xFixIndex = 0;
        }
        g_ucContext++;
    } else {
        g_ucContext--;
        if (g_xFixIndexSave) {
            g_xFixIndex = 0;
            while (g_xFixIndexSave > 0 && gd_ucContextOfSPOSave[g_xFixIndexSave - 1] == g_ucContext) {
                if (fn_ucStdGameCheckValidity((struct HIE_tdstSuperObject_*)gd_hFixSPOSave[g_xFixIndexSave - 1])) {
                    gd_hFixSPO[g_xFixIndex] = gd_hFixSPOSave[g_xFixIndexSave - 1];
                    g_xFixIndex++;
                }
                g_xFixIndexSave--;
            }
        }
    }
}

void HIE_fn_vSetSuperObjectExcluLight(struct HIE_tdstSuperObject_ *_hSprObj,
                                      unsigned char _bExcluLight)
{
    if (_bExcluLight != 0)
    {
        _hSprObj->ulFlags |= HIE_C_Flag_ExcluLight;
    }
    else
    {
        _hSprObj->ulFlags &= ~HIE_C_Flag_ExcluLight;
    }
}

void HIE_fn_vIsolate(struct HIE_tdstSuperObject_* _hSprObj)
{
    LST2_M_DynamicIsolate(_hSprObj);
}

struct HIE_tdstSuperObject_* HIE_fn_p_stCreateSuperObjectTab(int lSize)
{
    struct HIE_tdstSuperObject_* hNewSuperObjectTab;
    struct HIE_tdstSuperObject_* hNewSuperObject;
    int lIndex;

    hNewSuperObjectTab = (struct HIE_tdstSuperObject_*)HMU_fn_p_vMalloc(lSize * sizeof(struct HIE_tdstSuperObject_), 0);
    for (lIndex = 0, hNewSuperObject = hNewSuperObjectTab; lIndex < lSize; lIndex++, hNewSuperObject++)
    {
        LST2_M_DynamicInitAnchor(hNewSuperObject);
        LST2_M_DynamicInitElement(hNewSuperObject);
        HIE_fn_vSetSuperObjectObjectAndType(hNewSuperObject, NULL, 0);
        hNewSuperObject->hVisualBoundingVolume = NULL;
        hNewSuperObject->hCollideBoundingVolume = NULL;
        hNewSuperObject->lDrawModeMask = GLI_C_lAllIsEnable;
        hNewSuperObject->ulFlags = 0;
        hNewSuperObject->hGlobalMatrix = GEO_fn_hCreateMatrix();
        MAT_fn_vSetIdentity(hNewSuperObject->hGlobalMatrix);
        hNewSuperObject->lLastComputeFrame = 0;
        HIE_fn_vInvalidateOneGlobalMatrix(hNewSuperObject);
        MTH3D_M_vNullVector(&hNewSuperObject->stSemiLookAtVector);
        hNewSuperObject->fTransparenceLevel = 255.0f;
        HIE_fn_vSetSuperObjectExcluLight(hNewSuperObject, 0);
        hNewSuperObject->lDisplayPrioriry = 0;
        hNewSuperObject->ulOutlineColor = 0;
        hNewSuperObject->bIsSPO = 0;
        hNewSuperObject->lIL_Status = 0;
        MTH3D_M_vNullVector(&hNewSuperObject->stIL_AmbientColor);
        MTH3D_M_vNullVector(&hNewSuperObject->stIL_ParallelDirection);
        MTH3D_M_vNullVector(&hNewSuperObject->stIL_ParallelColor);
        hNewSuperObject->ucSuperImposedOnWhichViewport = 0;
    }
    return hNewSuperObjectTab;
}

struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectNextBrother(struct HIE_tdstSuperObject_* _hSprObj)
{
    if (HIE_fn_bIsSuperObjectValid(_hSprObj))
        return _hSprObj->hNextBrotherDyn;

    return _hSprObj;
}

struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectPrevBrother(struct HIE_tdstSuperObject_* _hSprObj)
{
    if (HIE_fn_bIsSuperObjectValid(_hSprObj))
        return _hSprObj->hPrevBrotherDyn;

    return _hSprObj;
}

void HIE_fn_vRecUpdateGlobalMatrix(struct HIE_tdstSuperObject_* hSO)
{
    struct HIE_tdstSuperObject_* hFather;

    hFather = hSO->hFatherDyn;
    if (hFather)
    {
        HIE_fn_vRecUpdateGlobalMatrix(hFather);
        MAT_fn_vCompose(hFather->hGlobalMatrix, g_pstMatrix, hFather->hLocalMatrix);
        g_pstMatrix = hFather->hGlobalMatrix;
    }
}

void HIE_fn_vUpdateGlobalMatrix(struct HIE_tdstSuperObject_* hSO)
{
    g_pstMatrix = HIE_g_a_hMatrixStack[0];
    HIE_fn_vRecUpdateGlobalMatrix(hSO);
    MAT_fn_vCompose(hSO->hGlobalMatrix, g_pstMatrix, hSO->hLocalMatrix);
}

struct HIE_tdstSuperObject_* HIE_fn_hGetChildNumber(struct HIE_tdstSuperObject_* _hParent, int _lNumber)
{
    short i;
    struct HIE_tdstSuperObject_* hChild;
    LST2_M_DynamicGetElementNumber(_hParent, hChild, _lNumber, i);

    return hChild;
}

void HIE_fn_vInvalidateAllGlobalMatrices(void)
{
    HIE_gs_lCurrentFrame++;
    if (HIE_gs_lCurrentFrame == -1)
        HIE_gs_lCurrentFrame++;
}

void HIE_fn_vInvalidateOneGlobalMatrix(struct HIE_tdstSuperObject_* _hSprObj)
{
    if (_hSprObj->lLastComputeFrame != -1) {
        if (HIE_gs_lCurrentFrame != 0)
            _hSprObj->lLastComputeFrame = HIE_gs_lCurrentFrame - 1;
        else
            _hSprObj->lLastComputeFrame = HIE_gs_lCurrentFrame - 2;
    }
}

void HIE_fn_vInitGlobalMatrixFrameCounter(int lValue)
{
    if (lValue != -1)
        HIE_gs_lCurrentFrame = lValue;
    else
        HIE_gs_lCurrentFrame = lValue + 1;
}

void HIE_fn_vPushMatrix(struct HIE_tdstSuperObject_ *hSprObj)
{
    if (HIE_fn_bIsGlobalMatrixValid(hSprObj))
    {
        HIE_fn_bStoreMatrix(hSprObj->hGlobalMatrix);
    }
    else
    {
        POS_fn_vMulMatrixMatrix(
            (struct MAT_tdstTransformation_ *)hSprObj->hGlobalMatrix,
            (struct MAT_tdstTransformation_ *)HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1],
            (struct MAT_tdstTransformation_ *)hSprObj->hLocalMatrix);
        HIE_fn_bStoreMatrix(hSprObj->hGlobalMatrix);
        HIE_fn_vValidateGlobalMatrix(hSprObj);
    }
}

void HIE_fn_vPushOnCameraMatrixStack(struct HIE_tdstSuperObject_ *_hSprObj)
{
    HIE_fn_bPushOnCameraMatrixStack(_hSprObj->hLocalMatrix);
}

void HIE_fn_vComputeNewRelativeMatrix(struct HIE_tdstSuperObject_* _hSprObj)
{
    struct MAT_tdstTransformation_ stLocalMatrix;
    MAT_fn_vInvert(&stLocalMatrix, _hSprObj->hFatherDyn->hGlobalMatrix);
    MAT_fn_vCompose(_hSprObj->hLocalMatrix, &stLocalMatrix, _hSprObj->hGlobalMatrix);
}

void HIE_fn_vChangeFather(struct HIE_tdstSuperObject_ *_hSprObj,
                          struct HIE_tdstSuperObject_ *_hNewFather,
                          unsigned char _bAtHead)
{

    HIE_M_vIsolate(_hSprObj);
    if (_bAtHead)
    {
        HIE_M_vAddHead(_hNewFather, _hSprObj);
    }
    else
    {
        HIE_M_vAddTail(_hNewFather, _hSprObj);
    }
    HIE_fn_vComputeNewRelativeScaleMatrix(_hSprObj);
}

void HIE_fn_vRefreshHierarchy(struct HIE_tdstSuperObject_ *_hSprObj)
{
    struct HIE_tdstSuperObject_ *hChild;

    HIE_fn_vPushMatrix(_hSprObj);
    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vRefreshHierarchy(hChild);
    HIE_fn_bPopMatrix();
}

void HIE_fn_vInvalidateHierarchy(struct HIE_tdstSuperObject_* _hSprObj)
{
    struct HIE_tdstSuperObject_* hChild;

    HIE_fn_vInvalidateOneGlobalMatrix(_hSprObj);
    for (hChild = _hSprObj->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vInvalidateHierarchy(hChild);
}

void HIE_fn_vApplyFunctionOnHierarchy(struct HIE_tdstSuperObject_ *_hSprObj, void (*_fn_vApplyFunction)(struct HIE_tdstSuperObject_ *))
{
    struct HIE_tdstSuperObject_ *hChild;

    _fn_vApplyFunction(_hSprObj);
    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vApplyFunctionOnHierarchy(hChild, _fn_vApplyFunction);
}

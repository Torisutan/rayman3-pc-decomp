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

#define HIE_M_vInvalidateOneGlobalMatrix(p_stSprObj) \
    if ((p_stSprObj)->lLastComputeFrame != -1) { \
        if (HIE_gs_lCurrentFrame != 0) \
            (p_stSprObj)->lLastComputeFrame = HIE_gs_lCurrentFrame - 1; \
        else \
            (p_stSprObj)->lLastComputeFrame = HIE_gs_lCurrentFrame - 2; \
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

struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectPrevBrother(struct HIE_tdstSuperObject_* _hSprObj)
{
    if ((unsigned char)(_hSprObj != NULL)) return _hSprObj->hPrevBrotherDyn;

    return _hSprObj; }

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

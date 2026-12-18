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
#include "SPO.h"

#define HIE_M_vInvalidateOneGlobalMatrix(p_stSprObj) \
    if ((p_stSprObj)->lLastComputeFrame != -1) { \
        if (HIE_gs_lCurrentFrame != 0) \
            (p_stSprObj)->lLastComputeFrame = HIE_gs_lCurrentFrame - 1; \
        else \
            (p_stSprObj)->lLastComputeFrame = HIE_gs_lCurrentFrame - 2; \
    }

struct HIE_tdstSuperObject_* HIE_fn_hGetElementFormFixViewport(short xIndex)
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

void HIE_fn_vIsolate(struct HIE_tdstSuperObject_* _hSprObj)
{
    if (_hSprObj->hNextBrotherDyn) {
        _hSprObj->hNextBrotherDyn->hPrevBrotherDyn = _hSprObj->hPrevBrotherDyn;
    }
    if (_hSprObj->hPrevBrotherDyn) {
        _hSprObj->hPrevBrotherDyn->hNextBrotherDyn = _hSprObj->hNextBrotherDyn;
    }
    if (_hSprObj->hFatherDyn) {
        _hSprObj->hFatherDyn->lNumberOfElementsDyn--;
        if (_hSprObj->hFatherDyn->hFirstElementDyn == _hSprObj) {
            _hSprObj->hFatherDyn->hFirstElementDyn = _hSprObj->hNextBrotherDyn;
        }
        if (_hSprObj->hFatherDyn->hLastElementDyn == _hSprObj) {
            _hSprObj->hFatherDyn->hLastElementDyn = _hSprObj->hPrevBrotherDyn;
        }
    }
    _hSprObj->hNextBrotherDyn = NULL;
    _hSprObj->hPrevBrotherDyn = NULL;
    _hSprObj->hFatherDyn = NULL;
}

struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectPrevBrother(struct HIE_tdstSuperObject_* _hSprObj)
{
    if ((unsigned char)(_hSprObj != NULL)) return _hSprObj->hPrevBrotherDyn;

    return _hSprObj; }

struct HIE_tdstSuperObject_* HIE_fn_hGetChildNumber(struct HIE_tdstSuperObject_* _hParent, int _lNumber)
{
    short i;
    struct HIE_tdstSuperObject_* hChild;
    for (i = 0, hChild = _hParent->hFirstElementDyn; i < _lNumber; i++, hChild = hChild->hNextBrotherDyn) ;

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

void HIE_fn_vComputeNewRelativeMatrix(struct HIE_tdstSuperObject_* _hSprObj)
{
    struct MAT_tdstTransformation_ stLocalMatrix;
    MAT_fn_vInvert(&stLocalMatrix, _hSprObj->hFatherDyn->hGlobalMatrix);
    MAT_fn_vCompose(_hSprObj->hLocalMatrix, &stLocalMatrix, _hSprObj->hGlobalMatrix);
}

void HIE_fn_vInvalidateHierarchy(struct HIE_tdstSuperObject_* _hSprObj)
{
    struct HIE_tdstSuperObject_* hChild;

    HIE_fn_vInvalidateOneGlobalMatrix(_hSprObj);
    for (hChild = _hSprObj->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vInvalidateHierarchy(hChild);
}

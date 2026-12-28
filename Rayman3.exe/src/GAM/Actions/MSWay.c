#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "ERM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "PO.h"
#include "SCT.h"

#define MSWay_M_vDesinitPath(_hWay)                                            \
    {                                                                          \
        struct tdstMSWay_* _hMacroWay = (_hWay);                                      \
        if (_hMacroWay)                                                        \
        {                                                                      \
            if (fn_bScriptTransitionDeallocationCondition())                   \
            {                                                                  \
                if (_hMacroWay->m_hPath)                                       \
                    WPG_fn_vDestroy(_hMacroWay->m_hPath);                      \
            }                                                                  \
            _hMacroWay->m_hPath = NULL;                                        \
            _hMacroWay->m_lIndex = -1;                                         \
            _hMacroWay->m_bIsCircular = 0;                                     \
        }                                                                      \
    }

struct tdstMSWay_* __cdecl fn_h_MSWayRealAlloc(void);

unsigned int fn_ulMSSoundSizeOf(void)
{
    return(sizeof(struct tdstMSSound_));
}

void fn_vMSWayAlloc(struct tdstEngineObject_ *p_stObject)
{
  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  if (MSWAY_M_hGetMSWayFromEngineObject(p_stObject)!=MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

  MSWAY_M_hGetMSWayFromEngineObject(p_stObject) = fn_h_MSWayRealAlloc();
}

struct tdstMSWay_* __cdecl fn_h_MSWayRealAlloc(void)
{
    struct tdstMSWay_* h_MSWay;

    h_MSWay = (struct tdstMSWay_*)M_p_GameMallocInHLM(fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(h_MSWay);

    return(h_MSWay);
}

void fn_vMSWayFree(struct tdstEngineObject_ *p_stObject)
{
  struct tdstMSWay_* hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}

void fn_vMSWayDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
  struct tdstMSWay_* hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}

void fn_vMSWayInit(struct tdstEngineObject_* p_stObject)
{
    struct tdstMSWay_* hMSWay;

    fn_vPushAllocModeAccordingToEngineObject(p_stObject);

    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    hMSWay = p_stObject->h_MSWay;
    if (!hMSWay) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    MSWay_fn_vInitPath(hMSWay);

    GAM_fn_vPopAllocMode();
}

void __cdecl fn_vMSWayCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    MSWay_fn_vDesinitPath(_p_stObjectDest->h_MSWay);

    memcpy(_p_stObjectDest->h_MSWay, _p_stObjectSrc->h_MSWay, fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(_p_stObjectDest->h_MSWay);
}

void MSWay_fn_vInitPath(struct tdstMSWay_* hWay)
{
    MSWay_fn_vDesinitPath(hWay);
}

void MSWay_fn_vDesinitPath(struct tdstMSWay_* hWay)
{
    if (hWay)
    {

        if (fn_bScriptTransitionDeallocationCondition())
        {
            if (hWay->m_hPath)
            {

                WPG_fn_vDestroy(hWay->m_hPath);
            }
        }
        hWay->m_hPath = NULL;
        hWay->m_lIndex = -1;
        hWay->m_bIsCircular = 0;
    }
}

void MSWay_fn_vSetPath(struct tdstMSWay_* hWay, struct WP_tdstGraph_* hPath, char _bIsCircular)
{
    if ((hWay != 0) && (hPath != 0)) {
        if (hWay->m_hPath != 0) {
            WPG_fn_vDestroy(hWay->m_hPath);
        }
        hWay->m_hPath = hPath;
        hWay->m_lIndex = 0;
        hWay->m_bIsCircular = _bIsCircular;
    }
}

int MSWay_fn_lGetNumberWayPointInPath(struct tdstMSWay_* hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
    }
    return -1;
}

int MSWay_fn_lGetCurrentIndexInPath(struct tdstMSWay_* hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return hWay->m_lIndex;
    }
    return -1;
}

int MSWay_fn_lGetLastIndexInPath(struct tdstMSWay_* hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn - 1;
    }
    return -1;
}

int MSWay_fn_lGetFirstIndexInPath(struct tdstMSWay_* hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return 0;
    }
    return -1;
}

int MSWay_fn_lSetCurrentIndexInPath(struct tdstMSWay_* hWay, int _lIndex)
{
    int lNbOfElts;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            _lIndex %= lNbOfElts;
            if (_lIndex < 0)
                _lIndex += lNbOfElts;
        }
        if (_lIndex >= lNbOfElts)
            _lIndex = lNbOfElts - 1;
        if (_lIndex < 0)
            _lIndex = 0;
        hWay->m_lIndex = _lIndex;
        return hWay->m_lIndex;
    }
    return -1;
}

int MSWay_fn_lLookForWPInMSWay(struct tdstMSWay_* _hWay, struct WP_tdstWayPoint_* _hWayPoint)
{
{
    int lNbOfElts;
    int iIndex;
    struct WP_tdstGraphNode_* hElement;
    if ((_hWay != NULL) && (_hWay->m_hPath != NULL))
    {
        lNbOfElts = _hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        LST2_M_DynamicForEachElementOf(&_hWay->m_hPath->m_hListOfNode, hElement, iIndex)
        {
            if (_hWayPoint == hElement->m_hWayPoint)
                return lNbOfElts - iIndex - 1;
        }
    }
    return -1;
}
}

int MSWay_fn_lIncrementCurrentIndexInPath(struct tdstMSWay_* hWay, int iStep)
{
    int lNbOfElts;

    if (hWay == NULL)
        return -1;

    if (hWay->m_hPath != NULL)
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            hWay->m_lIndex += iStep;
            hWay->m_lIndex %= lNbOfElts;
            if (hWay->m_lIndex < 0)
                hWay->m_lIndex += lNbOfElts;
            return hWay->m_lIndex;
        }

        if ((hWay->m_lIndex + iStep >= 0) && (hWay->m_lIndex + iStep < lNbOfElts))
        {
            hWay->m_lIndex += iStep;
            return hWay->m_lIndex;
        }
    }

    return -1;
}

struct WP_tdstWayPoint_* MSWay_fn_hGetWayPointOfPath(struct tdstMSWay_* hWay, int iIndex)
{
    int lNbOfElts;
    struct WP_tdstGraphNode_* hElement;
    int i;
    int k;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            if (lNbOfElts == 0)
                return NULL;
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        else
        {
            if ((iIndex < 0) || (iIndex >= lNbOfElts))
                return NULL;
        }
        k = lNbOfElts - iIndex - 1;
        LST2_M_DynamicGetElementNumber(&hWay->m_hPath->m_hListOfNode, hElement, k, i);
        return hElement->m_hWayPoint;
    }
    return NULL;
}

unsigned int MSWay_fn_ulGetCapsForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex)
{
    int lNbOfElts;
    unsigned int ulNewCaps;
    struct WP_tdstWayPoint_* hWayPoint2;
    struct WP_tdstWayPoint_* hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return (WPG_fn_lGetLinkCapabilities(hWay->m_hPath, hWayPoint1, hWayPoint2, &ulNewCaps) == -1) ? 0 : ulNewCaps;
            }
        }
    }
    return 0;
}

int MSWay_fn_lChangeCapsForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex, unsigned int ulNewCaps, int lValue)
{
    int lNbOfElts;
    struct WP_tdstWayPoint_* hWayPoint2;
    struct WP_tdstWayPoint_* hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return WPG_fn_lChangeLinkCapabilities(hWay->m_hPath, hWayPoint1, hWayPoint2, ulNewCaps, lValue);
            }
        }
    }
    return -1;
}

int MSWay_fn_lGetWeightForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex)
{
    int lNbOfElts;
    int lValue;
    struct WP_tdstWayPoint_* hWayPoint2;
    struct WP_tdstWayPoint_* hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return (WPG_fn_lGetLinkWeight(hWay->m_hPath, hWayPoint1, hWayPoint2, &lValue) == -1) ? 0 : lValue;
            }
        }
    }
    return 0;
}

int MSWay_fn_lChangeWeightForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex, int lWeight)
{
    int lNbOfElts;
    struct WP_tdstWayPoint_* hWayPoint2;
    struct WP_tdstWayPoint_* hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return WPG_fn_lChangeLinkWeight(hWay->m_hPath, hWayPoint1, hWayPoint2, lWeight);
            }
        }
    }
    return -1;
}

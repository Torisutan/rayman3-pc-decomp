#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "HMU.h"
#include "LST.h"
#include "LDR/Specif/u_string.h"

void WPG_fn_vClearAllocMode(void);
int WPG_fn_lGetArcCapabilities(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, unsigned int* p_ulCapability);
int WPG_fn_lChangeArcWeight(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, int lWeight);
int WPG_fn_lGetArcWeight(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, int* p_lWeight);
int WPG_fn_lNumberOfWaypointOfGraph(struct WP_tdstGraph_* hGraph);
struct WP_tdstWayPoint_* WPG_fn_hGetWaypointOfGraph(struct WP_tdstGraph_* hGraph, int iIndex, int* _plTypeOfWP);
struct WP_tdstGraphNode_* WPG_fn_hCreateNode(struct WP_tdstWayPoint_* hWayPoint, int lTypeOfWP);
void WPG_fn_vDestroyNode(struct WP_tdstGraphNode_* hNode);
void WPG_fn_vAddArc(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, unsigned int ulCapability, int lWeight);
int WPG_fn_lChangeArcCapabilities(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, unsigned int ulCapability, int lValue);
struct WP_tdstListOfArc_* WPARCLST_fn_hInit(void);

struct WP_tdstGraph_* WPG_fn_hCreateGraph(char *_szName, char *_szOwner)
{
    struct WP_tdstGraph_* hGraph;

    WPG_fn_vSetAllocMode();
    hGraph = (struct WP_tdstGraph_*)HMU_fn_p_vMalloc(sizeof(struct WP_tdstGraph_), 1);
    if (hGraph != NULL)
    {
        LST2_M_DynamicInitAnchor(&hGraph->m_hListOfNode);
    }
    WPG_fn_vClearAllocMode();
    return hGraph;
}

void WPG_fn_vClearAllocMode(void)
{
    GAM_fn_vPopAllocMode();
}

void WPG_fn_vDestroy(struct WP_tdstGraph_* hGraph)
{
    struct WP_tdstGraphNode_ *hElement, *hNextElement;
    int i;

    if (!fn_bScriptTransitionDeallocationCondition())
        return;

    WPG_fn_vSetAllocMode();
    LST2_M_DynamicForEachMovingElementOf(&hGraph->m_hListOfNode, hElement, hNextElement, i)
    {
        LST2_M_DynamicIsolate(hElement);
        WPG_fn_vDestroyNode(hElement);
    }
    HMU_fn_vFree((void **)&hGraph, 1);
    hGraph = NULL;
    WPG_fn_vClearAllocMode();
}

long __cdecl WPG_fn_lAddWayPoint(struct WP_tdstGraph_* _hGraph, struct WP_tdstWayPoint_* _hWayPoint, long _lTypeOfWP)
{
    struct WP_tdstGraphNode_* hNewNode;

    if (_hGraph && _hWayPoint) {
        hNewNode = WPG_fn_hCreateNode(_hWayPoint, _lTypeOfWP);
        LST2_M_DynamicAddTail(&_hGraph->m_hListOfNode, hNewNode);
        return (0);
    }
    return (-1);
}

int WPG_fn_lAddArcToWayPoint(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, int lWeight, unsigned int ulCapability)
{
    struct WP_tdstGraphNode_* hDstNode;
    struct WP_tdstGraphNode_* hSrcNode;

    if ((hGraph != NULL) && (hSrcWayPoint != NULL) && (hDstWayPoint != NULL))
    {
        hDstNode = hGraph->m_hListOfNode.hFirstElementDyn;
        while (hDstNode != NULL)
        {
            if (hDstNode->m_hWayPoint == hDstWayPoint) { break; }
            hDstNode = hDstNode->hNextBrotherDyn;
        }
        if (hDstNode != NULL)
        {
            hSrcNode = hGraph->m_hListOfNode.hFirstElementDyn;
            while (hSrcNode != NULL)
            {
                if (hSrcNode->m_hWayPoint == hSrcWayPoint)
                {
                    WPG_fn_vAddArc(hSrcNode, hDstNode, ulCapability, lWeight);
                    return 0;
                }
                hSrcNode = hSrcNode->hNextBrotherDyn;
            }
        }
    }
    return -1;
}

int WPG_fn_lChangeLinkCapabilities(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, unsigned int ulCapability, int lValue)
{
    struct WP_tdstGraphNode_* hDstNode;
    struct WP_tdstGraphNode_* hSrcNode;

    if ((hGraph != NULL) && (hSrcWayPoint != NULL) && (hDstWayPoint != NULL))
    {
        hDstNode = hGraph->m_hListOfNode.hFirstElementDyn;
        while (hDstNode != NULL)
        {
            if (hDstNode->m_hWayPoint == hDstWayPoint) { break; }
            hDstNode = hDstNode->hNextBrotherDyn;
        }
        if (hDstNode != NULL)
        {
            hSrcNode = hGraph->m_hListOfNode.hFirstElementDyn;
            while (hSrcNode != NULL)
            {
                if (hSrcNode->m_hWayPoint == hSrcWayPoint)
                {
                    return WPG_fn_lChangeArcCapabilities(hSrcNode, hDstNode, ulCapability, lValue);
                }
                hSrcNode = hSrcNode->hNextBrotherDyn;
            }
        }
    }
    return -1;
}

int WPG_fn_lGetLinkCapabilities(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, unsigned int* p_ulCapability)
{
    struct WP_tdstGraphNode_* hDstNode;
    struct WP_tdstGraphNode_* hSrcNode;

    if ((hGraph != NULL) && (hSrcWayPoint != NULL) && (hDstWayPoint != NULL))
    {
        hDstNode = hGraph->m_hListOfNode.hFirstElementDyn;
        while (hDstNode != NULL)
        {
            if (hDstNode->m_hWayPoint == hDstWayPoint) { break; }
            hDstNode = hDstNode->hNextBrotherDyn;
        }
        if (hDstNode != NULL)
        {
            hSrcNode = hGraph->m_hListOfNode.hFirstElementDyn;
            while (hSrcNode != NULL)
            {
                if (hSrcNode->m_hWayPoint == hSrcWayPoint)
                {
                    return WPG_fn_lGetArcCapabilities(hSrcNode, hDstNode, p_ulCapability);
                }
                hSrcNode = hSrcNode->hNextBrotherDyn;
            }
        }
    }
    return -1;
}

int WPG_fn_lChangeLinkWeight(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, int lWeight)
{
    struct WP_tdstGraphNode_* hDstNode;
    struct WP_tdstGraphNode_* hSrcNode;

    if ((hGraph != NULL) && (hSrcWayPoint != NULL) && (hDstWayPoint != NULL))
    {
        hDstNode = hGraph->m_hListOfNode.hFirstElementDyn;
        while (hDstNode != NULL)
        {
            if (hDstNode->m_hWayPoint == hDstWayPoint) { break; }
            hDstNode = hDstNode->hNextBrotherDyn;
        }
        if (hDstNode != NULL)
        {
            hSrcNode = hGraph->m_hListOfNode.hFirstElementDyn;
            while (hSrcNode != NULL)
            {
                if (hSrcNode->m_hWayPoint == hSrcWayPoint)
                {
                    return WPG_fn_lChangeArcWeight(hSrcNode, hDstNode, lWeight);
                }
                hSrcNode = hSrcNode->hNextBrotherDyn;
            }
        }
    }
    return -1;
}

int WPG_fn_lGetLinkWeight(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, int* p_lWeight)
{
    struct WP_tdstGraphNode_* hDstNode;
    struct WP_tdstGraphNode_* hSrcNode;

    if ((hGraph != NULL) && (hSrcWayPoint != NULL) && (hDstWayPoint != NULL))
    {
        hDstNode = hGraph->m_hListOfNode.hFirstElementDyn;
        while (hDstNode != NULL)
        {
            if (hDstNode->m_hWayPoint == hDstWayPoint) { break; }
            hDstNode = hDstNode->hNextBrotherDyn;
        }
        if (hDstNode != NULL)
        {
            hSrcNode = hGraph->m_hListOfNode.hFirstElementDyn;
            while (hSrcNode != NULL)
            {
                if (hSrcNode->m_hWayPoint == hSrcWayPoint)
                {
                    return WPG_fn_lGetArcWeight(hSrcNode, hDstNode, p_lWeight);
                }
                hSrcNode = hSrcNode->hNextBrotherDyn;
            }
        }
    }
    return -1;
}

void WPG_fn_vReinitGraph(struct WP_tdstGraph_* hGraph)
{
    struct WP_tdstGraphNode_* param0;
    struct WP_tdstArc_* hElement;

    if (hGraph)
    {
        for (param0 = hGraph->m_hListOfNode.hFirstElementDyn; param0; param0 = param0->hNextBrotherDyn)
        {
            param0->m_lTypeOfWP = param0->m_lTypeOfWPInit;
            for (hElement = param0->m_hListOfArc->m_hArc.hFirstElementDyn; hElement; hElement = hElement->hNextBrotherDyn)
            {
                hElement->m_ulCapability = hElement->m_ulCapabilityInit;
                hElement->m_lWeight = hElement->m_lWeightInit;
            }
        }
    }
}

void WPG_fn_vReinitAllGraphs(void)
{
    struct tdstGraphChainedListNode_* p_stGraphListNode;

    p_stGraphListNode = g_stEngineStructure.p_GraphChainedList;
    while (p_stGraphListNode)
    {
        WPG_fn_vReinitGraph(p_stGraphListNode->GraphChainedListNodeInfo);
        p_stGraphListNode = p_stGraphListNode->p_NextGraphChainedListNode;
    }
}

float WPG_xGetCloserWPDistInGraph(struct WP_tdstGraph_* _hGraph, struct MTH3D_tdstVector_* _p_stPos)
{
    struct MTH3D_tdstVector_ stWpPos;
    float xDist, xDistMin;
    long lNbWp, lIndex, lType;
    struct WP_tdstWayPoint_* hWP;

    lNbWp = WPG_fn_lNumberOfWaypointOfGraph(_hGraph);
    hWP = WPG_fn_hGetWaypointOfGraph(_hGraph, 0, &lType);
    WP_fnv_WayPoint_ComputeLocation(hWP, &stWpPos);
    MTH3D_M_vSubVector(&stWpPos, &stWpPos, _p_stPos);
    xDistMin = MTH3D_M_xNormVector(&stWpPos);

    for (lIndex = 1; lIndex < lNbWp; lIndex++)
    {
        hWP = WPG_fn_hGetWaypointOfGraph(_hGraph, lIndex, &lType);
        WP_fnv_WayPoint_ComputeLocation(hWP, &stWpPos);
        MTH3D_M_vSubVector(&stWpPos, &stWpPos, _p_stPos);
        xDist = MTH3D_M_xNormVector(&stWpPos);
        if (xDist < xDistMin)
            xDistMin = xDist;
    }
    return xDistMin;
}

struct WP_tdstGraph_* WPG_fn_hGetNearestGraph(struct MTH3D_tdstVector_* _p_stPos)
{
    struct tdstGraphChainedListNode_* p_stGraphListNode;
    struct WP_tdstGraph_* hCloserGraph;
    float xTmp;
    float xDistMin;

    p_stGraphListNode = g_stEngineStructure.p_GraphChainedList;
    if (p_stGraphListNode == NULL)
    {
        return NULL;
    }
    else
    {
        xDistMin = WPG_xGetCloserWPDistInGraph(p_stGraphListNode->GraphChainedListNodeInfo, _p_stPos);
        hCloserGraph = p_stGraphListNode->GraphChainedListNodeInfo;
        p_stGraphListNode = p_stGraphListNode->p_NextGraphChainedListNode;
        while (p_stGraphListNode != NULL)
        {
            xTmp = WPG_xGetCloserWPDistInGraph(p_stGraphListNode->GraphChainedListNodeInfo, _p_stPos);
            if (xTmp < xDistMin) { hCloserGraph = p_stGraphListNode->GraphChainedListNodeInfo; }
            p_stGraphListNode = p_stGraphListNode->p_NextGraphChainedListNode;
        }
        return hCloserGraph;
    }
}

struct WP_tdstGraph_* WPG_fn_lShortestPath(struct WP_tdstGraph_* hGraph,
                                                struct WP_tdstWayPoint_* hSrcWayPoint,
                                                struct WP_tdstWayPoint_* hDstWayPoint,
                                                unsigned long ulCapability)
{
    struct WP_tdstGraphNode_ *hCurrentNode;
    struct WP_tdstGraphNode_ *hNeighbor;
    struct WP_tdstArc_ *hArc;
    struct WP_tdstGraphNode_ **d_hExplored;
    struct WP_tdstGraphNode_ **d_hReached;
    int *d_iWayOfExplored, *d_iWayOfReached;
    int *d_iValuationOfExplored, *d_iValuationOfReached;
    int iCurrentWayPointInExplored, iNbElementInExplored;
    int iCurrentWayPointInReached, iNbElementInReached;
    int iNbElementInTheGraph;
    int iDone, iIndex, iValuation, i;
    struct WP_tdstGraph_ *tdhShortestPath;
    long lWeight;

    iNbElementInTheGraph = LST2_M_DynamicGetNumberOfElements(&hGraph->m_hListOfNode);
    d_hExplored = (struct WP_tdstGraphNode_* *)TMP_M_p_Malloc(sizeof(struct WP_tdstGraphNode_*) * iNbElementInTheGraph);
    d_hReached = (struct WP_tdstGraphNode_* *)TMP_M_p_Malloc(sizeof(struct WP_tdstGraphNode_*) * iNbElementInTheGraph);
    d_iWayOfExplored = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    d_iValuationOfExplored = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    d_iWayOfReached = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    d_iValuationOfReached = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    iCurrentWayPointInExplored = 0;
    iCurrentWayPointInReached = 0;
    iNbElementInExplored = 0;
    iNbElementInReached = 1;
    d_hReached[0] = NULL;
    LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, i) {
        if (hCurrentNode->m_hWayPoint == hSrcWayPoint) {
            d_hReached[0] = hCurrentNode;
            d_iWayOfReached[0] = -1;
            d_iValuationOfReached[0] = 0;
            break;
        }
    }
    if (d_hReached[0] == NULL) {
        tdhShortestPath = NULL;

    } else {
        iDone = 0;

        while (iNbElementInReached
               && !iDone) {

            iValuation = 0x7FFFFFFF;
            for (iIndex = 0; iIndex < iNbElementInReached; iIndex++) {
                if (iValuation > d_iValuationOfReached[iIndex]) {
                    iValuation = d_iValuationOfReached[iIndex];
                    iCurrentWayPointInReached = iIndex;
                }
            }

            d_hExplored[iNbElementInExplored] = d_hReached[iCurrentWayPointInReached];
            d_iValuationOfExplored[iNbElementInExplored] = d_iValuationOfReached[iCurrentWayPointInReached];
            d_iWayOfExplored[iNbElementInExplored] = d_iWayOfReached[iCurrentWayPointInReached];
            iCurrentWayPointInExplored = iNbElementInExplored;
            iNbElementInExplored++;
            memmove(d_iValuationOfReached + iCurrentWayPointInReached,
                    d_iValuationOfReached + iCurrentWayPointInReached + 1,
                    sizeof(int) * (iNbElementInReached - iCurrentWayPointInReached));
            memmove(d_iWayOfReached + iCurrentWayPointInReached,
                    d_iWayOfReached + iCurrentWayPointInReached + 1,
                    sizeof(int) * (iNbElementInReached - iCurrentWayPointInReached));
            memmove(d_hReached + iCurrentWayPointInReached,
                    d_hReached + iCurrentWayPointInReached + 1,
                    sizeof(struct WP_tdstWayPoint_* *) * (iNbElementInReached - iCurrentWayPointInReached));
            iNbElementInReached--;

            hCurrentNode = d_hExplored[iCurrentWayPointInExplored];
            if (hCurrentNode->m_hWayPoint == hDstWayPoint) {
                iDone = 1;
            }

            LST2_M_DynamicForEachElementOf(&hCurrentNode->m_hListOfArc->m_hArc, hArc, iIndex) {
                hNeighbor = hArc->m_hNode;

                if (!(hArc->m_ulCapability & ulCapability)) {
                    continue;
                }

                for (i = 0; i < iNbElementInExplored; i++) {
                    if (d_hExplored[i] == hNeighbor) {
                        break;
                    }
                }
                if (i == iNbElementInExplored) {

                    for (i = 0; i < iNbElementInReached; i++) {
                        if (d_hReached[i] == hNeighbor) {
                            break;
                        }
                    }
                    if (i == iNbElementInReached) {

                        d_hReached[iNbElementInReached] = hNeighbor;
                        d_iValuationOfReached[iNbElementInReached] =
                            d_iValuationOfExplored[iCurrentWayPointInExplored] + hArc->m_lWeight;
                        d_iWayOfReached[iNbElementInReached] = iCurrentWayPointInExplored;
                        iNbElementInReached++;
                    } else {

                        if (d_iValuationOfReached[i] >
                            (d_iValuationOfExplored[iCurrentWayPointInExplored] + hArc->m_lWeight)) {
                            d_iValuationOfReached[i] =
                                d_iValuationOfExplored[iCurrentWayPointInExplored] + hArc->m_lWeight;
                            d_iWayOfReached[i] = iCurrentWayPointInExplored;
                        }
                    }
                }
            }
        }

        tdhShortestPath = NULL;
        if (iDone) {
            tdhShortestPath = WPG_fn_hCreateGraph("Generated by ShortestPath", "@");
            i = iCurrentWayPointInExplored;

            while (i != -1) {
                WPG_fn_lAddWayPoint(tdhShortestPath,
                                    d_hExplored[i]->m_hWayPoint, d_hExplored[i]->m_lTypeOfWP);
                i = d_iWayOfExplored[i];
            }

            i = iCurrentWayPointInExplored;
            while (i != 0) {
                WPG_fn_lGetLinkCapabilities ( hGraph, d_hExplored[d_iWayOfExplored[i]]->m_hWayPoint, d_hExplored[i]->m_hWayPoint, &ulCapability ) ;
                WPG_fn_lGetLinkWeight ( hGraph, d_hExplored[d_iWayOfExplored[i]]->m_hWayPoint, d_hExplored[i]->m_hWayPoint, &lWeight ) ;
                WPG_fn_lAddArcToWayPoint(tdhShortestPath,
                                         d_hExplored[d_iWayOfExplored[i]]->m_hWayPoint,
                                         d_hExplored[i]->m_hWayPoint,
                                         lWeight, ulCapability);
                i = d_iWayOfExplored[i];
            }
        }
    }
    TMP_M_Free(d_hExplored);
    TMP_M_Free(d_hReached);
    TMP_M_Free(d_iWayOfExplored);
    TMP_M_Free(d_iValuationOfExplored);
    TMP_M_Free(d_iWayOfReached);
    TMP_M_Free(d_iValuationOfReached);
    return (tdhShortestPath);
}

int WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(struct WP_tdstGraphNode_* _hStartingNode, struct WP_tdstGraphNode_* _hEndingNode, struct WP_tdstGraphNode_** _p_hListOfUsefulNodes, int _iNbOfElementInTheGraph, struct WP_tdstGraphNode_** _p_hListOfResultNodes, int bIsRandom)
{
    struct WP_tdstArc_* hElement;
    int lBestWeight;
    int lSizeOfResultForNextNode;
    int lSizeOfResult;
    int lTmpPonderation;
    unsigned int ulCapability;
    int lWeight;
    struct WP_tdstGraphNode_** ap_hListOfTmpResultNodes;
    int i;

    lSizeOfResult = 0;
    lBestWeight = 0x7FFFFFFF;
    ap_hListOfTmpResultNodes = (struct WP_tdstGraphNode_**)HMU_fn_p_vMalloc(_iNbOfElementInTheGraph * sizeof(struct WP_tdstGraphNode_*), 1);

    for (i = 0; i < _iNbOfElementInTheGraph; i++)
    {
        if ((_p_hListOfUsefulNodes[i] != NULL) && (_hStartingNode->m_hWayPoint == _p_hListOfUsefulNodes[i]->m_hWayPoint))
        {
            _p_hListOfUsefulNodes[i] = NULL;
            break;
        }
    }

    if ((WPG_fn_lGetArcCapabilities(_hStartingNode, _hEndingNode, &ulCapability) != -1) && (WPG_fn_lGetArcWeight(_hStartingNode, _hEndingNode, &lWeight) != -1))
    {
        lSizeOfResult = 1;
    }
    else
    {
        for (i = 0; i < _iNbOfElementInTheGraph; i++)
        {
            if (_p_hListOfUsefulNodes[i] != NULL)
            {
                if (_hStartingNode->m_hListOfArc != NULL)
                {
                    hElement = _hStartingNode->m_hListOfArc->m_hArc.hFirstElementDyn;
                    while (hElement != NULL)
                    {
                        if (hElement->m_hNode == _p_hListOfUsefulNodes[i])
                        {
                            ulCapability = hElement->m_ulCapability;
                            lWeight = hElement->m_lWeight;
                            lSizeOfResultForNextNode = WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(_p_hListOfUsefulNodes[i], _hEndingNode, _p_hListOfUsefulNodes, _iNbOfElementInTheGraph, ap_hListOfTmpResultNodes, bIsRandom);
                            if (lSizeOfResultForNextNode)
                            {
                                if (bIsRandom)
                                    lTmpPonderation = rand() % 0x7FFFFFFF;
                                else
                                    lTmpPonderation = lWeight;
                                if (lTmpPonderation < lBestWeight)
                                {
                                    lSizeOfResult = lSizeOfResultForNextNode + 1;
                                    lBestWeight = lTmpPonderation;
                                    memcpy(_p_hListOfResultNodes, ap_hListOfTmpResultNodes, (lSizeOfResult - 1) * sizeof(struct WP_tdstGraphNode_*));
                                }
                            }
                            break;
                        }
                        hElement = hElement->hNextBrotherDyn;
                    }
                }
            }
        }
    }

    if (lSizeOfResult == 1)
        _p_hListOfResultNodes[0] = _hStartingNode;
    else if (lSizeOfResult > 1)
        _p_hListOfResultNodes[lSizeOfResult - 1] = _hStartingNode;

    HMU_fn_vFree((void**)&ap_hListOfTmpResultNodes, 1);
    return lSizeOfResult;
}

struct WP_tdstGraph_* WPG_fn_hBuildOrderedPathFromAtoB(struct WP_tdstGraph_* _hGraph, struct WP_tdstGraphNode_* _hStartingNode, struct WP_tdstGraphNode_* _hEndingNode, int bIsRandom)
{
    int lSizeOfResult;
    struct WP_tdstGraphNode_* param0;
    int lIndex;
    int i;
    int j;
    int iNbElementInTheGraph;
    struct WP_tdstGraphNode_** p_hListOfUsefulNodes;
    struct WP_tdstGraphNode_** p_hListOfResultNodes;

    iNbElementInTheGraph = _hGraph->m_hListOfNode.lNumberOfElementsDyn;
    p_hListOfUsefulNodes = (struct WP_tdstGraphNode_**)HMU_fn_p_vMalloc(iNbElementInTheGraph * sizeof(struct WP_tdstGraphNode_*), 1);
    p_hListOfResultNodes = (struct WP_tdstGraphNode_**)HMU_fn_p_vMalloc(iNbElementInTheGraph * sizeof(struct WP_tdstGraphNode_*), 1);

    for (i = 0; i < iNbElementInTheGraph; i++)
    {
        for (j = 0, param0 = _hGraph->m_hListOfNode.hFirstElementDyn; j < i; j++, param0 = param0->hNextBrotherDyn);
        p_hListOfUsefulNodes[i] = param0;
        p_hListOfResultNodes[i] = NULL;
    }

    _hGraph = WPG_fn_hCreateGraph("Generated by BuildOrderedCircularPath", "@");

    lSizeOfResult = WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(_hStartingNode, _hEndingNode, p_hListOfUsefulNodes, iNbElementInTheGraph, p_hListOfResultNodes, bIsRandom);

    if (lSizeOfResult)
    {
        unsigned long ulCapability;
        long lWeight;

        lIndex = 0;
        WPG_fn_lAddWayPoint(_hGraph, p_hListOfResultNodes[lIndex]->m_hWayPoint, p_hListOfResultNodes[lIndex]->m_lTypeOfWP);
        for (lIndex++; lIndex < lSizeOfResult; lIndex++)
        {
            WPG_fn_lAddWayPoint(_hGraph, p_hListOfResultNodes[lIndex]->m_hWayPoint, p_hListOfResultNodes[lIndex]->m_lTypeOfWP);
            WPG_fn_lGetArcCapabilities(p_hListOfResultNodes[lIndex], p_hListOfResultNodes[lIndex - 1], &ulCapability);
            WPG_fn_lGetArcWeight(p_hListOfResultNodes[lIndex], p_hListOfResultNodes[lIndex - 1], &lWeight);
            WPG_fn_lAddArcToWayPoint(_hGraph, p_hListOfResultNodes[lIndex]->m_hWayPoint, p_hListOfResultNodes[lIndex - 1]->m_hWayPoint, lWeight, ulCapability);
        }
        WPG_fn_lGetArcCapabilities(p_hListOfResultNodes[0], p_hListOfResultNodes[lSizeOfResult - 1], &ulCapability);
        WPG_fn_lGetArcWeight(p_hListOfResultNodes[0], p_hListOfResultNodes[lSizeOfResult - 1], &lWeight);
        WPG_fn_lAddArcToWayPoint(_hGraph, p_hListOfResultNodes[0]->m_hWayPoint, p_hListOfResultNodes[lSizeOfResult - 1]->m_hWayPoint, lWeight, ulCapability);
    }

    HMU_fn_vFree((void**)&p_hListOfUsefulNodes, 1);
    HMU_fn_vFree((void**)&p_hListOfResultNodes, 1);
    return _hGraph;
}

struct WP_tdstGraph_* FUN_004ce8c0(struct WP_tdstGraph_* _hGraph, struct WP_tdstGraphNode_* _hNode, int bIsRandom)
{
    return WPG_fn_hBuildOrderedPathFromAtoB(_hGraph, _hNode, _hNode, bIsRandom);
}

int WPG_fn_lGetArcCapabilities(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, unsigned int* p_ulCapability)
{
    if (hSrcNode && hDstNode)
        return WPARCLST_fn_lGetCapabilities(hSrcNode->m_hListOfArc, hDstNode, p_ulCapability);
    return -1;
}

int WPG_fn_lChangeArcWeight(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, int lWeight)
{
    if (hSrcNode && hDstNode)
        return WPARCLST_fn_lChangeWeight(hSrcNode->m_hListOfArc, hDstNode, lWeight);
    return -1;
}

int WPG_fn_lGetArcWeight(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, int* p_lWeight)
{
    if (hSrcNode && hDstNode)
        return WPARCLST_fn_lGetWeight(hSrcNode->m_hListOfArc, hDstNode, p_lWeight);
    return -1;
}

struct WP_tdstGraph_* __cdecl WPG_fn_lBuildOrderedPath(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hStartWP, int bIsCircular, int bIsRandom)
{
    struct WP_tdstGraph_* tdhNewPath;
    struct WP_tdstGraphNode_* hCurrentNode;

    struct WP_tdstGraphNode_* *d_hListOfWPNode;
    struct WP_tdstGraphNode_* hFirstNode;
    int iNbElementInTheGraph;
    int iCount, iStartingIndex, iCurrentIndex;
    unsigned long ulCapability;
    long lWeight;
    long lBestWeight;
    long lPonderation, lBestPonderation;
    unsigned long ulCapsOfBestNode = 0;
    int iIndexOfBestNode;

    struct WP_tdstWayPoint_* *d_hListOfDestWP;
    long *d_hListOfTypeOfWP;
    unsigned long *d_hListOfDestCaps;
    long *d_hListOfDestWeight;
    int iIndex;

    iNbElementInTheGraph = LST2_M_DynamicGetNumberOfElements(&hGraph->m_hListOfNode);
    if (iNbElementInTheGraph == 0) {
        return NULL;
    }

    d_hListOfWPNode = (struct WP_tdstGraphNode_* *)HMU_fn_p_vMalloc(sizeof(struct WP_tdstGraphNode_*) * iNbElementInTheGraph, 1);
    d_hListOfDestWP = (struct WP_tdstWayPoint_* *)HMU_fn_p_vMalloc(sizeof(struct WP_tdstWayPoint_*) * iNbElementInTheGraph, 1);
    d_hListOfTypeOfWP = (long *)HMU_fn_p_vMalloc(sizeof(long) * iNbElementInTheGraph, 1);
    d_hListOfDestCaps = (unsigned long *)HMU_fn_p_vMalloc(sizeof(unsigned long) * iNbElementInTheGraph, 1);
    d_hListOfDestWeight = (long *)HMU_fn_p_vMalloc(sizeof(long) * iNbElementInTheGraph, 1);

    iStartingIndex = -1;

    LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, iCount)
    {
        if (hCurrentNode->m_hWayPoint == hStartWP) {
            d_hListOfWPNode[0] = hCurrentNode;
            iStartingIndex = iCount;
            break;
        }
    }

    tdhNewPath = NULL;
    if (iStartingIndex != -1)
    {

        iCount = iStartingIndex + 1;

        while (iCount != -1) {
            int i;
            LST2_M_DynamicGetElementNumber(&hGraph->m_hListOfNode, hCurrentNode,
                                           (iCount % iNbElementInTheGraph), i);
            d_hListOfWPNode[(iCount - iStartingIndex) % iNbElementInTheGraph] = hCurrentNode;
            if (++iCount % iNbElementInTheGraph == iStartingIndex) {
                iCount = -1;
            }
        }

        hFirstNode = d_hListOfWPNode[0];
        iIndex = 0;
        d_hListOfDestWP[0] = d_hListOfWPNode[0]->m_hWayPoint;
        d_hListOfTypeOfWP[0] = d_hListOfWPNode[0]->m_lTypeOfWP;

        iCurrentIndex = 0;

        do {
            iIndexOfBestNode = -1;
            lBestWeight = lBestPonderation = (long)(((unsigned long)(1 << 31)) - 1);
            for (iCount = 1; iCount < iNbElementInTheGraph; iCount++) {
                if (iCount != iCurrentIndex) {
                    if ((WPG_fn_lGetArcCapabilities(d_hListOfWPNode[iCurrentIndex], d_hListOfWPNode[iCount], &ulCapability) != -1)
                        && (WPG_fn_lGetArcWeight      (d_hListOfWPNode[iCurrentIndex], d_hListOfWPNode[iCount], &lWeight ) != -1)) {
                        lPonderation = bIsRandom ? rand() % 0x7FFFFFFF : lWeight;
                        if (lPonderation < lBestPonderation) {
                            lBestPonderation = lPonderation;
                            lBestWeight = lWeight;
                            iIndexOfBestNode = iCount;
                            ulCapsOfBestNode = ulCapability;
                        }
                    }
                }
            }
            if (bIsRandom) {
                if ((WPG_fn_lGetArcCapabilities(d_hListOfWPNode[iCurrentIndex], hFirstNode, &ulCapability) != -1)
                    && (WPG_fn_lGetArcWeight(d_hListOfWPNode[iCurrentIndex], hFirstNode, &lWeight) != -1)) {
                    if (rand() % 0x7FFFFFFF < lBestPonderation)
                        iIndexOfBestNode = -1;
                }
            }
            if (iIndexOfBestNode != -1) {
                iIndex++;
                d_hListOfDestWP[iIndex] = d_hListOfWPNode[iIndexOfBestNode]->m_hWayPoint;
                d_hListOfTypeOfWP[iIndex] = d_hListOfWPNode[iIndexOfBestNode]->m_lTypeOfWP;
                d_hListOfDestCaps[iIndex] = ulCapsOfBestNode;
                d_hListOfDestWeight[iIndex] = lBestWeight;

                d_hListOfWPNode[iCurrentIndex] = NULL;
                iCurrentIndex = iIndexOfBestNode;
            }
        } while (iIndexOfBestNode != -1);

        d_hListOfDestCaps[0] = (unsigned long)0;
        d_hListOfDestWeight[0] = (long)0;

        if ((WPG_fn_lGetArcCapabilities(d_hListOfWPNode[iCurrentIndex], hFirstNode, &ulCapability) != -1)
            && (WPG_fn_lGetArcWeight(d_hListOfWPNode[iCurrentIndex], hFirstNode, &lWeight) != -1)) {

            d_hListOfDestCaps[0] = ulCapability;
            d_hListOfDestWeight[0] = lWeight;
        }
        else if (bIsCircular) {
            HMU_fn_vFree((void **)&d_hListOfWPNode, 1);
            HMU_fn_vFree((void **)&d_hListOfDestWP, 1);
            HMU_fn_vFree((void **)&d_hListOfTypeOfWP, 1);
            HMU_fn_vFree((void **)&d_hListOfDestCaps, 1);
            HMU_fn_vFree((void **)&d_hListOfDestWeight, 1);
            return FUN_004ce8c0(hGraph, hFirstNode, bIsRandom);
        }

        tdhNewPath = WPG_fn_hCreateGraph("Generated by BuildOrderedPath", "@");
        WPG_fn_lAddWayPoint(tdhNewPath, d_hListOfDestWP[iIndex], d_hListOfTypeOfWP[iIndex]);
        iIndex--;
        while (iIndex >= 0) {

            WPG_fn_lAddWayPoint(tdhNewPath, d_hListOfDestWP[iIndex], d_hListOfTypeOfWP[iIndex]);

            WPG_fn_lAddArcToWayPoint(tdhNewPath,
                                     d_hListOfDestWP[iIndex],
                                     d_hListOfDestWP[iIndex + 1],
                                     d_hListOfDestWeight[iIndex + 1], d_hListOfDestCaps[iIndex + 1]);
            iIndex--;
        }
        WPG_fn_lAddArcToWayPoint(tdhNewPath,
                                 d_hListOfWPNode[iCurrentIndex]->m_hWayPoint,
                                 d_hListOfDestWP[0],
                                 d_hListOfDestWeight[0], d_hListOfDestCaps[0]);

    }

    HMU_fn_vFree((void **)&d_hListOfWPNode, 1);
    HMU_fn_vFree((void **)&d_hListOfDestWP, 1);
    HMU_fn_vFree((void **)&d_hListOfTypeOfWP, 1);
    HMU_fn_vFree((void **)&d_hListOfDestCaps, 1);
    HMU_fn_vFree((void **)&d_hListOfDestWeight, 1);

    return (tdhNewPath);
}

struct WP_tdstGraph_* WPG_fn_lBuildRandomPath(struct WP_tdstGraph_* _hGraph, struct WP_tdstWayPoint_* _hStartWP, int _bIsCircular)
{
    return WPG_fn_lBuildOrderedPath(_hGraph, _hStartWP, _bIsCircular, 1);
}

int WPG_fn_lNumberOfWaypointOfGraph(struct WP_tdstGraph_* hGraph)
{
    return hGraph->m_hListOfNode.lNumberOfElementsDyn;
}

struct WP_tdstWayPoint_* WPG_fn_hGetWaypointOfGraph(struct WP_tdstGraph_* hGraph, int iIndex, int* _plTypeOfWP)
{
    struct WP_tdstGraphNode_* hElement;
    int i;

    LST2_M_DynamicGetElementNumber(&hGraph->m_hListOfNode, hElement, iIndex, i);

    *_plTypeOfWP = hElement->m_lTypeOfWP;
    return hElement->m_hWayPoint;
}

struct WP_tdstGraphNode_* WPG_fn_hCreateNode(struct WP_tdstWayPoint_* hWayPoint, int lTypeOfWP)
{
    struct WP_tdstGraphNode_* hNode;

    hNode = NULL;
    WPG_fn_vSetAllocMode();
    if (hWayPoint != NULL)
    {
        hNode = (struct WP_tdstGraphNode_*)HMU_fn_p_vMalloc(sizeof(struct WP_tdstGraphNode_), 1);
        if (hNode != NULL)
        {
            LST2_M_DynamicInitElement(hNode);
            hNode->m_hWayPoint = hWayPoint;
            hNode->m_lTypeOfWP = lTypeOfWP;
            hNode->m_lTypeOfWPInit = lTypeOfWP;
            hNode->m_hListOfArc = WPARCLST_fn_hInit();
        }
    }
    WPG_fn_vClearAllocMode();
    return hNode;
}

void WPG_fn_vDestroyNode(struct WP_tdstGraphNode_* hNode)
{
    if (fn_bScriptTransitionDeallocationCondition())
    {
        WPG_fn_vSetAllocMode();
        if (hNode != NULL)
        {
            WPARCLST_fn_vDestroy(hNode->m_hListOfArc);
            HMU_fn_vFree((void**)&hNode, 1);
            hNode = NULL;
        }
        WPG_fn_vClearAllocMode();
    }
}

void WPG_fn_vAddArc(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, unsigned int ulCapability, int lWeight)
{
    if (hSrcNode && hDstNode)
        WPARCLST_fn_vAdd(hSrcNode->m_hListOfArc, hDstNode, lWeight, ulCapability);
}

struct WP_tdstListOfArc_* WPG_fn_hGetArcList(struct WP_tdstGraphNode_* hSrcNode)
{
    if (hSrcNode != NULL) {
        return hSrcNode->m_hListOfArc;
    }

    return NULL;
}

int WPG_fn_lChangeArcCapabilities(struct WP_tdstGraphNode_* hSrcNode, struct WP_tdstGraphNode_* hDstNode, unsigned int ulCapability, int lValue)
{
    if (hSrcNode && hDstNode)
        return WPARCLST_fn_lChangeCapabilities(hSrcNode->m_hListOfArc, hDstNode, ulCapability, lValue);
    return -1;
}

struct WP_tdstListOfArc_* WPARCLST_fn_hInit(void)
{
    struct WP_tdstListOfArc_* hList;

    WPG_fn_vSetAllocMode();

    hList = (struct WP_tdstListOfArc_*)HMU_fn_p_vMalloc(sizeof(struct WP_tdstListOfArc_), 1);

    if (hList)
    {
        LST2_M_DynamicInitAnchor(&hList->m_hArc);
    }
    WPG_fn_vClearAllocMode();

    return hList;
}

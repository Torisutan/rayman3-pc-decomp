#ifndef __AI_AIBASE_WPGRAPHE_H__
#define __AI_AIBASE_WPGRAPHE_H__

#include "MTH/MTH3d.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct WP_tdstListOfArc_;

struct LST2_tdstAnchorToWP_tdhGraphNodeDyn {
    struct WP_tdstGraphNode_* hFirstElementDyn;
    struct WP_tdstGraphNode_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct WP_tdstGraphNode_ {
    struct WP_tdstGraphNode_* hNextBrotherDyn;
    struct WP_tdstGraphNode_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToWP_tdhGraphNodeDyn* hFatherDyn;
    struct WP_tdstWayPoint_* m_hWayPoint;
    int m_lTypeOfWP;
    int m_lTypeOfWPInit;
    struct WP_tdstListOfArc_* m_hListOfArc;
};

struct WP_tdstGraph_ {
    struct LST2_tdstAnchorToWP_tdhGraphNodeDyn m_hListOfNode;
};

struct WP_tdstWayPoint_ {
    struct MTH3D_tdstVector_ m_stVertex;
    float m_xRadius;
    struct HIE_tdstSuperObject_* m_hSuperObject;
};

struct tdstGraphChainedListNode_ {
    struct WP_tdstGraph_* GraphChainedListNodeInfo;
    struct tdstGraphChainedListNode_* p_NextGraphChainedListNode;
};

#define LST2_M_vAddElementToList(_p_stList, _hElement) \
{ \
    if ((_hElement)->hNextBrotherDyn) (_hElement)->hNextBrotherDyn->hPrevBrotherDyn = (_hElement)->hPrevBrotherDyn; \
    if ((_hElement)->hPrevBrotherDyn) (_hElement)->hPrevBrotherDyn->hNextBrotherDyn = (_hElement)->hNextBrotherDyn; \
    if ((_hElement)->hFatherDyn) \
    { \
        (_hElement)->hFatherDyn->lNumberOfElementsDyn--; \
        if ((_hElement)->hFatherDyn->hFirstElementDyn == (_hElement)) (_hElement)->hFatherDyn->hFirstElementDyn = (_hElement)->hNextBrotherDyn; \
        if ((_hElement)->hFatherDyn->hLastElementDyn == (_hElement)) (_hElement)->hFatherDyn->hLastElementDyn = (_hElement)->hPrevBrotherDyn; \
    } \
    (_hElement)->hNextBrotherDyn = NULL; \
    (_hElement)->hPrevBrotherDyn = NULL; \
    (_hElement)->hFatherDyn = NULL; \
    (_hElement)->hNextBrotherDyn = NULL; \
    (_hElement)->hPrevBrotherDyn = (_p_stList)->hLastElementDyn; \
    (_hElement)->hFatherDyn = (_p_stList); \
    if ((_p_stList)->hFirstElementDyn == NULL) (_p_stList)->hFirstElementDyn = (_hElement); \
    else (_p_stList)->hLastElementDyn->hNextBrotherDyn = (_hElement); \
    (_p_stList)->hLastElementDyn = (_hElement); \
    (_p_stList)->lNumberOfElementsDyn++; \
}

struct WP_tdstListOfArc_* WPARCLST_fn_hInit(void);
struct WP_tdstGraph_* WPG_fn_hBuildOrderedPathFromAtoB(struct WP_tdstGraph_* _hGraph, struct WP_tdstGraphNode_* _hStartingNode, struct WP_tdstGraphNode_* _hEndingNode, int bIsRandom);
struct WP_tdstListOfArc_* WPG_fn_hGetArcList(struct WP_tdstGraphNode_* hSrcNode);
struct WP_tdstGraph_* WPG_fn_hGetNearestGraph(struct MTH3D_tdstVector_* _p_stPos);
struct WP_tdstWayPoint_* WPG_fn_hGetWaypointOfGraph(struct WP_tdstGraph_* hGraph, int iIndex, int* _plTypeOfWP);
int WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(struct WP_tdstGraphNode_* _hStartingNode, struct WP_tdstGraphNode_* _hEndingNode, struct WP_tdstGraphNode_** _p_hListOfUsefulNodes, int _iNbOfElementInTheGraph, struct WP_tdstGraphNode_** _p_hListOfResultNodes, int bIsRandom);
int WPG_fn_lAddArcToWayPoint(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, int lWeight, unsigned int ulCapability);
int WPG_fn_lAddWayPoint(struct WP_tdstGraph_* _hGraph, struct WP_tdstWayPoint_* _hWayPoint, int _lTypeOfWP);
struct WP_tdstGraph_* WPG_fn_lBuildOrderedPath(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hStartWP, int bIsCircular, int bIsRandom);
struct WP_tdstGraph_* WPG_fn_lBuildRandomPath(struct WP_tdstGraph_* _hGraph, struct WP_tdstWayPoint_* _hStartWP, int _bIsCircular);
int WPG_fn_lChangeLinkCapabilities(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, unsigned int ulCapability, int lValue);
int WPG_fn_lChangeLinkWeight(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, int lWeight);
int WPG_fn_lGetLinkCapabilities(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, unsigned int* p_ulCapability);
int WPG_fn_lGetLinkWeight(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, int* p_lWeight);
int WPG_fn_lNumberOfWaypointOfGraph(struct WP_tdstGraph_* hGraph);
struct WP_tdstGraph_* WPG_fn_lShortestPath(struct WP_tdstGraph_* hGraph, struct WP_tdstWayPoint_* hSrcWayPoint, struct WP_tdstWayPoint_* hDstWayPoint, unsigned int ulCapability);
void WPG_fn_vClearAllocMode(void);
void WPG_fn_vDestroy(struct WP_tdstGraph_* hGraph);
void WPG_fn_vReinitAllGraphs(void);
void WPG_fn_vReinitGraph(struct WP_tdstGraph_* hGraph);
float WPG_xGetCloserWPDistInGraph(struct WP_tdstGraph_* _hGraph, struct MTH3D_tdstVector_* _p_stPos);

#endif

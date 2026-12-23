#ifndef __AI_AIBASE_WPARC_H__
#define __AI_AIBASE_WPARC_H__

struct WP_tdstGraphNode_;

struct LST2_tdstAnchorToWP_tdHandleOfArcDyn {
    struct WP_tdstArc_* hFirstElementDyn;
    struct WP_tdstArc_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct WP_tdstArc_ {
    struct WP_tdstArc_* hNextBrotherDyn;
    struct WP_tdstArc_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToWP_tdHandleOfArcDyn* hFatherDyn;
    struct WP_tdstGraphNode_* m_hNode;
    unsigned int m_ulCapability;
    unsigned int m_ulCapabilityInit;
    int m_lWeight;
    int m_lWeightInit;
};

struct WP_tdstListOfArc_ {
    struct LST2_tdstAnchorToWP_tdHandleOfArcDyn m_hArc;
};

int WPARCLST_fn_lChangeCapabilities(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, unsigned int ulCapability, int lValue);
int WPARCLST_fn_lChangeWeight(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int lWeight);
int WPARCLST_fn_lGetCapabilities(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, unsigned int* p_ulCapability);
int WPARCLST_fn_lGetWeight(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int* p_lWeight);
void WPARCLST_fn_vAdd(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int lWeight, unsigned int ulCapability);
void WPARCLST_fn_vDestroy(struct WP_tdstListOfArc_* hList);
struct WP_tdstListOfArc_* WPARCLST_fn_hInit(void);

#endif

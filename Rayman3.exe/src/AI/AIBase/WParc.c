#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "AIMacros.h"

struct WP_tdstArc_ *WPARC_CreateArc(struct WP_tdstGraphNode_ *hNode, long lWeight, unsigned long ulCapability);
void WPARC_fn_vDestroyArc(struct WP_tdstArc_ *hArc);

void fn_vOnAIErm_M_UpdateLastError(unsigned short FatalErrorNum, char* szMsg)
{
    Erm_fn_v_UpdateLastError(67, g_ucAIModuleId, 0, FatalErrorNum, -1, 255, 255, szMsg);
}

void WPARCLST_fn_vDestroy(struct WP_tdstListOfArc_ *hList)
{
    struct WP_tdstArc_ *hElement, *hNextElement;
    int i;

    if (fn_bScriptTransitionDeallocationCondition())
    {
        WPG_fn_vSetAllocMode();
        if (hList)
        {
            LST2_M_DynamicForEachMovingElementOf(&hList->m_hArc, hElement, hNextElement, i)
            {
                LST2_M_DynamicIsolate(hElement);
                WPARC_fn_vDestroyArc(hElement);
            }
            HMU_fn_vFree(&hList, 1);
            hList = NULL;
        }
        WPG_fn_vClearAllocMode();
    }
}

void __cdecl WPARCLST_fn_vAdd(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode,
                              long lWeight, unsigned long ulCapability)
{
    struct WP_tdstArc_* hNewArc;
    char bOK = 0;
    int i;
    struct WP_tdstArc_* hElement;

    if (hListOfArc) {
        LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, i)
        {
            if (hElement->m_hNode == hNode) {
                hElement->m_ulCapabilityInit = ulCapability;
                hElement->m_ulCapability = ulCapability;
                hElement->m_lWeightInit = lWeight;
                hElement->m_lWeight = lWeight;
                bOK = 1;
                break;
            }
        }
        if (bOK == 0) {
            hNewArc = WPARC_CreateArc(hNode, lWeight, ulCapability);
            if (hNewArc) {
                LST2_M_DynamicAddTail(&hListOfArc->m_hArc, hNewArc);
            }
        }
    }
}

int WPARCLST_fn_lChangeCapabilities(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, unsigned int ulCapability, int lValue)
{
    struct WP_tdstArc_* param0;

    if (hListOfArc && hNode)
    {
        for (param0 = hListOfArc->m_hArc.hFirstElementDyn; param0; param0 = param0->hNextBrotherDyn)
        {
            if (param0->m_hNode == hNode)
            {
                switch (lValue)
                {
                    case 0:
                    case 2:
                        param0->m_ulCapability |= ulCapability;
                        break;
                    case 1:
                    case 3:
                        param0->m_ulCapability = ulCapability;
                        break;
                    case 4:
                        param0->m_ulCapability &= ~ulCapability;
                        break;
                    case 5:
                        param0->m_ulCapability = 0;
                        break;
                }
                return 0;
            }
        }
    }
    return -1;
}

int WPARCLST_fn_lGetCapabilities(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, unsigned int* p_ulCapability)
{
    struct WP_tdstArc_* hElement;

    if (hListOfArc && hNode)
    {
        for (hElement = hListOfArc->m_hArc.hFirstElementDyn; hElement; hElement = hElement->hNextBrotherDyn)
        {
            if (hElement->m_hNode == hNode)
            {
                *p_ulCapability = hElement->m_ulCapability;
                return 0;
            }
        }
    }
    return -1;
}

int WPARCLST_fn_lChangeWeight(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int lWeight)
{
    struct WP_tdstArc_* hElement;
    if (hListOfArc && hNode) {
        hElement = hListOfArc->m_hArc.hFirstElementDyn;
        if (hElement) {
            do {
                if (hElement->m_hNode == hNode) {
                    hElement->m_lWeight = lWeight;
                    return 0;
                }
                hElement = hElement->hNextBrotherDyn;
            } while (hElement);
        }
    }
    return -1;
}

int WPARCLST_fn_lGetWeight(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int* p_lWeight)
{
    struct WP_tdstArc_* hElement;
    if (hListOfArc && hNode) {
        hElement = hListOfArc->m_hArc.hFirstElementDyn;
        if (hElement) {
            do {
                if (hElement->m_hNode == hNode) {
                    *p_lWeight = hElement->m_lWeight;
                    return 0;
                }
                hElement = hElement->hNextBrotherDyn;
            } while (hElement);
        }
    }
    return -1;
}

struct WP_tdstArc_ *WPARC_CreateArc(struct WP_tdstGraphNode_ *hNode, long lWeight, unsigned long ulCapability)
{
    struct WP_tdstArc_ *hNewArc;

    WPG_fn_vSetAllocMode();
    hNewArc = (struct WP_tdstArc_ *)HMU_fn_p_vMalloc(sizeof(struct WP_tdstArc_), 1);

    if (hNewArc != NULL)
    {
        LST2_M_DynamicInitElement(hNewArc);
        hNewArc->m_hNode = hNode;
        hNewArc->m_ulCapabilityInit = ulCapability;
        hNewArc->m_ulCapability = ulCapability;
        hNewArc->m_lWeightInit = lWeight;
        hNewArc->m_lWeight = lWeight;
    }
    WPG_fn_vClearAllocMode();
    return (hNewArc);
}

void WPARC_fn_vDestroyArc(struct WP_tdstArc_ *hArc)
{
    WPG_fn_vSetAllocMode();
    if (hArc != NULL)
    {
        HMU_fn_vFree(&hArc, 1);
        hArc = NULL;
    }
    WPG_fn_vClearAllocMode();
}

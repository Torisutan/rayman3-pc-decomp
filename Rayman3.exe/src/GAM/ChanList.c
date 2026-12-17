#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "MEC.h"

__inline short CHN_fn_hMorphListIndexInline(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphList, unsigned short uwChannel)
{
    struct tdstMorphChannelList_* p_stMorph;

    if (hMorphList == NULL) { return -1; }
    for (p_stMorph = hMorphList->hFirstElementDyn; p_stMorph != NULL; p_stMorph = p_stMorph->hNextBrotherDyn)
    {
        if (p_stMorph->uwChannelNumber == uwChannel)
        {
            return p_stMorph->MorphListIndex;
        }
        if (uwChannel < p_stMorph->uwChannelNumber)
        {
            return -1;
        }
    }
    return -1;
}

__inline void CHN_fn_vUpdateSPOFlagsInline(struct HIE_tdstSuperObject_* _hSOChannel, unsigned char _bActivate)
{
    unsigned int ulSpoFlags;

    if (g_DEMO_KeybTest != 2 && _hSOChannel)
    {
        ulSpoFlags = _hSOChannel->ulFlags;
        if (_bActivate)
            _hSOChannel->ulFlags = ulSpoFlags & ~0x83;
        else
            _hSOChannel->ulFlags = ulSpoFlags | 0x83;
    }
}

__inline unsigned char* inline_fn(unsigned char* arg0, unsigned int arg1)
{
    return ((unsigned char*)arg0) + arg1;
}

void fn_vFreeCSOList(struct tdstAChannel_** p_hChannelArray)
{
    struct tdstAChannel_* hArray;
    hArray = *p_hChannelArray;
    if (hArray != NULL)
    {
        HMU_fn_vFree((void**)&hArray, 1);
        hArray = NULL;
    }
}

void fn_vUpdateSPOFlagsOfChannelForActivation(struct HIE_tdstSuperObject_* _hSOChannel, unsigned char _bActivate)
{
    unsigned int ulSpoFlags;

    if (g_DEMO_KeybTest != 2 && _hSOChannel)
    {
        ulSpoFlags = _hSOChannel->ulFlags;
        if (_bActivate)
            _hSOChannel->ulFlags = ulSpoFlags & ~0x83;
        else
            _hSOChannel->ulFlags = ulSpoFlags | 0x83;
    }
}

void fn_vInitMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn** p_hMorphList)
{
    if (*p_hMorphList == NULL)
    {
        *p_hMorphList = (struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn*)HMU_fn_p_vMalloc(sizeof(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn), 1);
        (*p_hMorphList)->hFirstElementDyn = NULL;
        (*p_hMorphList)->hLastElementDyn = NULL;
        (*p_hMorphList)->lNumberOfElementsDyn = 0;
    }
}

void fn_vSetCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities)
{
    _p_stObject->h_StandardGame->ubf32Capabilities = _ubf32Capabilities;
}

#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MOR.h"
#include "PO.h"
#include "MEC.h"

#include "TMP.h"
#include "SPO.h"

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
        if (p_stMorph->uwChannelNumber > uwChannel)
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

void fn_vTakeControlOfChannel(struct tdstEngineObject_* _hActor, unsigned short _uwChannel, ACP_tdxBool _bControlled)
{
    unsigned int ulI;
    struct tdstAChannel_* p_stChannel;
    struct tdst3dData_* hCurrent3dData;
    unsigned int ulNumberOfChannels;

    hCurrent3dData = _hActor->h_3dData;
    p_stChannel = hCurrent3dData->hArrayOfChannels;
    if (p_stChannel != NULL)
    {
        ulNumberOfChannels = hCurrent3dData->ulNumberOfChannels;
        if (_uwChannel != 0xffff)
        {
            p_stChannel[_uwChannel].bControlledChannel = _bControlled;
        }
        else
        {
            for (ulI = 0; ulI < ulNumberOfChannels; ulI++, p_stChannel++)
            {
                p_stChannel->bControlledChannel = _bControlled;
            }
        }
    }
}

void fn_vTakeControlOfLipChannel(struct tdstEngineObject_* _hActor, unsigned short _uwChannel)
{
    static struct tdstAChannel_* p_stLastControlledChannel = NULL;
    struct tdstAChannel_* p_stChannel;

    if (_hActor == NULL && _uwChannel == 0)
    {
        p_stLastControlledChannel = NULL;
    }
    else
    {
        p_stChannel = _hActor->h_3dData->hArrayOfChannels;
        if (p_stChannel != NULL)
        {
            if (p_stLastControlledChannel != NULL)
            {
                p_stLastControlledChannel->bLipsChannel = 0;
                SND_fn_vResetLastMarker();
            }

            p_stChannel[_uwChannel].bLipsChannel = 1;
            p_stLastControlledChannel = &p_stChannel[_uwChannel];
        }
    }
}

void fn_vLooseControlOfLipChannel(struct tdstEngineObject_* _hActor, unsigned short _uwChannel)
{
    struct tdstAChannel_* p_stChannel;

    p_stChannel = _hActor->h_3dData->hArrayOfChannels;
    if (p_stChannel != NULL)
    {
        p_stChannel[_uwChannel].bLipsChannel = 0;
        SND_fn_vResetLastMarker();
    }
}

void fn_vUpdateSPOFlagsOfChannelForActivation(struct HIE_tdstSuperObject_* _hSOChannel, ACP_tdxBool _bActivate)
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

void fn_vActivateChannel(struct HIE_tdstSuperObject_* _hPerso, unsigned short _uwChannel, ACP_tdxBool _bActivate)
{
    struct tdst3dData_* h_3dData = M_GetMSHandle(_hPerso, 3dData);
    struct tdstAChannel_* p_stChannel;
    struct HIE_tdstSuperObject_* hModule;

    unsigned long ulNbChannels;
    struct tdstAChannel_* hChannelArray = fn_h3dDataGetChannelSOList(h_3dData);

    if (hChannelArray == NULL)
    {
        return;
    }

    ulNbChannels = h_3dData->ulNumberOfChannels;

    if (_uwChannel != 0xffff)
    {

        p_stChannel = &hChannelArray[_uwChannel];
        p_stChannel->bActiveChannel = _bActivate;
        hModule = p_stChannel->hZoomSupObject ? p_stChannel->hZoomSupObject : p_stChannel->hSupObject;
        fn_vUpdateSPOFlagsOfChannelForActivation(hModule, _bActivate);
    }
    else
    {

        unsigned long ulI;
        for (ulI = 0; ulI < ulNbChannels; ulI++)
        {
            p_stChannel = &hChannelArray[ulI];
            p_stChannel->bActiveChannel = _bActivate;
            hModule = p_stChannel->hZoomSupObject ? p_stChannel->hZoomSupObject : p_stChannel->hSupObject;
            fn_vUpdateSPOFlagsOfChannelForActivation(hModule, _bActivate);
        }
    }
}

struct tdstMorphChannelList_ *fn_p_stCreateMorphListElement(void)
{
    struct tdstMorphChannelList_ *p_stMorphList;

    p_stMorphList = (struct tdstMorphChannelList_ *)TMP_M_p_Malloc(sizeof(struct tdstMorphChannelList_));
    LST2_M_DynamicInitElement(p_stMorphList);

    return p_stMorphList;
}

void fn_vInitMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn** p_hMorphList)
{
    if (*p_hMorphList == NULL)
    {
        *p_hMorphList = (struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn*)HMU_fn_p_vMalloc(sizeof(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn), 1);
        LST2_M_DynamicInitAnchor(*p_hMorphList);
    }
}

void __cdecl fn_vFreeMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn * *p_hMorphList)
{
    if (*p_hMorphList == NULL) return;

    while (LST2_M_DynamicGetNumberOfElements(*p_hMorphList) > 0)
    {

        struct tdstMorphChannelList_ *p_hMorphElt = LST2_M_DynamicGetFirstElement(*p_hMorphList);

        LST2_M_DynamicIsolate(p_hMorphElt);

        fn_vFreeMorphListElement(p_hMorphElt);
    }
    TMP_M_Free(*p_hMorphList);
    *p_hMorphList = NULL;
}

void __cdecl fn_vPutMorphElementInChannel(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn * hMorphList, unsigned short uwChannel, ACP_tdxIndex IndexOfMorphList)
{
    struct tdstMorphChannelList_ *p_stMorph, *p_stMorph2;
    unsigned short uwIndex, uwNumOfElts;

    if (!hMorphList) return;

    uwNumOfElts = (unsigned short)LST2_M_DynamicGetNumberOfElements(hMorphList);
    LST2_M_DynamicForEachElementOf(hMorphList, p_stMorph2, uwIndex)
    {
        if (p_stMorph2->uwChannelNumber == uwChannel)

        {	p_stMorph2->MorphListIndex = IndexOfMorphList;
        break;
        }
        if (p_stMorph2->uwChannelNumber > uwChannel)

        {	break;
        }
    }
    if (!p_stMorph2)

    {
        p_stMorph = fn_p_stCreateMorphListElement();
        p_stMorph->uwChannelNumber = uwChannel;
        p_stMorph->MorphListIndex = IndexOfMorphList;
        LST2_M_DynamicAddTail(hMorphList, p_stMorph);
    }
    else
    {
        if (p_stMorph2->uwChannelNumber != uwChannel)

        {
            p_stMorph = fn_p_stCreateMorphListElement();
            p_stMorph->uwChannelNumber = uwChannel;
            p_stMorph->MorphListIndex = IndexOfMorphList;
            LST2_M_DynamicInsertBetween(p_stMorph, LST2_M_DynamicGetPrevElement(p_stMorph2), p_stMorph2);
        }
    }

    (void)uwNumOfElts;
}

void __cdecl fn_vRemoveChannelFromMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn * hMorphList, unsigned short uwChannel)
{
    struct tdstMorphChannelList_ *p_stMorph, *p_stMorph_Next;
    unsigned short uwIndex;

    if (!hMorphList) return;

    LST2_M_DynamicForEachMovingElementOf(hMorphList, p_stMorph, p_stMorph_Next, uwIndex)
    {
        if (p_stMorph->uwChannelNumber == uwChannel)
        {
            if (!LST2_M_DynamicGetNumberOfElements(hMorphList))  break;
            LST2_M_DynamicIsolate(p_stMorph);
            fn_vFreeMorphListElement(p_stMorph);
            break;
        }
    }
}

ACP_tdxIndex fn_hMorphListIndex(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphList, unsigned short uwChannel)
{
    struct tdstMorphChannelList_* p_stMorph;

    if (hMorphList == NULL) { return -1; }
    for (p_stMorph = hMorphList->hFirstElementDyn; p_stMorph != NULL; p_stMorph = p_stMorph->hNextBrotherDyn)
    {
        if (p_stMorph->uwChannelNumber == uwChannel)
        {
            return p_stMorph->MorphListIndex;
        }
        if (p_stMorph->uwChannelNumber > uwChannel)
        {
            return -1;
        }
    }
    return -1;
}

struct PO_tdstPhysicalObject_* __cdecl fn_hGetMorphedObjectInChannel(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn * hMorphList, unsigned short uwChannel)
{
    ACP_tdxIndex xIndex = fn_hMorphListIndex(hMorphList, uwChannel);
    return xIndex != -1 ? MOR_fn_hGetMorphedObject(xIndex) : NULL;
}

void fn_vSetCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities)
{
    _p_stObject->h_StandardGame->ubf32Capabilities = _ubf32Capabilities;
}

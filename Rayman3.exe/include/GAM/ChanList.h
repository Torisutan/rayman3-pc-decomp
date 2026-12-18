#ifndef __GAM_CHANLIST_H__
#define __GAM_CHANLIST_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct PO_tdstPhysicalObject_;
struct tdstAChannel_;
struct tdstEngineObject_;

struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn {
    struct tdstMorphChannelList_* hFirstElementDyn;
    struct tdstMorphChannelList_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstMorphChannelList_ {
    struct tdstMorphChannelList_* hNextBrotherDyn;
    struct tdstMorphChannelList_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hFatherDyn;
    unsigned short uwChannelNumber;
    short MorphListIndex;
};

extern unsigned short g_DEMO_KeybTest;

struct PO_tdstPhysicalObject_* fn_hGetMorphedObjectInChannel(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphList, unsigned short uwChannel);
ACP_tdxIndex fn_hMorphListIndex(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphList, unsigned short uwChannel);
void fn_vActivateChannel(struct HIE_tdstSuperObject_* _hPerso, unsigned short _uwChannel, ACP_tdxBool _bActivate);
void fn_vFreeCSOList(struct tdstAChannel_** p_hChannelArray);
void fn_vFreeMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn** p_hMorphList);
void fn_vInitMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn** p_hMorphList);
void fn_vLooseControlOfLipChannel(struct tdstEngineObject_* _hActor, unsigned short _uwChannel);
void fn_vPutMorphElementInChannel(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphList, unsigned short uwChannel, ACP_tdxIndex IndexOfMorphList);
void fn_vRemoveChannelFromMorphList(struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphList, unsigned short uwChannel);
void fn_vSetCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);
void fn_vTakeControlOfChannel(struct tdstEngineObject_* _hActor, unsigned short _uwChannel, ACP_tdxBool _bControlled);
void fn_vTakeControlOfLipChannel(struct tdstEngineObject_* _hActor, unsigned short _uwChannel);
void fn_vUpdateSPOFlagsOfChannelForActivation(struct HIE_tdstSuperObject_* _hSOChannel, ACP_tdxBool _bActivate);

#endif

#ifndef __GAM_CHANLIST_H__
#define __GAM_CHANLIST_H__

#include <stddef.h>

#include "SCT/Sector.h"

struct HIE_tdstSuperObject_;
struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn;
struct PO_tdstPhysicalObject_;
struct tdstAChannel_;
struct tdstEngineObject_;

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

#define C_ucUnknownChannel  ((unsigned char)0xFF)
#define C_wMaskForZoom			((unsigned short)0x8000)

static __inline
struct HIE_tdstSuperObject_ *fn_hGetSuperObjectInChannel(struct tdstAChannel_* hChannelArray, unsigned short uwChannelNumber)
{
	return (hChannelArray) ? hChannelArray[uwChannelNumber].hSupObject : NULL;
}

static __inline
struct HIE_tdstSuperObject_ *fn_hGetZoomSuperObjectInChannel(struct tdstAChannel_* hChannelArray, unsigned short uwChannelNumber)
{
	return (hChannelArray) ? hChannelArray[uwChannelNumber].hZoomSupObject : NULL;
}

#endif

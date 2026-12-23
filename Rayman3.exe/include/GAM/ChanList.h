#ifndef __GAM_CHANLIST_H__
#define __GAM_CHANLIST_H__

#include <stddef.h>

#include "AI/AIBase/AI_Struc.h"
#include "MTH/MTH3d.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/ActTable.h"
#include "AI/AIGame/EnumVar.h"
#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "GAM/Objinit.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
#include "AI/AIGame/EnumFild.h"
#include "AI/AIGame/EnumFunc.h"
#include "AI/AIGame/EnumKey.h"
#include "AI/AIGame/EnumOper.h"
#include "AI/AIGame/EnumProc.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
#include "acp_base.h"
#include "AI/AIGame/Procedur.h"
#include "COL/CollGO.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Family.h"
#include "GAM/GameEng.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/State.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtFunc.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_Str.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SCT/Sector.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "MEC/MECTools.h"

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

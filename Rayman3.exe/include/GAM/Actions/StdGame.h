#ifndef __GAM_ACTIONS_STDGAME_H__
#define __GAM_ACTIONS_STDGAME_H__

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
#include "AI/AIGame/ConvFild.h"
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
#include "IPT/IPT_KDef.h"
#include "IPT/IPT_Str.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "SCT/Sector.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstEngineObject_;
struct tdstStandardGame_;

ACP_tdxBool fn_bStandardGameIsAPlatform(struct HIE_tdstSuperObject_* hSupObj);
struct HIE_tdstSuperObject_* fn_h_StandardGameGetSuperObject(struct tdstStandardGame_* h_StdGame);
int fn_lStandardGameGetCustomLongSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex);
unsigned char fn_ucStandardGameGetTransparencyZoneMaxSO(struct HIE_tdstSuperObject_* hSupObj);
unsigned char fn_ucStandardGameGetTransparencyZoneMinSO(struct HIE_tdstSuperObject_* hSupObj);
unsigned char fn_ucStdGameCheckValidity(struct HIE_tdstSuperObject_* _h_SprObj);
unsigned int fn_ulSectInfoSizeOf(void);
unsigned int fn_ulStandardGameGetCustomBitsSO(struct HIE_tdstSuperObject_* hSupObj);
void fn_vSetHitPointsMaxToInitValue(struct tdstEngineObject_* _p_stObject);
void fn_vSetHitPointsToInitValue(struct tdstEngineObject_* _p_stObject);
void fn_vStandardGameGetCustomVectorSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, struct MTH3D_tdstVector_* _p_stVec);
void fn_vStandardGameSetCustomBitsSO(struct HIE_tdstSuperObject_* hSupObj, unsigned int ulCustomBits);
void fn_vStandardGameSetCustomFloatSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, float _xValue);
void fn_vStandardGameSetCustomLongSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, int _lValue);
void fn_vStandardGameSetCustomVectorSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, struct MTH3D_tdstVector_* _p_stVec);
void fn_vStandardGameSetSuperObject(struct tdstStandardGame_* h_StdGame, struct HIE_tdstSuperObject_* h_SuperObject);
void fn_vStdGameAlloc(struct tdstEngineObject_* p_stObject);
void fn_vStdGameCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vStdGameDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vStdGameFree(struct tdstEngineObject_* p_stObject);
void fn_vStdGameInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
float fn_xStandardGameGetCustomFloatSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex);

#define GAM_C_Always	0x10
#define GAM_C_AlwaysActive	0x40

#define GAM_C_Activable				0x02
#define GAM_C_Active				0x04
#define GAM_C_CustBitCameraHit					0x02000000
#define GAM_C_DesactivateAtAll		0x01

INLINE
unsigned char fn_bf1StandardGameGetIsActivable(struct tdstStandardGame_* h_StdGame)
    { return(unsigned char)(h_StdGame->ucMiscFlags & GAM_C_Activable ? TRUE : FALSE); }

INLINE
unsigned char fn_bf1StandardGameGetIsActive(struct tdstStandardGame_* h_StdGame)
    { return(unsigned char)(h_StdGame->ucMiscFlags & GAM_C_Active ? TRUE : FALSE); }

INLINE
unsigned char fn_bf1StandardGameGetIsDesactivateAtAll(struct tdstStandardGame_* h_StdGame)
{ return(unsigned char)(h_StdGame->ucMiscFlags & GAM_C_DesactivateAtAll ? TRUE : FALSE); }

INLINE
enum tdeObjectinitInit_ fn_eStandardGameGetInitFlagWhenDeadOrTaken(struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->eInitFlagWhenDeadOrTaken); }

INLINE
unsigned char fn_ucStandardGameGetHitPoints(struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->ucHitPoints); }

INLINE
unsigned char fn_ucStandardGameGetHitPointsMax(struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->ucHitPointsMax); }

INLINE
unsigned char fn_ucStandardGameGetHitPointsMaxMax(struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->ucHitPointsMaxMax); }

INLINE
unsigned char fn_ucStandardGameGetPlatFormType(struct tdstStandardGame_* h_StdGame)
    { return h_StdGame->ucPlatFormType; }

INLINE
unsigned long fn_ulStandardGameGetCustomBits(struct tdstStandardGame_* _hStdGame)
    { return _hStdGame->ulCustomBits; }

INLINE
void fn_vStandardGameSetHitPoints(struct tdstStandardGame_* h_StdGame,unsigned char ucHitPoints)
    { h_StdGame->ucHitPoints=ucHitPoints; }

INLINE
void fn_vStandardGameSetHitPointsMax(struct tdstStandardGame_* h_StdGame,unsigned char ucHitPoints)
    { h_StdGame->ucHitPointsMax=ucHitPoints; }

INLINE
void fn_vStandardGameSetIsActivable(struct tdstStandardGame_* h_StdGame,unsigned char bf1IsActivable)
    {
      if(bf1IsActivable)
		h_StdGame->ucMiscFlags |= GAM_C_Activable;
	  else
		h_StdGame->ucMiscFlags &= ~GAM_C_Activable;
    }

INLINE
void fn_vStandardGameSetIsActive(struct tdstStandardGame_* h_StdGame,unsigned char bf1IsActive)
    {
      if(bf1IsActive)
		h_StdGame->ucMiscFlags |= GAM_C_Active;
	  else
		h_StdGame->ucMiscFlags &= ~GAM_C_Active;
    }

INLINE
void fn_vStandardGameSetIsDesactivateAtAll(struct tdstStandardGame_* h_StdGame,unsigned char bf1IsDesactivateAtAll)
    {
      if(bf1IsDesactivateAtAll)
		h_StdGame->ucMiscFlags |= GAM_C_DesactivateAtAll;
	  else
		h_StdGame->ucMiscFlags &= ~GAM_C_DesactivateAtAll;
    }

#endif

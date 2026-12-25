#ifndef __GAM_ACTIONS_STDGAME_H__
#define __GAM_ACTIONS_STDGAME_H__

#include "AI/AIGame/ConvFild.h"
#include "GAM/STRUCTUR/StdObjSt.h"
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
unsigned int fn_ulStdGameSizeOf(void);

#define GAM_C_Always	0x10
#define GAM_C_AlwaysActive	0x40

typedef struct tdstStandardGame_ *MS_tdxHandleToStandardGame;
#define GAM_C_Activable				0x02
#define GAM_C_Active				0x04
#define GAM_C_AllSecondPassDone		0x08
#define GAM_C_CustBitActorHasShadow				0x00000100
#define GAM_C_CustBitCameraHit					0x02000000
#define GAM_C_CustBitNeedModuleMatrices			0x00000002
#define GAM_C_CustBitNoAI						0x00010000
#define GAM_C_CustBitNoAIWhenTooFar				0x00080000
#define GAM_C_CustBitNoAnimPlayerWhenTooFar		0x00040000
#define GAM_C_CustBitNoMecaWhenTooFar			0x00400000
#define GAM_C_CustBitNoMechanic					0x00008000
#define GAM_C_CustBitOutOfVisibility			0x00000800
#define GAM_C_CustBitProjectile					0x00000008
#define GAM_C_CustBitRayman						0x80000000
#define GAM_C_CustBitShadowOnMe					0x00000200
#define GAM_C_CustBitUnfreezable				0x00100000
#define GAM_C_CustBitUnseenFrozen				0x00001000
#define GAM_C_CustBitUsesTransparencyZone		0x00200000
#define GAM_C_DesactivateAtAll		0x01
#define GAM_C_SavedMiscFlags		(GAM_C_DesactivateAtAll|GAM_C_Activable|GAM_C_Active)
#define GAM_C_TooFar				0x80
#define GAM_C_UselessCulling		0x20

INLINE
unsigned char fn_bIsAllSecondPassDone(struct tdstStandardGame_* h_StdGame)
    { return(unsigned char)(h_StdGame->ucMiscFlags & GAM_C_AllSecondPassDone ? TRUE : FALSE); }

INLINE
unsigned char fn_bStandardGameIsTooFar(struct tdstStandardGame_* h_StdGame)
	{ return(unsigned char)(h_StdGame->ucMiscFlags & GAM_C_TooFar ? TRUE : FALSE); }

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
    { return((enum tdeObjectinitInit_)h_StdGame->eInitFlagWhenDeadOrTaken); }

INLINE
enum tdeObjectinitInit_ fn_eStandardGameGetInitFlagWhenOutOfZone(struct tdstStandardGame_* h_StdGame)
    { return((enum tdeObjectinitInit_)h_StdGame->eInitFlagWhenOutOfZone); }

INLINE
tdObjectType fn_otStandardGameGetPersonalType(struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->otObjectPersonalType); }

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
unsigned char fn_ucStandardGameGetTractionFactor(struct tdstStandardGame_* h_StdGame)
    { return ( h_StdGame->ucTractionFactor ); }

static __inline
unsigned long fn_ulStandardGameGetAICustomBits(struct tdstStandardGame_* _hStdGame)
    { return _hStdGame->ulAICustomBits; }

INLINE
unsigned long fn_ulStandardGameGetCustomBits(struct tdstStandardGame_* _hStdGame)
    { return _hStdGame->ulCustomBits; }

INLINE
unsigned long fn_ulStandardGameGetLastTrame(struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->ulLastTrame); }

static __inline
void fn_vStandardGameSetAICustomBits(struct tdstStandardGame_* _hStdGame,unsigned long _ulAICustomBits)
    { _hStdGame->ulAICustomBits = _ulAICustomBits; }

INLINE
void fn_vStandardGameSetCustomBits(struct tdstStandardGame_* _hStdGame,unsigned long _ulCustomBits)
    { _hStdGame->ulCustomBits = _ulCustomBits; }

INLINE
void fn_vStandardGameSetHitPoints(struct tdstStandardGame_* h_StdGame,unsigned char ucHitPoints)
    { h_StdGame->ucHitPoints=ucHitPoints; }

INLINE
void fn_vStandardGameSetHitPointsMax(struct tdstStandardGame_* h_StdGame,unsigned char ucHitPoints)
    { h_StdGame->ucHitPointsMax=ucHitPoints; }

INLINE
void fn_vStandardGameSetInitFlagWhenDeadOrTaken(struct tdstStandardGame_* h_StdGame,enum tdeObjectinitInit_ eInitFlagWhenDeadOrTaken)
    { h_StdGame->eInitFlagWhenDeadOrTaken=eInitFlagWhenDeadOrTaken; }

INLINE
void fn_vStandardGameSetInitFlagWhenOutOfZone(struct tdstStandardGame_* h_StdGame,enum tdeObjectinitInit_ eInitFlagWhenOutOfZone)
    { h_StdGame->eInitFlagWhenOutOfZone=eInitFlagWhenOutOfZone; }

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

INLINE
void fn_vStandardGameSetLastTrame(struct tdstStandardGame_* h_StdGame,unsigned long ulLastTrame)
{ h_StdGame->ulLastTrame=ulLastTrame; }

static __inline
void fn_vStandardGameSetPersonalType(struct tdstStandardGame_* h_StdGame,tdObjectType otPersonalType)
    { h_StdGame->otObjectPersonalType=otPersonalType; }

INLINE
void fn_vStandardGameSetTooFar(struct tdstStandardGame_* h_StdGame,ACP_tdxBool _bTooFar)
    { if(_bTooFar) h_StdGame->ucMiscFlags |= GAM_C_TooFar; else h_StdGame->ucMiscFlags &= ~GAM_C_TooFar; }

INLINE
void fn_vStandardGameSetTooFarLimit(struct tdstStandardGame_* _hStdGame, unsigned char _ucTooFarLimit)
    { _hStdGame->ucTooFarLimit = _ucTooFarLimit; }

INLINE
void fn_vStandardGameSetTransparencyZoneMax(struct tdstStandardGame_* _hStdGame, unsigned char _ucTransparencyZoneMax)
	{ _hStdGame->ucTransparencyZoneMax = _ucTransparencyZoneMax; }

INLINE
void fn_vStandardGameSetTransparencyZoneMin(struct tdstStandardGame_* _hStdGame, unsigned char _ucTransparencyZoneMin)
	{ _hStdGame->ucTransparencyZoneMin = _ucTransparencyZoneMin; }

INLINE
void fn_vStandardGameSetUselessCulling(struct tdstStandardGame_* h_StdGame,ACP_tdxBool _bUseless)
    { if(_bUseless) h_StdGame->ucMiscFlags |= GAM_C_UselessCulling; else h_StdGame->ucMiscFlags &= ~GAM_C_UselessCulling; }

#endif

#ifndef __GAM_ACTIONS_STDGAME_H__
#define __GAM_ACTIONS_STDGAME_H__

#include "MTH/MTH3d.h"
#include "GAM/Objinit.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstEngineObject_;

struct tdstStandardGame_ {
    int otObjectFamilyType;
    int otObjectModelType;
    int otObjectPersonalType;
    struct HIE_tdstSuperObject_* h_SuperObject;
    unsigned char eInitFlagWhenOutOfZone;
    unsigned char eInitFlagWhenDeadOrTaken;
    unsigned int ulLastTrame;
    unsigned int ubf32Capabilities;
    unsigned char ucTractionFactor;
    unsigned char ucHitPoints;
    unsigned char ucHitPointsMax;
    unsigned char ucHitPointsMaxMax;
    unsigned int ulCustomBits;
    unsigned int ulAICustomBits;
    unsigned char ucPlatFormType;
    unsigned char ucMiscFlags;
    unsigned char ucTransparencyZoneMin;
    unsigned char ucTransparencyZoneMax;
    unsigned int ulSaveCustomBits;
    unsigned int ulSaveAICustomBits;
    unsigned char ucSaveHitPoints;
    unsigned char ucSaveHitPointsMax;
    unsigned char ucSaveMiscFlags;
    unsigned char ucTooFarLimit;
    unsigned char ucImportance;
    unsigned char ucOptional;
    float a_xCustomFloats[2];
    int a_lCustomLongs[2];
    struct MTH3D_tdstVector_ a_stCustomVectors[2];
};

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

#endif

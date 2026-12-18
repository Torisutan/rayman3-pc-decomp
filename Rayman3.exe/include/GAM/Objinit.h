#ifndef __GAM_OBJINIT_H__
#define __GAM_OBJINIT_H__

#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;
struct tdstFamilyList_;

enum tdeObjectTreeInit_ {
    OTI_WhenGameStart = 0,
    OTI_MapLoaded = 1,
    OTI_ReinitTheMap = 2,
    OTI_LoadSavedGame = 3,
    OTI_PlayerDead = 4,
    OTI_WhenGoOutOfZone = 4,
    OTI_Always = 4,
    OTI_AlwaysCreated = 5,
};

struct tdstStructureHandleFunction_ {
    void (*p_fn_vCopyCloneMSFunction)(struct tdstEngineObject_*, struct tdstEngineObject_*);
    unsigned int (*p_fn_ulSizeOfFunction)(void);
    void (*p_fn_vAllocFunction)(struct tdstEngineObject_*);
    void (*p_fn_vFreeFunction)(struct tdstEngineObject_*);
    void (*p_fn_vInitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
    void (*p_fn_vDesinitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
};

extern int g_lSoundObjectTypeAnim;
extern struct tdstStructureHandleFunction_ g_a_stStructureHandleFunction[12];
extern unsigned char g_ucGameModuleId;

void SND_fn_vKillAllObjectTypeSound(int s32_TypeId);
void __stdcall SND_fn_vKillAllObjectSound(void);
extern void SND_fn_vKillObjectSound2(struct HIE_tdstSuperObject_* p_stSuperObject, int s32_TypeId);
unsigned char GAM_fn_bIsActorToLoad(unsigned char ucActorId);
unsigned char GAM_fn_bIsFamilyToLoad(unsigned char ucFamilyId);
void GAM_fn_vInitActorsToLoad(void);
void GAM_fn_vInitFamiliesToLoad(void);
void GAM_fn_vSetActorToLoad(struct tdstEngineObject_* p_stEngineObject);
void GAM_fn_vSetFamilyToLoad(struct tdstFamilyList_* h_Family);
void InitSectorCache(void);
void fn_vDesactiveAnObject(struct tdstEngineObject_* p_stObject);
void fn_vDesinitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType);
void fn_vForceActiveAnObject(struct tdstEngineObject_* p_stObject);
void fn_vForceReinitAllObjects(void);
void fn_vInitAllObjectTree(enum tdeObjectTreeInit_ eObjIniType, struct HIE_tdstSuperObject_* p_stSupObject);
void fn_vInitAllObjectsWhenMapJustLoaded(void);
void fn_vInitAllObjectsWhenNewGameStart(void);
void fn_vInitAllObjectsWhenPlayerDead(void);
void fn_vInitAllObjectsWhenSavedGameJustLoaded(void);
void fn_vInitObjectsWhenPlayerChangeSector(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* hCurrentSector, struct HIE_tdstSuperObject_* hPreviousSector);
void fn_vInitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType);
void fn_vKillEngineObjectOrAlwaysByPointer(struct tdstEngineObject_* p_stObject);
void fn_vPartiallyDestroyHierarchy(struct HIE_tdstSuperObject_* p_stSuperObject);
void fn_vReInitActorsWhenSectorBecomesActive(struct HIE_tdstSuperObject_* _hSector);
void fn_vRemoveCharactersFromTransitionSector(struct HIE_tdstSuperObject_* _hSprObjSector);
void fn_vRemoveWorldSectInfo(void);
void fn_vSnifThePlayerIsDead(void);
void fn_vSnifThePlayerIsDeadWithResurrectionAt(struct HIE_tdstSuperObject_* _hCharacterPositionOne, struct HIE_tdstSuperObject_* _hCharacterPositionTwo);

__inline struct MTH3D_tdstVector_* POS_fn_p_stGetTranslationVector(struct MAT_tdstTransformation_* hMatrix)
{
    return (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_3;
}

#endif

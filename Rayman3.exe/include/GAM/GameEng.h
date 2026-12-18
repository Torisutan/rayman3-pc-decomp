#ifndef __GAM_GAMEENG_H__
#define __GAM_GAMEENG_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct SECT_tdstListOfSOSectorsInActivityInteraction_ {
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hNextBrotherSLk;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
};

extern struct HIE_tdstSuperObject_* gp_stDynamicWorld;
extern struct HIE_tdstSuperObject_* gp_stInactiveDynamicWorld;
extern unsigned int g_a2_ulPos[2];
extern unsigned int g_a2_ulSize[2];
extern int g_bCinemascopeOn;
extern struct MAT_tdstTransformation_* g_p_stCurrentMatrix;
extern struct MAT_tdstTransformation_* HIE_g_hCurrentMatrix;

int DEMO_fn_bUpdateDynamicHierarchy(void);
unsigned char GAM_fn_bIsCharacterActive(struct HIE_tdstSuperObject_* hSuperObj);
int GAM_fn_lGetNbPersoActive(void);
void GAM_fn_vAddActorsFromNewlyActiveSectors(void);
void GAM_fn_vAddAlwaysActiveActors(unsigned char _bIsAnInit);
void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void);
void GAM_fn_vUpdateDynamicHierarchy_New(void);
void GAM_fn_vUpdateTooFarFlag(struct HIE_tdstSuperObject_* _hSO);
void GLI_vRefreshAllCyclingTextures(float);
extern void HIE_fn_vSuperObjectAddHead(struct HIE_tdstSuperObject_* hFather, struct HIE_tdstSuperObject_* hChild);
extern void HIE_fn_vSuperObjectAddTail(struct HIE_tdstSuperObject_* hFather, struct HIE_tdstSuperObject_* hChild);
void SND_fn_vSynchroSound(void);
void fn_vClearDynamicHierarchy(struct HIE_tdstSuperObject_* _hSOCurrentSector);
void fn_vDesinitInactivePerso(void);
void fn_vDestructAllFatherSonLinks(void);
void fn_vEngine(void);
void fn_vReputCharacterSuperObjectAtTheWorld(struct HIE_tdstSuperObject_* h_SupObject);
void fn_vToggleCinemascope(int bValue);
void fn_vTreatCameraHierarchy(struct HIE_tdstSuperObject_* hSuperObj, ACP_tdxBool bForcedActivity);
void fn_vTreatDynamicHierarchy(struct HIE_tdstSuperObject_* hSuperObj, struct HIE_tdstSuperObject_* hMainChar, struct MTH3D_tdstVector_* p_stMainCharTranslation);
void fn_vTreatDynamicHierarchyOfPlatForms(struct HIE_tdstSuperObject_* hSuperObj);

#endif

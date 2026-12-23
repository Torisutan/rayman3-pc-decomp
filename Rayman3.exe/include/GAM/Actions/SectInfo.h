#ifndef __GAM_ACTIONS_SECTINFO_H__
#define __GAM_ACTIONS_SECTINFO_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "MTH/MTH3d.h"
#include "GAM/Objinit.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct SECT_tdstListOfSOCharacters_;
struct tdstEngineObject_;

struct SCT_tdstListOfSoundEvent_ {
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    union _SND_tduRefEvt uSoundEvent;
    struct SCT_tdstListOfSoundEvent_* hNextBrotherSLk;
};

struct tdstSectInfo_ {
    struct HIE_tdstSuperObject_* hCurrentSector;
    struct SECT_tdstListOfSOCharacters_* hNodeInSector;
    struct MTH3D_tdstVector_ stPreviousPosition;
    struct HIE_tdstSuperObject_* hSectorSynchroCharacter;
};

struct HIE_tdstSuperObject_* GAM_fn_hGetCurrentSector(struct HIE_tdstSuperObject_* _hCharacter);
void GAM_fn_vSectInfoTestChangeSectorForCharacter(struct HIE_tdstSuperObject_* _hCharacter);
void GAM_fn_vSetObjectSectorSynchro(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* hSynchroCharacter);
ACP_tdxBool fn_bIsInFix(struct tdstEngineObject_* p_stObject);
struct HIE_tdstSuperObject_* fn_h_SectInfoGetCurrentSector(struct tdstSectInfo_* h_SectInfo);
unsigned int fn_ulMicroSizeOf(void);
void fn_vInsertLightInSectorList(struct HIE_tdstSuperObject_* hSector, struct HIE_tdstSuperObject_* hCharacter);
void fn_vInsertObjectInSectorList(struct HIE_tdstSuperObject_* hSector, struct HIE_tdstSuperObject_* hCharacter);
void fn_vRemoveObjectInSectorList(struct HIE_tdstSuperObject_* hCharacter);
void fn_vSectInfoAlloc(struct tdstEngineObject_* p_stObject);
void fn_vSectInfoCopyClone(void);
void fn_vSectInfoDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vSectInfoFree(struct tdstEngineObject_* p_stObject);
void fn_vSectInfoInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vSectInfoInitForSingleCharacter(struct HIE_tdstSuperObject_* hCharacter, struct MTH3D_tdstVector_* hPosition);
void fn_vSectInfoSetCurrentSector(struct tdstSectInfo_* h_SectInfo, struct HIE_tdstSuperObject_* hCurrentSector);

#endif

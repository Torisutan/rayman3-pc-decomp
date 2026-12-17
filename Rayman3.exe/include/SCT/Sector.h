#ifndef __SCT_SECTOR_H__
#define __SCT_SECTOR_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
#include "MTH/MTH3d.h"

struct GLI_tdstLight_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct SCT_tdstListOfSoundEvent_;
struct SECT_tdstListOfSOSectorsInActivityInteraction_;
struct SECT_tdstListOfSOSectorsInCollisionInteraction_;
struct SECT_tdstListOfSOSectorsInGraphicInteraction_;
struct SECT_tdstListOfStaticLights_;

typedef union {
    struct MTH3D_tdstVector_ v;
    unsigned int i[3];
} SECT_tduVectorWords_;

struct LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt {
    struct SCT_tdstListOfSoundEvent_* hFirstElementSLk;
    struct SCT_tdstListOfSoundEvent_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt {
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hFirstElementSLk;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn {
    struct SECT_tdstListOfSOCharacters_* hFirstElementDyn;
    struct SECT_tdstListOfSOCharacters_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt {
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hFirstElementSLk;
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn {
    struct SECT_tdstListOfDNMLights_* hFirstElementDyn;
    struct SECT_tdstListOfDNMLights_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt {
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hFirstElementSLk;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt {
    struct SECT_tdstListOfStaticLights_* hFirstElementSLk;
    struct SECT_tdstListOfStaticLights_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct SECT_tdstListOfDNMLights_ {
    struct GLI_tdstLight_* hDNMLights;
    struct SECT_tdstListOfDNMLights_* hNextBrotherDyn;
    struct SECT_tdstListOfDNMLights_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn* hFatherDyn;
};

struct SECT_tdstListOfSOCharacters_ {
    struct HIE_tdstSuperObject_* hPointerOfCharacter;
    struct SECT_tdstListOfSOCharacters_* hNextBrotherDyn;
    struct SECT_tdstListOfSOCharacters_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn* hFatherDyn;
};

struct SECT_tdstSector_ {
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn stListOfCharacters;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt stListOfStaticLights;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn stListOfDNMLights;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt stListOfSectorsInGraphicInteraction;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt stListOfSectorsInCollisionInteraction;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt stListOfSectorsInActivityInteraction;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt stListOfSectorsInSoundInteraction;
    struct LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt stListOfSoundEvent;
    struct MTH3D_tdstVector_ stMinMaxPoints[2];
    float xZFar;
    unsigned char xVirtual;
    char cCameraType;
    char cCounter;
    char cPriority;
    int pSkyVisualMaterial;
    unsigned char FogIntensity;
    struct HIE_tdstSuperObject_* h_PreviousSectorInList;
    struct HIE_tdstSuperObject_* h_NextSectorInList;
    int lModifierMulIntensity;
    int lModifierAddIntensity;
    unsigned int glOpaqueDisplayList;
    unsigned int glTransparentDisplayList;
    char cCurrentActivity;
    char cWantedActivity;
    unsigned char ucInList;
    int xTransition;
    union _SND_tduRefEvt hTransitionSoundEvent;
};

void SCT_fn_vGetSymMatrixOfCameraInMirror(struct MAT_tdstTransformation_* hMatrixOfCamera, struct MAT_tdstTransformation_* hMatrixOfSymCamera, struct MTH3D_tdstVector_* pstGlobalPositionOfSymCamera, struct MTH3D_tdstVector_* pstGlobalNormalOfMirror, struct MTH3D_tdstVector_* pstGlobalPointOfMirror);
void SCT_fn_vTestChangeSectorWithHistory(void* _pUnused, struct MTH3D_tdstVector_* _p_stAfterAbsolutePosition, struct HIE_tdstSuperObject_** _p_hSectorSOWhereIWas);
int SECT_fn_bIsInBorderBox(struct MTH3D_tdstVector_* _p_stPosition, struct SECT_tdstSector_* _hSector);
int SECT_fn_bIsSectorNewlyActive(struct HIE_tdstSuperObject_* _hSectorObject);
int SECT_fn_bIsSectorNewlyInactive(struct HIE_tdstSuperObject_* _hSectorObject);
unsigned char SECT_fn_bIsThisSectorVirtual(struct HIE_tdstSuperObject_* _hSprObjSector);
int SECT_fn_cSetWantedActivity(struct HIE_tdstSuperObject_* _hSectorObject, char _cWantedActivity);
struct SECT_tdstListOfSOCharacters_* SECT_fn_hCreateElementLstCharacter(void);
struct SECT_tdstListOfDNMLights_* SECT_fn_hCreateElementLstDNMLights(void);
struct HIE_tdstSuperObject_* SECT_fn_hResearchInWhatSectorIAm(struct HIE_tdstSuperObject_* SECT_hFatherSector, struct MTH3D_tdstVector_* p_stAbsolutePosition);
struct HIE_tdstSuperObject_* SECT_fn_hResolveSectorNextActivity(struct HIE_tdstSuperObject_* _hSectorObject);
struct MTH3D_tdstVector_* SECT_fn_p_stGetMaxPointInBorder(struct SECT_tdstSector_* _hSector);
struct MTH3D_tdstVector_* SECT_fn_p_stGetMinPointInBorder(struct SECT_tdstSector_* _hSector);
void SECT_fn_vAddHeadCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode);
void SECT_fn_vAddTailCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode);
void SECT_fn_vAddTailDNMLightsListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfDNMLights_* hNode);
void SECT_fn_vGetMaxPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMaxPoint);
void SECT_fn_vInitActivationSector(struct HIE_tdstSuperObject_* hSectorRoot);
void SECT_fn_vIsolateCharListNode(struct SECT_tdstListOfSOCharacters_* hNode);
void SECT_fn_vIsolateDNMLightsListNode(struct SECT_tdstListOfDNMLights_* hNode);
void SECT_fn_vSetCharacterPointerInCharacterList(struct SECT_tdstListOfSOCharacters_* hCharacterElement, struct HIE_tdstSuperObject_* hSectorSuperObject);
void SECT_fn_vSetHandleOfLightsInDNMLightsList(struct SECT_tdstListOfDNMLights_* hDNMLightsElement, struct GLI_tdstLight_* hDNMLights);
char fn_cGetSectorCameraType(struct HIE_tdstSuperObject_* _hSprObjSector);
float fn_xGetSectorZFar(struct HIE_tdstSuperObject_* _hSprObjSector);

#endif

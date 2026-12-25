#ifndef __SCT_SECTOR_H__
#define __SCT_SECTOR_H__

#include "AI/AIBase/AI_Struc.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WPWayPt.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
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
#include "GAM/Actions/cineinfo.h"
#include "GAM/Family.h"
#include "GAM/Micros.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/ObjsTbls.h"
#include "GAM/STRUCTUR/State.h"
#include "GEO/Element.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtProto.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_Str.h"
#include "LST/LstDef2.h"
#include "MEC/DNMRepor.h"
#include "MEC/MecBase.h"
#include "MEC/dnmdynam.h"
#include "MOR/specif/morph.h"
#include "PCS/PCS_Str.h"
#include "PO/POStruc.h"
#include "SPO/HieDef.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/light_st.h"
#include "GLI/Specif/mater_st.h"

struct AI_tdstMind_;
struct CINE_tdstChannelLink_;
struct COL_tdstBoundingSphere_;
struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstLight_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct GMT_tdstGameMaterial_;
struct IPO_tdstInstanciatedPhysicalObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;
struct tdstAnim3d_;
struct tdstCineinfo_;
struct tdstCollSet_;
struct tdstComport_;
struct tdstCouple_;
struct tdstDynam_;
struct tdstFamilyList_;
struct tdstMSLight_;
struct tdstMSSound_;
struct tdstMSWay_;
struct tdstMicro_;
struct tdstObjectsTablesList_;
struct tdstSectInfo_;
struct tdstState_;

typedef union {
    struct MTH3D_tdstVector_ v;
    unsigned int i[3];
} SECT_tduVectorWords_;

struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn {
    struct CINE_tdstChannelLink_* hFirstElementDyn;
    struct CINE_tdstChannelLink_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstSubAnim_ {
    struct tdstSubAnim_* hNextBrotherSLk;
    struct tdstAnim3d_* p_stSubAnim;
};

struct CINE_tdstCineActor_ {
    struct tdstSubAnim_ stSubAnim;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    char szAnimation[255];
    struct tdstEngineObject_* p_stActor;
    struct tdstState_* p_stStateAfterCine;
    struct tdstState_* p_stStateDuringCine;
    struct tdstState_* p_stTmpStateForActor;
    unsigned char bSkipIA;
    unsigned char bSkipMeca;
    unsigned char bPreviousIAState;
    unsigned char bPreviousMecaState;
    unsigned char ucRepeatAnimation;
    signed char scSpeedAnim;
    unsigned char bMoveActorAtTheBegin;
    struct HIE_tdstSuperObject_* hSPORef;
    unsigned char bMoveActorAtTheEnd;
    unsigned short usChannel;
    unsigned char bPlayingAnim;
    unsigned char bIsASubAnim;
    unsigned char bChangeComportBegin;
    struct tdstComport_* p_stIntelBegin;
    unsigned char bChangeReflexBegin;
    struct tdstComport_* p_stReflexBegin;
    unsigned char bChangeComportEnd;
    struct tdstComport_* p_stIntelEnd;
    unsigned char bChangeReflexEnd;
    struct tdstComport_* p_stReflexEnd;
    unsigned char bUseSoundRequestBegin;
    unsigned char bUseVoiceRequestBegin;
    unsigned char bUseMusicRequestBegin;
    unsigned char bUseAmbianceRequestBegin;
    struct _SND_tdstBlockEvent* pSoundRequestBegin;
    struct _SND_tdstBlockEvent* pVoiceRequestBegin;
    struct _SND_tdstBlockEvent* pMusicRequestBegin;
    struct _SND_tdstBlockEvent* pAmbianceRequestBegin;
    unsigned char bUseSoundRequestEnd;
    unsigned char bUseVoiceRequestEnd;
    unsigned char bUseMusicRequestEnd;
    unsigned char bUseAmbianceRequestEnd;
    struct _SND_tdstBlockEvent* pSoundRequestEnd;
    struct _SND_tdstBlockEvent* pVoiceRequestEnd;
    struct _SND_tdstBlockEvent* pMusicRequestEnd;
    struct _SND_tdstBlockEvent* pAmbianceRequestEnd;
    struct CINE_tdstCine_* pCine;
    struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn hChannelLink;
    struct CINE_tdstCineActor_* hNextBrotherDyn;
    struct CINE_tdstCineActor_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn* hFatherDyn;
};

struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn {
    struct CINE_tdstCineActor_* hFirstElementDyn;
    struct CINE_tdstCineActor_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct CINE_tdstCine_ {
    struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn hActorList;
    struct CINE_tdstCine_* hNextBrotherDyn;
    struct CINE_tdstCine_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn* hFatherDyn;
    unsigned char bPlaying;
    int lGenerateEvent;
    char szName[255];
};

struct HIE_tdstModifierObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    int lMulIntensity;
    int lAddIntensity;
};

union HIE_tduLinkedObject_ {
    float xFloat;
    struct HIE_tdstSuperObject_* p_stSuperObject;
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct PO_tdstPhysicalObject_* p_stPhysicalObject;
    struct IPO_tdstInstanciatedPhysicalObject_* p_stInstanciatedPhysicalObject;
    struct SECT_tdstSector_* p_stSector;
    struct tdstEngineObject_* p_stCharacter;
    struct GLI_tdstLight_* p_stLight;
    struct HIE_tdstModifierObject_* p_stModifierObject;
    void* p_Void;
};

struct HIE_tdstSuperObject_ {
    unsigned int ulTypeOfLinkedObject;
    union HIE_tduLinkedObject_ hLinkedObject;
    struct HIE_tdstSuperObject_* hFirstElementDyn;
    struct HIE_tdstSuperObject_* hLastElementDyn;
    int lNumberOfElementsDyn;
    struct HIE_tdstSuperObject_* hNextBrotherDyn;
    struct HIE_tdstSuperObject_* hPrevBrotherDyn;
    struct HIE_tdstSuperObject_* hFatherDyn;
    struct MAT_tdstTransformation_* hLocalMatrix;
    struct MAT_tdstTransformation_* hGlobalMatrix;
    int lLastComputeFrame;
    int lDrawModeMask;
    unsigned int ulFlags;
    struct COL_tdstBoundingSphere_* hVisualBoundingVolume;
    struct COL_tdstBoundingSphere_* hCollideBoundingVolume;
    struct MTH3D_tdstVector_ stSemiLookAtVector;
    float fTransparenceLevel;
    unsigned int ulOutlineColor;
    int lDisplayPrioriry;
    int lIL_Status;
    struct MTH3D_tdstVector_ stIL_AmbientColor;
    struct MTH3D_tdstVector_ stIL_ParallelDirection;
    struct MTH3D_tdstVector_ stIL_ParallelColor;
    unsigned char ucSuperImposedOnWhichViewport;
    unsigned char bIsSPO;
    unsigned char xTransition;
};

struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn {
    struct tdstMorphChannelList_* hFirstElementDyn;
    struct tdstMorphChannelList_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn {
    struct CINE_tdstCine_* hFirstElementDyn;
    struct CINE_tdstCine_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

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

struct LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt {
    struct tdstCollideZdxList_* hFirstElementSLk;
    struct tdstCollideZdxList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt {
    struct tdstZdxIndexList_* hFirstElementSLk;
    struct tdstZdxIndexList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt {
    struct tdstZoneSetEncapsulation_* hFirstElementSLk;
    struct tdstZoneSetEncapsulation_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn {
    struct tdstSubAnimInUse_* hFirstElementDyn;
    struct tdstSubAnimInUse_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct SCT_tdstListOfSoundEvent_ {
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    union _SND_tduRefEvt uSoundEvent;
    struct SCT_tdstListOfSoundEvent_* hNextBrotherSLk;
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

struct SECT_tdstListOfSOSectorsInActivityInteraction_ {
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hNextBrotherSLk;
};

struct SECT_tdstListOfSOSectorsInCollisionInteraction_ {
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hNextBrotherSLk;
};

struct SECT_tdstListOfSOSectorsInGraphicInteraction_ {
    short wLevelOfDetail;
    char cDisplayMode;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hNextBrotherSLk;
};

struct SECT_tdstListOfSOSectorsInSoundInteraction_ {
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    int lVolume;
    struct SECT_tdstListOfSOSectorsInSoundInteraction_* hNextBrotherSLk;
};

struct SECT_tdstListOfStaticLights_ {
    struct GLI_tdstLight_* hStaticLights;
    struct SECT_tdstListOfStaticLights_* hNextBrotherSLk;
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
    void* pSkyVisualMaterial;
    unsigned char FogIntensity;
    struct HIE_tdstSuperObject_* h_PreviousSectorInList;
    struct HIE_tdstSuperObject_* h_NextSectorInList;
    int lModifierMulIntensity;
    int lModifierAddIntensity;
    char cCurrentActivity;
    char cWantedActivity;
    unsigned char ucInList;
    int xTransition;
    union _SND_tduRefEvt hTransitionSoundEvent;
};

struct tdst3dData_ {
    struct tdstState_* h_InitialState;
    struct tdstState_* h_CurrentState;
    struct tdstState_* h_FirstStateOfAction;
    struct tdstObjectsTablesList_* h_InitialObjectsTable;
    struct tdstObjectsTablesList_* h_CurrentObjectsTable;
    struct tdstFamilyList_* h_Family;
    struct MAT_tdstTransformation_ stGLIObjectMatrix;
    struct MAT_tdstTransformation_* p_stGLIObjectAbsoluteMatrix;
    float xCurrentFrame;
    unsigned char ucRepeatAnimation;
    unsigned char ucNextEvent;
    unsigned char* d_ucEventActivation;
    struct tdstCouple_* p_stCurrentHieCouples;
    unsigned short wCurrentHieNbCouples;
    unsigned short wSizeOfArrayOfElts3d;
    struct tdstState_* h_StateInLastFrame;
    struct tdstState_* h_WantedState;
    float xForcedFrame;
    unsigned char ucFlagEndState;
    unsigned char ucFlagEndOfAnim;
    struct tdstAChannel_* hArrayOfChannels;
    unsigned int ulNumberOfChannels;
    struct tdstAChannel_* hFirstActiveChannel;
    struct tdstFrame3d_ stFrame3d;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphChannelList;
    unsigned int ulStartTime;
    unsigned int ulTimeDelay;
    unsigned int ulTimePreviousFrame;
    float xLastFrame;
    unsigned char bStateJustModified;
    unsigned char bSkipCurrentFrame;
    struct GLI_tdstMaterial_* p_stShadowVisualMaterial;
    struct GLI_tdstTexture_* p_stShadowTexture;
    float xShadowScaleX;
    float xShadowScaleY;
    short xShadowQuality;
    unsigned short uwNbEngineFrameSinceLastMechEvent;
    unsigned char ucFrameRate;
    unsigned char ucFlagModifState;
    int lDrawMaskInit;
    int lDrawMask;
    int lLastComputeFrame;
    struct MAT_tdstTransformation_ stLastEventGlobalPosition;
    unsigned char bAnimMatrixChanged;
    unsigned char ucUserEventFlags;
    unsigned char ucBrainComputationFrequency;
    char cBrainCounter;
    unsigned short uwBrainMainCounter;
    unsigned char ucTransparency;
    unsigned char bDiscreetSpeed;
    struct MTH3D_tdstVector_ stLightDirForDynamicShadow;
    unsigned char ucIsShadowClosed;
    unsigned char ucShadowRecLevel;
    unsigned char ucLightComputationFrequency;
    char cLightCounter;
    struct MTH3D_tdstVector_ stSHWDeformationVector;
    float xSHWHeight;
    float xDistNoInterpol;
    float xDistNoMorphing;
    float xDistNoDEnv;
    struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn hForSubAnimInUseArray;
    struct CINE_tdstCineActor_* h_CurrentCineActor;
    int hSkinMaterial[4];
    unsigned int NbSkinMaterials;
    short xSkinIndex[4];
};

struct tdstAChannel_ {
    struct HIE_tdstSuperObject_* hSupObject;
    struct HIE_tdstSuperObject_* hZoomSupObject;
    struct tdstAChannel_* p_stNextActiveChannel;
    struct tdstAChannel_* p_stFatherChannel;
    struct stInterpolatedPosition ax_InterpolatedPositions[2];
    unsigned char ucNbInterpolatedPositions;
    unsigned char bControlledChannel;
    unsigned char bLipsChannel;
    unsigned char bActiveChannel;
};

struct tdstBrain_ {
    struct AI_tdstMind_* p_stMind;
    struct GMT_tdstGameMaterial_* hLastCollidedGoThroughMaterial;
    unsigned char bWarnMechanicsFlag;
    unsigned char bActiveDuringTransition;
};

struct tdstCollideZdxList_ {
    struct tdstCollideZdxList_* hNextBrotherSLk;
    struct COL_tdstCollideObject_* hGeoObj;
};

struct tdstCsaList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt hZoneSetEncapsulationList;
};

struct tdstElement3d_ {
    unsigned short wElement : 15;
    unsigned short bf1ActiveStatus : 1;
    unsigned char ucChannelNumber;
    unsigned char eTypeOfElement;
    unsigned char ucTransparency;
    unsigned char ucAnimLevel;
};

struct tdstEngineObject_ {
    struct tdst3dData_* h_3dData;
    struct tdstStandardGame_* h_StandardGame;
    struct tdstDynam_* h_Dynam;
    struct tdstBrain_* h_Brain;
    struct tdstCineinfo_* h_Cineinfo;
    struct tdstCollSet_* h_CollSet;
    struct tdstMSWay_* h_MSWay;
    struct tdstMSLight_* h_MSLight;
    struct tdstSectInfo_* h_SectInfo;
    struct tdstMicro_* h_Micro;
    struct tdstMSSound_* h_MSSound;
};

struct tdstMorphChannelList_ {
    struct tdstMorphChannelList_* hNextBrotherDyn;
    struct tdstMorphChannelList_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hFatherDyn;
    unsigned short uwChannelNumber;
    short MorphListIndex;
};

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

struct tdstSubAnimInUse_ {
    struct tdstSubAnimInUse_* hNextBrotherDyn;
    struct tdstSubAnimInUse_* hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn* hFatherDyn;
    struct tdstSubAnim_* p_stTheSubAnim;
    unsigned char* d_ucEventActivation;
    unsigned int ulStartFrame;
    unsigned int ulCustombit;
    unsigned int ulLoop;
    float xFrameNumber;
    unsigned char ucNextEvent;
    unsigned char bStop;
    unsigned char bMerge;
};

struct tdstZdxIndexList_ {
    struct tdstZdxIndexList_* hNextBrotherSLk;
    unsigned short uwZdxIndex;
};

struct tdstZdxList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt hGeoZdxList;
    unsigned short uwNumberOfZdx;
};

struct tdstZoneSetEncapsulation_ {
    struct tdstZoneSetEncapsulation_* hNextBrotherSLk;
    struct tdstZoneSetList_* p_stZoneSetList;
    unsigned short uwIndex;
};

struct tdstZoneSetList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt hZdxIndexList;
};

void SCT_fn_vGetSymMatrixOfCameraInMirror(struct MAT_tdstTransformation_* hMatrixOfCamera, struct MAT_tdstTransformation_* hMatrixOfSymCamera, struct MTH3D_tdstVector_* pstGlobalPositionOfSymCamera, struct MTH3D_tdstVector_* pstGlobalNormalOfMirror, struct MTH3D_tdstVector_* pstGlobalPointOfMirror);
int SECT_fn_bIsSectorNewlyActive(struct HIE_tdstSuperObject_* _hSectorObject);
int SECT_fn_bIsSectorNewlyInactive(struct HIE_tdstSuperObject_* _hSectorObject);
int SECT_fn_cSetWantedActivity(struct HIE_tdstSuperObject_* _hSectorObject, char _cWantedActivity);
struct SECT_tdstListOfSOCharacters_* SECT_fn_hCreateElementLstCharacter(void);
struct HIE_tdstSuperObject_* SECT_fn_hResolveSectorNextActivity(struct HIE_tdstSuperObject_* _hSectorObject);
void SECT_fn_vAddHeadCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode);
void SECT_fn_vAddTailCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode);
void SECT_fn_vAddTailDNMLightsListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfDNMLights_* hNode);
void SECT_fn_vInitActivationSector(struct HIE_tdstSuperObject_* hSectorRoot);
void SECT_fn_vIsolateDNMLightsListNode(struct SECT_tdstListOfDNMLights_* hNode);

#define C_SECT_ModeLookOnly	2
#define C_SectorMinPriority 0

static __inline HIE_tdxHandleToVoid HIE_fn_hGetSuperObjectObject(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hLinkedObject.p_Void);
}

static
__inline struct SCT_tdstListOfSoundEvent_* SCT_fn_hGetFirstSoundEventNodeInSoundEventList(struct HIE_tdstSuperObject_* _hSector)
    { return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSoundEvent)); }

static
__inline struct SCT_tdstListOfSoundEvent_* SCT_fn_hGetNextSoundEventNodeInSoundEventList(struct SCT_tdstListOfSoundEvent_* _hSoundEventNode)
    { return(LST2_M_StaticGetNextElement( _hSoundEventNode)); }

static
__inline struct HIE_tdstSuperObject_* SCT_fn_hGetSectorInSoundEventList(struct SCT_tdstListOfSoundEvent_* hSoundEventList)
    { return(hSoundEventList->hPointerOfSectorSO); }

static
__inline struct _SND_tdstBlockEvent* SCT_fn_uGetSoundEventInSoundEventList(struct SCT_tdstListOfSoundEvent_* hSoundEventList)
    { return(hSoundEventList->uSoundEvent.pstPtr); }

static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

static
__inline struct HIE_tdstSuperObject_ *SECT_GetSectorInActivityList(struct SECT_tdstListOfSOSectorsInActivityInteraction_* hActivityList)
    { return(hActivityList->hPointerOfSectorSO); }

static
__inline struct HIE_tdstSuperObject_* SECT_GetSectorInCollisionList(struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hCollisionList)
    { return(hCollisionList->hPointerOfSectorSO); }

static
__inline struct SECT_tdstListOfSOSectorsInActivityInteraction_* SECT_fn_hGetFirstActivityNodeInActivityList(struct HIE_tdstSuperObject_ *_hSector)
    { return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSectorsInActivityInteraction)); }

static
__inline struct SECT_tdstListOfSOCharacters_* SECT_fn_hGetFirstCharListInSector(struct HIE_tdstSuperObject_ *_hSector)
    { return(LST2_M_DynamicGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfCharacters)); }

static
__inline struct SECT_tdstListOfSOSectorsInCollisionInteraction_* SECT_fn_hGetFirstCollisionNodeInCollisionList(struct HIE_tdstSuperObject_* _hSector)
    { return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSectorsInCollisionInteraction)); }

static __inline struct SECT_tdstListOfSOSectorsInSoundInteraction_* SECT_fn_hGetFirstSoundNodeInSoundList(struct HIE_tdstSuperObject_ *_hSector)
{
  return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSectorsInSoundInteraction));
}

static
__inline struct SECT_tdstListOfSOSectorsInActivityInteraction_* SECT_fn_hGetNextActivityNodeInActivityList(struct SECT_tdstListOfSOSectorsInActivityInteraction_* _hActNode)
    { return(LST2_M_StaticGetNextElement( _hActNode)); }

static
__inline struct SECT_tdstListOfSOCharacters_* SECT_fn_hGetNextCharListInSector(struct SECT_tdstListOfSOCharacters_* _hCharList)
    { return(LST2_M_DynamicGetNextElement( _hCharList)); }

static
__inline struct SECT_tdstListOfSOSectorsInCollisionInteraction_* SECT_fn_hGetNextCollisionNodeInCollisionList(struct SECT_tdstListOfSOSectorsInCollisionInteraction_* _hCollNode)
    { return(LST2_M_StaticGetNextElement( _hCollNode)); }

static __inline struct SECT_tdstListOfSOSectorsInSoundInteraction_* SECT_fn_hGetNextSoundNodeInSoundList(struct SECT_tdstListOfSOSectorsInSoundInteraction_* _hSoundNode)
{
  return(LST2_M_StaticGetNextElement( _hSoundNode));
}

#endif

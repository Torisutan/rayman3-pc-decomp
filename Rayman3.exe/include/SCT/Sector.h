#ifndef __SCT_SECTOR_H__
#define __SCT_SECTOR_H__

#include "AI/AIBase/AI_Struc.h"
#include "AI/AIBase/ActTable.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIBase/StrIntel.h"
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
#include "GAM/GameEng.h"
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
#include "LST/LstDef2.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SPO/HieDef.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"

struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstLight_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MOR_stMorphObject_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct SCT_tdstListOfSoundEvent_;
struct SECT_tdstListOfSOSectorsInActivityInteraction_;
struct SECT_tdstListOfSOSectorsInGraphicInteraction_;
struct SECT_tdstListOfStaticLights_;
struct tdstBrain_;
struct tdstCineinfo_;
struct tdstCollSet_;
struct tdstComport_;
struct tdstDynam_;
struct tdstElement3d_;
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

struct CINE_tdstChannelLink_ {
    struct HIE_tdstSuperObject_* hSPOLinked;
    int lIndexOfChannel;
    struct CINE_tdstChannelLink_* hNextBrotherDyn;
    struct CINE_tdstChannelLink_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn* hFatherDyn;
};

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

struct DNM_stDynamicsAdvancedBlock {
    float m_xInertiaX;
    float m_xInertiaY;
    float m_xInertiaZ;
    float m_xStreamPrority;
    float m_xStreamFactor;
    float m_xSlideFactorX;
    float m_xSlideFactorY;
    float m_xSlideFactorZ;
    float m_xPreviousSlide;
    struct MTH3D_tdstVector_ m_stMaxSpeed;
    struct MTH3D_tdstVector_ m_stStreamSpeed;
    struct MTH3D_tdstVector_ m_stAddSpeed;
    struct MTH3D_tdstVector_ m_stLimit;
    struct MTH3D_tdstVector_ m_stCollisionTranslation;
    struct MTH3D_tdstVector_ m_stInertiaTranslation;
    struct MTH3D_tdstVector_ m_stGroundNormal;
    struct MTH3D_tdstVector_ m_stWallNormal;
    char m_cCollideCounter;
};

struct DNM_stDynamics {
    struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
    struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
    struct DNM_stDynamicsComplexBlock m_tdstDynamicsComplexBlock;
};

struct DNM_stMecMatCharacteristics {
    float m_xSlide;
    float m_xRebound;
};

struct DNM_stMecObstacle {
    float m_xRate;
    struct MTH3D_tdstVector_ m_stNorm;
    struct MTH3D_tdstVector_ m_stContact;
    struct GMT_tdstGameMaterial_* hMyMaterial;
    struct GMT_tdstGameMaterial_* hCollidedMaterial;
    struct HIE_tdstSuperObject_* mp_stSupObj;
    int m_eType;
    short m_xMyEntity;
    short m_xCollidedEntity;
    struct MTH3D_tdstVector_ m_stTranslation;
    struct MTH3D_tdstVector_ m_stZoneMove;
    struct MTH3D_tdstVector_ m_stZonePosition;
    float m_xZoneRadius;
    struct DNM_stMecMatCharacteristics m_stProperties;
    struct DNM_stMecMatCharacteristics m_stMyProperties;
};

struct DNM_stObstacle {
    float m_xRate;
    struct MTH3D_tdstVector_ m_stNorm;
    struct MTH3D_tdstVector_ m_stContact;
    struct GMT_tdstGameMaterial_* hMyMaterial;
    struct GMT_tdstGameMaterial_* hCollidedMaterial;
    struct HIE_tdstSuperObject_* mp_stSupObj;
};

struct DNM_stReport {
    unsigned int m_ulPrevSurfaceState;
    unsigned int m_ulCurrSurfaceState;
    struct DNM_stObstacle m_stObstacle;
    struct DNM_stObstacle m_stGround;
    struct DNM_stObstacle m_stWall;
    struct DNM_stObstacle m_stCharacter;
    struct DNM_stObstacle m_stWater;
    struct DNM_stObstacle m_stCeil;
    struct MTH_stMove m_stAbsolutePrevSpeed;
    struct MTH_stMove m_stAbsoluteCurrSpeed;
    struct MTH_stMove m_stAbsolutePrevPosition;
    struct MTH_stMove m_stAbsoluteCurrPosition;
    char m_cBitField;
};

union GEO_tduVSObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct MOR_stMorphObject_* p_stMorphObject;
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

struct SECT_tdstListOfSOSectorsInCollisionInteraction_ {
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hNextBrotherSLk;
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
    char cCurrentActivity;
    char cWantedActivity;
    unsigned char ucInList;
    int xTransition;
    union _SND_tduRefEvt hTransitionSoundEvent;
};

struct stMorphData {
    unsigned short uwChannelNumber;
    unsigned short uwFrameNumber;
    unsigned char ucNbTarget;
    unsigned char ucAlign[3];
    short a_xIndexTargetMT[10];
    unsigned char a_ucMorphingAmountMT[10];
};

struct tdstPLA_Deformation_ {
    unsigned int ulNbOfDeformationLinks;
    struct tdstPLA_DeformationLink_* d_stDeformationLinks;
};

struct tdstPLA_Hierarchy_ {
    unsigned int ulNbOfCouples;
    struct tdstCouple_* d_stCouples;
};

struct tdstFrame3d_ {
    struct tdstElement3d_* p_stArrayOfElts3d;
    struct MTH3D_tdstMatrix_* p_stAngularSpeedMatrix;
    struct MTH3D_tdstVector_* p_stLinearSpeedVector;
    struct tdstPLA_Hierarchy_ stHierarchy;
    struct tdstPLA_Deformation_ stDeformation;
    struct tdstAnim3d_* p_stAnim;
    unsigned short uwFrameNumber;
    unsigned char ucMatrixUpdated;
    unsigned char ucCacheEntry;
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

struct tdstAnim3d_ {
    unsigned short uwNumberOfFrames;
    unsigned char ucFrameRate;
    unsigned char ucMaxNumberOfElements;
    struct tdstEvent_* d_stAnimEvent;
    struct stMorphData* d_stMorphDataArray;
    unsigned short uwNumOfA3dGENERAL;
    unsigned char ucNumberOfEvents;
    unsigned char ucFlagMergeAnim;
};

struct tdstCollideZdxList_ {
    struct tdstCollideZdxList_* hNextBrotherSLk;
    struct COL_tdstCollideObject_* hGeoObj;
};

struct tdstCouple_ {
    unsigned short wChild;
    unsigned short wFather;
};

struct tdstCsaList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt hZoneSetEncapsulationList;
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

struct tdstEventInTable_ {
    int p_xEvent;
    unsigned char ucTypeOfEvent;
    unsigned char ucPriority;
    unsigned char ucFirstCall;
    unsigned char ucPeriod;
    unsigned int u32SemaphoreId;
};

struct tdstEvent_ {
    struct tdstEventInTable_* p_stfEventInTBL;
    unsigned short usEventNumberInTBL;
    unsigned short uwFrameNumber;
    unsigned short uwChannelNumber;
    unsigned short uwIsLocalized;
};

struct tdstMorphChannelList_ {
    struct tdstMorphChannelList_* hNextBrotherDyn;
    struct tdstMorphChannelList_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hFatherDyn;
    unsigned short uwChannelNumber;
    short MorphListIndex;
};

struct tdstPLA_DeformationLink_ {
    unsigned short wChannel1;
    unsigned short wBorder1;
    unsigned short wChannel2;
    unsigned short wBorder2;
};

struct tdstPhysicalCollSet_ {
    struct COL_tdstCollideObject_* hZdm;
    struct COL_tdstCollideObject_* hZdd;
    struct COL_tdstCollideObject_* hZde;
    struct COL_tdstCollideObject_* hZdr;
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
void SCT_fn_vTestChangeSectorWithHistory(void* _pUnused, struct MTH3D_tdstVector_* _p_stAfterAbsolutePosition, struct HIE_tdstSuperObject_** _p_hSectorSOWhereIWas);
int SECT_fn_bIsInBorderBox(struct MTH3D_tdstVector_* _p_stPosition, struct SECT_tdstSector_* _hSector);
int SECT_fn_bIsSectorNewlyActive(struct HIE_tdstSuperObject_* _hSectorObject);
int SECT_fn_bIsSectorNewlyInactive(struct HIE_tdstSuperObject_* _hSectorObject);
ACP_tdxBool SECT_fn_bIsThisSectorVirtual(struct HIE_tdstSuperObject_* _hSprObjSector);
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
void SECT_fn_vSetHandleOfLightsInDNMLightsList(struct SECT_tdstListOfDNMLights_* hDNMLightsElement, GLI_tdxHandleToLight hDNMLights);
char fn_cGetSectorCameraType(struct HIE_tdstSuperObject_* _hSprObjSector);
float fn_xGetSectorZFar(struct HIE_tdstSuperObject_* _hSprObjSector);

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

static
__inline struct SECT_tdstListOfSOSectorsInActivityInteraction_* SECT_fn_hGetNextActivityNodeInActivityList(struct SECT_tdstListOfSOSectorsInActivityInteraction_* _hActNode)
    { return(LST2_M_StaticGetNextElement( _hActNode)); }

static
__inline struct SECT_tdstListOfSOCharacters_* SECT_fn_hGetNextCharListInSector(struct SECT_tdstListOfSOCharacters_* _hCharList)
    { return(LST2_M_DynamicGetNextElement( _hCharList)); }

static
__inline struct SECT_tdstListOfSOSectorsInCollisionInteraction_* SECT_fn_hGetNextCollisionNodeInCollisionList(struct SECT_tdstListOfSOSectorsInCollisionInteraction_* _hCollNode)
    { return(LST2_M_StaticGetNextElement( _hCollNode)); }

#endif

#ifndef __MEC_MECTOOLS_H__
#define __MEC_MECTOOLS_H__

#include <stddef.h>
#include <math.h>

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
#include "COL/CollGOCo.h"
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
#include "MEC/DNMDynam.h"
#include "MEC/DNMMTH.h"
#include "MEC/DNMObsta.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SCT/Sector.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"

struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MOR_stMorphObject_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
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

enum {
    DNM_eMIC_Error = -1,
    DNM_eCamera = 0,
    DNM_eBase = 1,
} ;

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

struct SECT_tdstListOfSOSectorsInCollisionInteraction_ {
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hNextBrotherSLk;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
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

extern int g_NbTrameSinceLastCanFall;
extern struct MTH3D_tdstVector_ g_stPersoMoveForCollision;

float powf(float x, float y);
unsigned char MEC_fn_EdgeAnalysisForCliff(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle);
ACP_tdxBool MEC_fn_bCanCrashActor(struct DNM_stMecObstacle* p_stCollideObstacle);
ACP_tdxBool MEC_fn_bCeilObstacle(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
ACP_tdxBool MEC_fn_bDetectStep(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stMecObstacle* p_stGroundObstacle, struct MTH3D_tdstVector_* p_stMoveDirection);
int MEC_fn_bDynamicsNeedCollide(struct DNM_stDynamics* p_stDynamic);
ACP_tdxBool MEC_fn_bGroundNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool MEC_fn_bMainActor(struct HIE_tdstSuperObject_* hSupObj);
ACP_tdxBool MEC_fn_bNoMove(struct DNM_stDynamics* p_stDynamic);
struct HIE_tdstSuperObject_* MEC_fn_hGetFatherActor(struct HIE_tdstSuperObject_* hSupObj);
struct DNM_stMecObstacle* MEC_fn_pSelectGround(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct MTH3D_tdstVector_* p_stTangentMove, unsigned char* bFirstGround);
void MEC_fn_vAdjustScaleVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vAdjustSpeed(struct DNM_stDynamics* p_stDynamic, float xDT);
ACP_tdxBool MEC_fn_vBasePlatformManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj);
void MEC_fn_vComputeCollisionTranslation(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct MTH3D_tdstVector_* p_stMove);
void MEC_fn_vComputeInertiaTranslation(struct DNM_stDynamics* p_stDynamic, float xDT);
void MEC_fn_vComputeSpeed(struct DNM_stDynamics* p_stDynamic, float xDT);
void MEC_fn_vComputeStream(struct MTH3D_tdstVector_* p_stStream, struct DNM_stDynamics* p_stDynamic, float xDT, ACP_tdxBool bSlide);
void MEC_fn_vCorrectMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hMatrix);
void MEC_fn_vDeleteBaseBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vDeleteClimbBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vDeleteGiBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vDeleteHangingObstacle(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vDeleteNoCollidedGroundFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vDeleteNullTranslationObstacle(int lObstacle, struct DNM_stMecObstacle* a_stObstacle);
void MEC_fn_vDeleteOnGroundBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector, struct DNM_stMecObstacle* p_stGroundObstacle);
void MEC_fn_vDeleteUnderGroundWall(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stGroundObstacle);
void MEC_fn_vDeleteWallEdge(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vInitMatrix(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vNormalMode(struct DNM_stDynamics* p_stDynamic, int lMode);
void MEC_fn_vRepeatMove(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vRoundVector(struct MTH3D_tdstVector_* p_stVector, float xEpsilon);
void MEC_fn_vSetInitialFrameTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vSlowMode(struct DNM_stDynamics* p_stDynamic, int lMode);
void MEC_fn_vTranslateMatrixOff(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stMatrixTranslation);
void MEC_fn_vTranslateMatrixOn(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stMatrixTranslation);
void MEC_fn_vUpdatePlatform(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MAT_tdstTransformation_* hPreviousReferenceMatrix, struct MAT_tdstTransformation_* hInvPreviousReferenceMatrix);
float MEC_fn_xConvertScale(float xValue, unsigned char bAdjust);
float MEC_fn_xGetRebound(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
float MEC_fn_xGetSlide(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
unsigned char fn_bIsOneEdgeInCommon(int i1, int i2);
unsigned char fn_bIsTheSameCollidedEdge(int i, struct MTH3D_tdstVector_* pV1, struct MTH3D_tdstVector_* pV2, int* Ind);

#define C_ulDNM_RAYMAN_CUSTOM_BIT	(0x80000000)

__inline float MEC_fn_xGroundLimit(struct DNM_stDynamics* p_stDynamic)
{
    return p_stDynamic->m_tdstDynamicsBaseBlock.m_xCosSlope;
}

__inline float MEC_fn_xWallLimit(struct DNM_stDynamics* p_stDynamic)
{
    return MTH_M_xNeg(MEC_fn_xGroundLimit(p_stDynamic));
}

static __inline ACP_tdxBool MEC_fn_bIsBaseMechanic (struct DNM_stDynamics *p_stDynamic)
{
	void *hIdCard = DNM_M_pDynamicsGetCurrentIdCard (p_stDynamic);
	return (ACP_tdxBool)((hIdCard != 0) && (DNM_fn_eIdentityCardGetType(hIdCard) == DNM_eBase));
}

static __inline ACP_tdxBool MEC_fn_bIsObstacleValid (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o) != COL_C_xNoEntity); }

static __inline unsigned char MEC_fn_bIsPlatform(struct DNM_stDynamics *p_stDynamic)
{
    return (unsigned char)(DNM_M_hDynamicsGetPlatformSO(p_stDynamic) != NULL);
}

static __inline void MEC_fn_vInvalidateObstacle (struct DNM_stMecObstacle *o)
{ DNM_M_xObstacleSetCollidedEntity(o, COL_C_xNoEntity); }

__inline float MTH_xAbs(float xValue)
{
    float xResult;
    xResult = (float)fabs((double)(xValue));
    return xResult;
}

__inline float MTH_xSqr3(float _x, float _y, float _z) { float _r; _r = _x * _x + _y * _y + _z * _z; return _r; }

__inline float MTH_xDot3(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2) { float _r; _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2; return _r; }

__inline unsigned char MEC_fn_bMaterialHasType(struct GMT_tdstGameMaterial_* hMaterial, unsigned short uwType)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & uwType) == uwType);
}

__inline float MTH_xSqr2(float _x, float _y) { float _r; _r = _x * _x + _y * _y; return _r; }

__inline unsigned char MEC_fn_bIsEntity7or8(short xEntity)
{
    int bResult = 1;
    if ((unsigned int)(xEntity - 7) > 1)
        bResult = 0;
    return bResult;
}

__inline unsigned char MEC_fn_bMaterialsHaveType(struct DNM_stMecObstacle* p_stObstacle, unsigned short uwType)
{
    int bResult = MEC_fn_bMaterialHasType(p_stObstacle->hCollidedMaterial, uwType) != 0;
    if (bResult)
        bResult = MEC_fn_bMaterialHasType(p_stObstacle->hMyMaterial, uwType) != 0;
    return bResult;
}

#endif

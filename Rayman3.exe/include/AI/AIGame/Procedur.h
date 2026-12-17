#ifndef __AI_AIGAME_PROCEDUR_H__
#define __AI_AIGAME_PROCEDUR_H__

#include "GAM/Micros.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct AI_tdstAIModel_;
struct AI_tdstMind_;
struct COL_tdstBoundingSphere_;
struct GLI_tdstMaterial_;
struct GMT_tdstGameMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstMatrix_;
struct tdst3dData_;
struct tdstComport_;
struct tdstFamilyList_;
struct tdstIntelligence_;
struct tdstList_;
struct tdstNodeInterpret_;

struct GEO_tdstColor_ {
    float xR;
    float xG;
    float xB;
    float xA;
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

static __inline void HIE_fn_vSetSuperObjectDrawMask(struct HIE_tdstSuperObject_* _hSprObj, long _lDrawMask)
{
    _hSprObj->lDrawModeMask = _lDrawMask;
}

static __inline void HIE_fn_vSetSuperObjectTransparenceLevel(struct HIE_tdstSuperObject_* _hSuperObj, float _fTransparenceLevel)
{
    _hSuperObj->fTransparenceLevel = _fTransparenceLevel;
}

struct _tdstCheapCharacter {
    struct MTH4D_tdstVector_ stPosition;
    struct MTH4D_tdstVector_ stDirection;
    unsigned int lTakenTime;
    char cActivity;
};

struct _tdstCheapCharacterList {
    struct HIE_tdstSuperObject_* pReferenceObject;
    struct _tdstCheapCharacter List[40];
    unsigned int NumberOfCheapCharacter;
    unsigned int MaxNumberOfCheapCharacter;
    unsigned int lIndOfFurthestDesactivateCharacter;
    unsigned int lIndOfClosestDesactivateCharacter;
    unsigned int lIndOfReactivateCharacter;
    unsigned int lTimer;
    float fSquaredMinDistance;
    float fSquaredMaxDistance;
    unsigned int ulOptionFlags;
    struct GLI_tdstMaterial_* hAuraVisualMaterial;
    float p_fAuraSizes[2];
    float fAuraSizeBlinkRange;
    float fAuraTransparencyMidLevel;
    float fAuraTransparencyBlinkRange;
    unsigned int bAurasNeedToBeDrawn;
    unsigned int SDL;
    struct MTH4D_tdstMatrix_* pMatrixList;
    unsigned int NbMatrices;
    char cTestMode;
};

struct tdstBrain_ {
    struct AI_tdstMind_* p_stMind;
    struct GMT_tdstGameMaterial_* hLastCollidedGoThroughMaterial;
    unsigned char bWarnMechanicsFlag;
    unsigned char bActiveDuringTransition;
};

struct tdstFogParams_ {
    float xDepthStart;
    float xDepthEnd;
    float xInfinite;
    float xBlendStart;
    float xBlendEnd;
    struct GEO_tdstColor_ stColor;
};

extern int iNumLoop;
extern unsigned int g_ulOverRideRayTraceSpoMask;
extern int GLI_g_PerformAutosaveAfterVideo;
extern unsigned char GLI_g_bSaveFog;
extern struct tdstFogParams_ GLI_g_stSaveFog;
extern struct GEO_tdstColor_ GLI_stFogColor;
extern float GLI_xFogBlendFar;
extern float GLI_xFogBlendNear;
extern float GLI_xFogFar;
extern float GLI_xFogInfinite;
extern float GLI_xFogNear;
extern int GlobalLoopCpt[50];
extern int GlobalLoopInit[50];
extern int GlobalLoopTree[50];
extern signed char INO_aJoyUsedByAI[16];
extern unsigned char g_DoAutoSaveWhenChangeMap;
extern int g_GameHasNotStartedTheFirstBootCheck;
extern int g_PauseStringNumber;
extern struct _tdstCheapCharacterList g_aListOfCheapCharacterList[10];
extern int AGO_g_SuperObjectForAGOs;

void GLI_xGetMaterialSpecularCoef(struct GLI_tdstMaterial_* hMaterial, int* p_lSpecularExponent, struct GEO_tdstColor_* p_stColor);
void AGO3_ReInit(unsigned int dwHandle, unsigned int dwPartNumber, struct MTH3D_tdstVector_* pPosition, struct MTH3D_tdstVector_* pDirection, struct GLI_tdstMaterial_* pMat1, float fParameter);
void AGO3_vKill(int iHandle);
char GLI_fn_SinusEffect_vGetFlag(void);
void GLI_fn_SinusEffect_vSetAmplitude(struct MTH3D_tdstVector_* _p_stAmpVector);
void GLI_fn_SinusEffect_vSetFlag(char _cFlag);
void GLI_fn_SinusEffect_vSetFreqMesh(int _lXFreq, int _lYFreq, int _lZFreq);
void GLI_fn_SinusEffect_vSetFreqRLI(int _lXFreq, int _lYFreq, int _lZFreq);
void GLI_fn_vSetSinusPreMultiplier(float X, float Y, float Z);
void GLI_fn_vSwitchTo50Hz(void);
void GLI_vSetMaterialAsChromed(struct GLI_tdstMaterial_* hMaterial, int bChromed);
void GLI_vSetSinusEffectOnRLIAmp(float xRed, float xGreen, float xBlue);
void GLI_vSetSinusEffectOnRLIBase(float xRed, float xGreen, float xBlue);
void GLI_vUnLockAnimatedTexture(struct GLI_tdstMaterial_* _hMaterial);
void GLI_xSetMaterialTextureScrollingCoef(struct GLI_tdstMaterial_* hMaterial, int lUnused, int bSwitch, float fUSpeed, float fVSpeed);
void PS2MC_fn_vStopPrompts(void);
void PS2_fn_vSetControllerMessage(void);
unsigned char SAV2_fn_bActualizeExistingSave(void);
unsigned char SAV2_fn_bRemoveSaveFromDisk(char* p_szSaveName);
char* SAV2_fn_p_szGetSaveNameOfSaveNumber(unsigned char ucSaveNumber);
void TXT_PauseGameIWantToDrawThisStringNumber(int _iStringNumber);
void fn_RemoveTextureFromMaterial(struct GLI_tdstMaterial_* hMaterial);
struct tdstNodeInterpret_* fn_p_st2DMenuProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stAGOProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stAddMemoryCardString(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stAddSegmentToToby(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stAllowNormalsRecomputing(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stBrainActivationProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stBreakKeyword(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stBuildObjectTableFromTableAndStringProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stBulletTimeProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeActionProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeActionRandomProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeActivationChannelProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeComportIntelligenceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeComportReflexProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeMyComportIntelligenceAndReflexProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeMyComportIntelligenceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stChangeMyComportReflexProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCheatCodeProcedure(struct tdstNodeInterpret_* p_stTree, struct tdstNodeInterpret_* p_stTree2);
struct tdstNodeInterpret_* fn_p_stCreateToby(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDataPath(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDeletePersoFromGameProcedure(struct tdstNodeInterpret_* p_stTree, struct tdstNodeInterpret_* p_stTree2);
struct tdstNodeInterpret_* fn_p_stDemoProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDisplayProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDisplaySegment(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDoNotLoadTextures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDummy(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stDynamProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stEndLoopKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stEndTransitionProcedure(struct tdstNodeInterpret_* p_stTree, struct tdstNodeInterpret_* p_stTree2);
struct tdstNodeInterpret_* fn_p_stFFBProcedures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stFogProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stGcResetToIpl(struct tdstNodeInterpret_* p_stTree, struct tdstNodeInterpret_* p_stTree2);
struct tdstNodeInterpret_* fn_p_stGcSetActiveMcSlot(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stHandleActorDynamicLoad(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stHandleFamilyDynamicLoad(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stHitPointsMaxProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stHitPointsProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stInGameMenuProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stJFFTXTGetBdBox(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stJFFTXTProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stJFFTXTSettings(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stKeyboardProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stKillPersoAndClearVariableProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stLinkTableProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stListEnsembleProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stListProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stListZDDZDEProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stLoadingLevel(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stLogFileProcedure(struct tdstNodeInterpret_* p_stTree, struct tdstNodeInterpret_* p_stTree2);
struct tdstNodeInterpret_* fn_p_stLogWindowProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stLoopKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMCProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMenuAndVignetteProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMiscMoreProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMiscNoProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMiscProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMiscUltraProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stModuleControlProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMonitoringStart(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMonitoringStop(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMultiPlayerProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stNoneProcedure(struct tdstNodeInterpret_* p_stTree, struct tdstNodeInterpret_* p_stTree2);
struct tdstNodeInterpret_* fn_p_stPersoLightProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stPortalActivationProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stR3SetValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stRLIProcedure2(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSAV2SaveProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSCT_UltraProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSFX_ActivateLightReflection(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSFX_ActivateWaterCircles(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSaveGameProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stScreenProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCurrentValueAsInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetGameMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetVSyncWait(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSkinMaterialProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSkipLoop(struct tdstNodeInterpret_* p_stTreeInit);
struct tdstNodeInterpret_* fn_p_stStartCine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTakePictureProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTobyDestroy(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTobySetMaterial(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTobySetTransparency(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTraceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTransparenceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTurnPersoProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTurnProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stValidateMemoryCard(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stVideoProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stVisualMaterialProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stWaterEffect_GenerateImpulse(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stWaterEffect_GenerateSplash(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stWaterEffect_SetRandomPerturbationGeneration(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_ACT_SetDrawFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SPO_SetDrawFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SPO_SetEngineDisplayModeFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetAmplitude(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetFreq(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetPreMultiplier(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetRLIParams(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetState(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
void fn_vFillListWithAllPersoOfAFamilly(struct tdstList_* _p_stList, struct HIE_tdstSuperObject_* _hFather, struct tdstFamilyList_* _hFamily);
void fn_vFillListWithAllPersoOfAModel(struct tdstList_* _p_stList, struct HIE_tdstSuperObject_* _hFather, struct AI_tdstAIModel_* _p_stModel);
void fn_vInternalChangeComportProcedure(struct tdstIntelligence_* p_stAimedPersoIntelligenceOrReflex, struct tdstComport_* p_stComport, unsigned char _bContinueExecution);
void fn_vSetMenuPausePad(void);
void fn_vSetUnusedTextures(int bUnused);
void fn_vTXTAffichePause(int _lVMSOrPad, int DeconenctedPadId);
void fn_vUpdateCharacterSkinList(struct tdst3dData_* h_3dData, struct GLI_tdstMaterial_* hMaterial, short _xSkinIndex);
void GAM_fn_vAskToChangeLevelWithTransition(char* szNewLevelName);

#endif

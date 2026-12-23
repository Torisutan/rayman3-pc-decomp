#ifndef __PLD_PLD_CALL_H__
#define __PLD_PLD_CALL_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/MainChar.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "MAT/matsprot.h"
#include "MEC/MECTools.h"
#include "MNC/load/loadarea.h"

struct GLI_tdstTexture_;
struct HIE_tdstSuperObject_;
struct tdstA3dGENERAL_;
struct tdstSubMapPosition_;

enum _tdeAreaName {
    E_FixArea = 0,
    E_LvlArea = 1,
    E_TransitionArea = 2,
    E_TransitionAreaOdd = 2,
    E_TransitionAreaEven = 3,
    E_VertexBufferArea = 4,
    E_FixKeyFramesArea = 5,
    E_LvlKeyFramesArea = 6,
    E_FirstKeyFramesArea = 7,
    E_KeyFramesArea0 = 7,
    E_KeyFramesArea1 = 8,
    E_KeyFramesArea2 = 9,
    E_KeyFramesArea3 = 10,
    E_KeyFramesArea4 = 11,
    E_KeyFramesArea5 = 12,
    E_KeyFramesArea6 = 13,
    E_KeyFramesArea7 = 14,
    E_KeyFramesArea8 = 15,
    E_KeyFramesArea9 = 16,
    E_KeyFramesArea10 = 17,
    E_KeyFramesArea11 = 18,
    E_KeyFramesArea12 = 19,
    E_KeyFramesArea13 = 20,
    E_KeyFramesArea14 = 21,
    E_KeyFramesArea15 = 22,
    E_KeyFramesArea16 = 23,
    E_KeyFramesArea17 = 24,
    E_KeyFramesArea18 = 25,
    E_KeyFramesArea19 = 26,
    E_KeyFramesArea20 = 27,
    E_KeyFramesArea21 = 28,
    E_KeyFramesArea22 = 29,
    E_KeyFramesArea23 = 30,
    E_KeyFramesArea24 = 31,
    E_KeyFramesArea25 = 32,
    E_KeyFramesArea26 = 33,
    E_KeyFramesArea27 = 34,
    E_KeyFramesArea28 = 35,
    E_KeyFramesArea29 = 36,
    E_KeyFramesArea30 = 37,
    E_KeyFramesArea31 = 38,
    E_KeyFramesArea32 = 39,
    E_KeyFramesArea33 = 40,
    E_KeyFramesArea34 = 41,
    E_KeyFramesArea35 = 42,
    E_KeyFramesArea36 = 43,
    E_KeyFramesArea37 = 44,
    E_KeyFramesArea38 = 45,
    E_KeyFramesArea39 = 46,
    E_KeyFramesArea40 = 47,
    E_KeyFramesArea41 = 48,
    E_KeyFramesArea42 = 49,
    E_KeyFramesArea43 = 50,
    E_KeyFramesArea44 = 51,
    E_KeyFramesArea45 = 52,
    E_KeyFramesArea46 = 53,
    E_KeyFramesArea47 = 54,
    E_KeyFramesArea48 = 55,
    E_KeyFramesArea49 = 56,
    E_KeyFramesArea50 = 57,
    E_KeyFramesArea51 = 58,
    E_KeyFramesArea52 = 59,
    E_KeyFramesArea53 = 60,
    E_KeyFramesArea54 = 61,
    E_KeyFramesArea55 = 62,
    E_KeyFramesArea56 = 63,
    E_KeyFramesArea57 = 64,
    E_KeyFramesArea58 = 65,
    E_KeyFramesArea59 = 66,
    E_KeyFramesArea60 = 67,
    E_KeyFramesArea61 = 68,
    E_KeyFramesArea62 = 69,
    E_KeyFramesArea63 = 70,
    E_KeyFramesArea64 = 71,
    E_KeyFramesArea65 = 72,
    E_KeyFramesArea66 = 73,
    E_KeyFramesArea67 = 74,
    E_KeyFramesArea68 = 75,
    E_KeyFramesArea69 = 76,
    E_KeyFramesArea70 = 77,
    E_KeyFramesArea71 = 78,
    E_KeyFramesArea72 = 79,
    E_KeyFramesArea73 = 80,
    E_KeyFramesArea74 = 81,
    E_KeyFramesArea75 = 82,
    E_KeyFramesArea76 = 83,
    E_KeyFramesArea77 = 84,
    E_KeyFramesArea78 = 85,
    E_KeyFramesArea79 = 86,
    E_KeyFramesArea80 = 87,
    E_KeyFramesArea81 = 88,
    E_KeyFramesArea82 = 89,
    E_KeyFramesArea83 = 90,
    E_KeyFramesArea84 = 91,
    E_KeyFramesArea85 = 92,
    E_KeyFramesArea86 = 93,
    E_KeyFramesArea87 = 94,
    E_KeyFramesArea88 = 95,
    E_KeyFramesArea89 = 96,
    E_KeyFramesArea90 = 97,
    E_KeyFramesArea91 = 98,
    E_KeyFramesArea92 = 99,
    E_KeyFramesArea93 = 100,
    E_KeyFramesArea94 = 101,
    E_KeyFramesArea95 = 102,
    E_KeyFramesArea96 = 103,
    E_KeyFramesArea97 = 104,
    E_KeyFramesArea98 = 105,
    E_KeyFramesArea99 = 106,
    E_LastKeyFramesArea = 106,
    E_FirstAnimationsArea = 107,
    E_AnimationsArea0 = 107,
    E_AnimationsArea1 = 108,
    E_AnimationsArea2 = 109,
    E_AnimationsArea3 = 110,
    E_AnimationsArea4 = 111,
    E_AnimationsArea5 = 112,
    E_AnimationsArea6 = 113,
    E_AnimationsArea7 = 114,
    E_AnimationsArea8 = 115,
    E_AnimationsArea9 = 116,
    E_AnimationsArea10 = 117,
    E_AnimationsArea11 = 118,
    E_AnimationsArea12 = 119,
    E_AnimationsArea13 = 120,
    E_AnimationsArea14 = 121,
    E_AnimationsArea15 = 122,
    E_AnimationsArea16 = 123,
    E_AnimationsArea17 = 124,
    E_AnimationsArea18 = 125,
    E_AnimationsArea19 = 126,
    E_AnimationsArea20 = 127,
    E_AnimationsArea21 = 128,
    E_AnimationsArea22 = 129,
    E_AnimationsArea23 = 130,
    E_AnimationsArea24 = 131,
    E_AnimationsArea25 = 132,
    E_AnimationsArea26 = 133,
    E_AnimationsArea27 = 134,
    E_AnimationsArea28 = 135,
    E_AnimationsArea29 = 136,
    E_AnimationsArea30 = 137,
    E_AnimationsArea31 = 138,
    E_AnimationsArea32 = 139,
    E_AnimationsArea33 = 140,
    E_AnimationsArea34 = 141,
    E_AnimationsArea35 = 142,
    E_AnimationsArea36 = 143,
    E_AnimationsArea37 = 144,
    E_AnimationsArea38 = 145,
    E_AnimationsArea39 = 146,
    E_AnimationsArea40 = 147,
    E_AnimationsArea41 = 148,
    E_AnimationsArea42 = 149,
    E_AnimationsArea43 = 150,
    E_AnimationsArea44 = 151,
    E_AnimationsArea45 = 152,
    E_AnimationsArea46 = 153,
    E_AnimationsArea47 = 154,
    E_AnimationsArea48 = 155,
    E_AnimationsArea49 = 156,
    E_AnimationsArea50 = 157,
    E_AnimationsArea51 = 158,
    E_AnimationsArea52 = 159,
    E_AnimationsArea53 = 160,
    E_AnimationsArea54 = 161,
    E_AnimationsArea55 = 162,
    E_AnimationsArea56 = 163,
    E_AnimationsArea57 = 164,
    E_AnimationsArea58 = 165,
    E_AnimationsArea59 = 166,
    E_AnimationsArea60 = 167,
    E_AnimationsArea61 = 168,
    E_AnimationsArea62 = 169,
    E_AnimationsArea63 = 170,
    E_AnimationsArea64 = 171,
    E_AnimationsArea65 = 172,
    E_AnimationsArea66 = 173,
    E_AnimationsArea67 = 174,
    E_AnimationsArea68 = 175,
    E_AnimationsArea69 = 176,
    E_AnimationsArea70 = 177,
    E_AnimationsArea71 = 178,
    E_AnimationsArea72 = 179,
    E_AnimationsArea73 = 180,
    E_AnimationsArea74 = 181,
    E_AnimationsArea75 = 182,
    E_AnimationsArea76 = 183,
    E_AnimationsArea77 = 184,
    E_AnimationsArea78 = 185,
    E_AnimationsArea79 = 186,
    E_AnimationsArea80 = 187,
    E_AnimationsArea81 = 188,
    E_AnimationsArea82 = 189,
    E_AnimationsArea83 = 190,
    E_AnimationsArea84 = 191,
    E_AnimationsArea85 = 192,
    E_AnimationsArea86 = 193,
    E_AnimationsArea87 = 194,
    E_AnimationsArea88 = 195,
    E_AnimationsArea89 = 196,
    E_AnimationsArea90 = 197,
    E_AnimationsArea91 = 198,
    E_AnimationsArea92 = 199,
    E_AnimationsArea93 = 200,
    E_AnimationsArea94 = 201,
    E_AnimationsArea95 = 202,
    E_AnimationsArea96 = 203,
    E_AnimationsArea97 = 204,
    E_AnimationsArea98 = 205,
    E_AnimationsArea99 = 206,
    E_LastAnimationsArea = 206,
    E_FirstLanguageArea = 207,
    E_LanguageArea0 = 207,
    E_LanguageArea1 = 208,
    E_LanguageArea2 = 209,
    E_LanguageArea3 = 210,
    E_LanguageArea4 = 211,
    E_LanguageArea5 = 212,
    E_LanguageArea6 = 213,
    E_LanguageArea7 = 214,
    E_LanguageArea8 = 215,
    E_LanguageArea9 = 216,
    E_LastLanguageArea = 216,
    E_AreaNumber = 217,
};

struct CINE_Manager_ {
    struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn hCineList;
    struct MAT_tdstTransformation_ gp_stFixedCameraMatrix;
    struct HIE_tdstSuperObject_* gp_stSPOHandleCamera;
};

struct FON_tdstGeneral_ {
    unsigned int ulElapsedTime;
    unsigned int hRandomHandle;
    unsigned short uwNumberOfLanguages;
    struct stLanguage_* d_sLanguageArray;
    struct stLanguage_* p_stCommonLanguage;
};

struct VID_tdstNextVideoToPlay_ {
    unsigned char ucVideoNumber;
    unsigned char bCanBeInterrupt;
    unsigned char bLoop;
    unsigned char bPlayAfterLevel;
};

struct _tdstFixInfo {
    unsigned int ulNbObject;
    int a20_stObjects[20];
};

struct stLanguage_ {
    int d_pTextsArray;
    unsigned short uwMaxNumberOfTexts;
    unsigned short uwNumberOfTexts;
};

struct tdstLanguageStructure_ {
    char szLanguageCode[20];
    char szLanguageText[20];
};

extern int COL_g_lMaxNumberOfTaggedFaces;
extern int g_hCharacterLauchingSoundEvents;
extern char szLastFixLoaded[256];
extern struct FON_tdstGeneral_ FON_g_stGeneral;
extern int SECT_hNewFatherSector;
extern union _SND_tduRefEvt g_stBeginMapSoundEvent;
extern int gp_stLight;
extern int gp_stNewActualWorld;
extern int gp_stNewDynamicWorld;
extern int gp_stNewInactiveDynamicWorld;
extern int g_iLinkNumberA;
extern int g_iNbPersoOfFixInDynamicHierarchy;
extern struct _tdstFixInfo g_stFixInfo;
extern struct tdstA3dGENERAL_* g_ax_pA3dGENERAL[100];
extern int g_ax_pChannels[100];
extern int g_ax_pDeformations[100];
extern int g_ax_pEvents[100];
extern int g_ax_pFramesKFIndex[100];
extern int g_ax_pFramesNumOfNTTO[100];
extern int g_ax_pHierarchies[100];
extern int g_ax_pKeyFrames[100];
extern int g_ax_pMorphData[100];
extern int g_ax_pNTTO[100];
extern int g_ax_pOnlyFrames[100];
extern int g_ax_pQuaternions[100];
extern int g_ax_pVectors[100];
extern struct tdstStackInfos_ g_tdstStackInfos[100][13];
extern struct tdstSubMapPosition_* gs_hFirstSubMapPosition;
extern int g_pstBinaryViewport;
extern struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn g_pstMainCharacterList;
extern int g_stNewCineManager;
extern unsigned int ChosenLanguage;
extern int GLI_g_StaticCopyOfArrayOfVisualMaterial[256];
extern unsigned int GLI_g_ulNumberOfVisualMaterials;
extern int G_DMM_CurrentAllocMode;
extern unsigned int G_IsLept15;
extern struct VID_tdstNextVideoToPlay_ PLD_Saved_stNextVideoToPlay;
extern unsigned int PLD_g_ulNumberOfFixVisualMaterials;
extern unsigned int PLD_g_ulNumberOfTransitionVisualMaterials;
extern unsigned int bSwamp_60;
extern unsigned long g_NbPersoWithSettingsInFix;
extern int g_a_LinksOfSuperObjectInFix;
extern unsigned int g_bEndGame;
extern unsigned int g_bIsInEncyclo;
extern unsigned int g_bIsInMapinter;
extern unsigned int g_bIsInMenuMap;
extern unsigned int g_bIsInTutorial;
extern int g_hDemoSOList;
extern int g_lNumberOfTexturesInFix;
extern int g_pcAnimationsTimeStamp;
extern int g_pcFixTimeStamp;
extern int g_pcLanguageTimeStamp;
extern int g_pcLvlTimeStamp;
extern unsigned char g_ucIdOfNextTransitionbloc;
extern unsigned int g_ulEngineClass;
extern unsigned int g_ulFixChecksum;
extern int gp_stPersoInDynamicHierarchy[30];
extern int gs_aDEFTableOfTextureAlreadyRead;
extern int gs_aDEFTableOfTextureMemoryChannels;
extern int gs_lNumberOfTextureToCreate;

int SND_fn_iGetNbMusicMarkerSlots(void);
int __stdcall SND_fn_bLoadBank(char* pch_NameWithoutExt);
int __stdcall SND_fn_bUnloadBank(char* pIdStr);
void GLI_TEX_vKillMemoryChannel(unsigned char ucCurrentChannel);
struct _SND_tdstBlockEvent* __stdcall SND_fn_pstGetBlockEventFromId(unsigned int u32_EvtId);
void GLI_HysteresisLevelStart(char* szLevelName);
extern void PS2_fn_vLeaveGLCriticalSection(void);
void CTL_SetCurrentMap(char* Map);
void CheckAllocMode(int Mode);
void CheckForTutorial(char* Name);
void CheckPS2GLMem(void);
void GAM_fn_vSaveGameAfterVideoIfNeeded(void);
void GLI_vLoadCarton(char* levelname);
void GLI_vResetTempList(void);
void GLI_vSetProgressCallBack(unsigned int SizeToRead);
void LS_Create(void);
unsigned char PLD_fn_bIsInFix(void* Ptr);
char* PLD_fn_pcLoadArea(enum _tdeAreaName _eAreaId, char* _szAreaName);
void PLD_fn_vClearAnimationsBanks(int iStartBank, int iNumberOfBanks);
void PLD_fn_vLoadFix(void);
void PLD_fn_vLoadLevel(char* _szLevelName);
void PLD_fn_vReadAnimationsBanks(char** _ppcCMBAddress, int iStartBank, int iNumberOfBanks);
void PLD_fn_vReinitPositionOfFixCharacters(void);
void PLD_fn_vUnLoadFix(void);
void PLD_fn_vUnLoadLevel(void);
void PLD_fn_vUnLoadLevelFamilies(void);
void PLD_fn_vUnLoadTransition(void);
void PLD_vClearCop0Register24Open(void);
void PLD_vClearCop0Register24Plain(void);
void PLD_vClearCop0Register24Sched(void);
void PS2_fn_vEnterGLCriticalSection(void);
int __stdcall SND_fn_bDesInitDataLoadSnd(void);
int __stdcall SND_fn_bInitDataLoadSnd(char* szName);
void __stdcall SND_fn_vFinishLoad(char* pIdStr);
void SND_fn_vStartLoad(void);
void SetAllocMode(int Mode);
char* Strrchr(char* string, int ch);
void debug_printf(char* format, ...);
unsigned char fn_bDoTransition(void);
MNC_tfnAllocator_ fn_pfnCurrentTransitionAllocator(void);
void fn_vResetTransitionAllocatorEven(void);
void fn_vResetTransitionAllocatorOdd(void);
void fn_vTVS(void);
void fn_vTransitionDeallocatorEven(void*);
void fn_vTransitionDeallocatorOdd(void*);
void fn_v_Transition_CorrectTextureChannel(struct GLI_tdstTexture_* p_stTexture);
void fn_v_Transition_CorrectTextureChannelTable(void);
extern void GLI_PrintDebugString(void);

#endif

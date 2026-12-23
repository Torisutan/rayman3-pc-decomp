#ifndef __GAM_H__
#define __GAM_H__

#include "GAM/Objinit.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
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
#include "GAM/PlayAnim/Interpol/a3x_intn.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/State.h"
#include "GAM/AlwAct.h"
#include "GAM/MainChar.h"
#include "GAM/ToolCam.h"
#include "GAM/MultiVP.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/Brain.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Always.h"
#include "GAM/transition.h"
#include "GAM/Basic.h"
#include "GAM/BlackBox.h"
#include "GAM/Caps.h"
#include "GAM/ChanList.h"
#include "GAM/CineDef.h"
#include "GAM/Clock.h"
#include "GAM/Collisio.h"
#include "GAM/Engine.h"
#include "GAM/Fon/fonfont.h"
#include "GAM/Fon/fonmem.h"
#include "GAM/Fon/fontext.h"
#include "GAM/GamFutil.h"
#include "GAM/GamSave2.h"
#include "GAM/GameDisp.h"
#include "GAM/GameMain.h"
#include "GAM/GameMenu2D/DefineMenu2D.h"
#include "GAM/GameMenu2D/KeyMenu2D.h"
#include "GAM/GameMenu2D/PS2Menu2D.h"
#include "GAM/HitPts.h"
#include "GAM/Initeng.h"
#include "GAM/Input.h"
#include "GAM/LipsSync.h"
#include "GAM/Macros.h"
#include "GAM/ObjType.h"
#include "GAM/PlayAnim/Anim.h"
#include "GAM/PlayAnim/Interpol/a3x_cach.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "GAM/PlayAnim/Interpol/a3x_int.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/STRUCTUR/ErrGame.h"
#include "GAM/STRUCTUR/Input_s.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/STRUCTUR/StdObjSt.h"
#include "GAM/TextFrmt.h"
#include "GAM/ToolMatr.h"
#include "GAM/ZdxStuff.h"
#include "GAM/ZeMem.h"
#include "GAM/effect.h"
#include "GAM/ia_dnm.h"
#include "GAM/specif/PC/DspFix.h"
#include "GAM/specif/PC/SubMapPs.h"

#include "MAT/matsprot.h"

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct WP_tdstWayPoint_;
struct tdstEvent_;
struct tdstNodeMainCharacter_;

enum {
    MSE_Save = 0,
    MSE_Restore = 1,
} ;

enum {
    eActionNothing = 0,
    eActionWait = 1,
    eActionEndOfPage = 2,
    eActionBeginOfPage = 3,
    eActionAnimeStamp = 4,
    eActionShakeCamera = 5,
    eActionValidateSelection = 6,
    eActionAreYouSure = 7,
    eActionHelp = 8,
} ;

enum {
    eM2D_BG = 0,
    eM2D_FIX = 1,
    eM2D_TITLE = 2,
} ;

enum {
    eSaveFileTypePage = 0,
    eLoadFileTypePage = 1,
    eLevelTypePage = 2,
    eGameTypePage = 3,
    eOptionsTypePage = 4,
    eControlOptionTypePage = 5,
    eAudioOptionTypePage = 6,
    eVideoOptionTypePage = 7,
    eBonusTypePage = 8,
    eArcadeTypePage = 9,
    eCinematicTypePage = 10,
    eXTraTypePage = 11,
    eAlbumTypePage = 12,
    eHallOfFameTypePage = 13,
    eStartMenuTypePage = 14,
    eCenterScreenTypePage = 15,
    ePal60_1_TypePage = 16,
    ePal60_2_TypePage = 17,
    ePal60_3_TypePage = 18,
    eProgressive_1_TypePage = 19,
    eProgressive_2_TypePage = 20,
    eProgressive_3_TypePage = 21,
    eEndOfGamePage = 22,
} ;

enum _SIF_eInfoTypeId {
    SIF_E_UNDEFINED_INFO = -1,
    SIF_E_ENVIRONMENT_INFO = 0,
    SIF_E_MATERIAL_INFO = 1,
    SIF_E_SIZE_INFO = 2,
};

typedef struct {
    struct tdstNodeMainCharacter_* hFirstElementDyn;
    struct tdstNodeMainCharacter_* hLastElementDyn;
    int lNumberOfElementsDyn;
} tdstMainCharacterList;

struct tdstBlockInfo_ {
    int p_cBeginBlock;
    int p_cEndBlock;
    int p_cFirstFree;
    int p_cMaxMem;
};

struct tdstDeformation_ {
    unsigned short uwChannel1;
    unsigned short uwFrontier1;
    unsigned short uwChannel2;
    unsigned short uwFrontier2;
};

extern int g_BlackScreenUntilNextMap;
extern unsigned char g_bDumpMemory;
extern int g_iComplete;
extern int g_iSoundOnHD;
extern char g_szCdRomExePath[256];
extern char g_szTrueExePath[256];
extern int g_a_szFONInformationModule[3];
extern int g_szFONModuleName;
extern unsigned int g_SAV2_ActiveMemoryCard;
extern struct tdstBlockInfo_ g_a_stSAV2BlocksInfo[1];
extern int no_optim;
extern int bDisplayCenterInitIsDone;
extern char gc_EraseBackground;
extern unsigned char ucIsInitDone4Gendoors;
extern unsigned int g_SCR_a9MemTable[9];
extern int gp_lBeginMapSoundEventID;
extern unsigned int g_NbSaveFile;
extern int g_PAL60Page1;
extern unsigned int g_SelectedTime;
extern int g_bAlbumLoadSucess;
extern int g_bCurrentMaterialBuffer;
extern int g_NbCageMax[10];
extern float g_SpeedScaleStamp;
extern unsigned int __text_end;
extern unsigned int __text_start;
extern int bFirst;
extern int g_AlphabetCharacterPointer;
extern unsigned int g_FixMemHasBeenSet;
extern int g_JustForSPR;
extern unsigned char g_bLoadNewLevel;
extern struct MAT_tdstTransformation_ g_hCamLocalMatrix;
extern struct MAT_tdstTransformation_ g_hCamMatrix;
extern struct MAT_tdstTransformation_ g_hMCLocalMatrix;
extern struct MAT_tdstTransformation_ g_hMCMatrix;
extern int g_iArraySizes;
extern int g_iCurrentSpo;
extern unsigned char g_xA3bOff;
extern struct {
    int pos;
    int size;
} last_video_fd;
extern unsigned char g_ucDisplayActivatedGendoors;
extern unsigned char g_ucDisplayCenters;
extern unsigned char s_bSnapEachFrame;
extern struct tdstBlockInfo_ g_a_stLipsSynchBlocksInfo[1];
extern struct tdstEvent_* gp_stEvents;
extern int g_i_CurrentStorageBank;
extern unsigned int ulFirstTmpA3dGeneral;
extern unsigned char gbUseDeformation;
extern unsigned char g_ucZDCVisible;
extern struct MAT_tdstTransformation_ g_stNewMCMatrix;
extern struct {
    unsigned int u32Limit;
    int pcBase;
    int pcTop;
} g_stTransitionAllocator[2];
extern unsigned char g_ucEngineState;

void VU0_fn_vLoadPrgPlayAnim(void);
void VU0_fn_vWaitEndLoadVU0(void);
unsigned char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex);
void GLI_vUpdateEffectData(unsigned int _ulDeltaT);
void GAM_fn_vWriteStringInUbiIniFile(void);
void MAT_vApplyOnVertexOnVU0(struct MTH3D_tdstVector_* VectDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* VectA);
void fn_v_RotateOneWayPointLinkedToOneSPO(struct WP_tdstWayPoint_* _hWP, struct MAT_tdstTransformation_* p_Transformation);

#endif

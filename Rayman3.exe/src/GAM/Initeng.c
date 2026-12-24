#include <direct.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "GAM.h"
#include "COL.h"
#include "FIL.h"
#include "FMN.h"
#include "TMR.h"
#include "GEO.h"
#include "GMT.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "GLI.h"
#include "PLD.h"
#include "RM3.h"
#include "SAI.h"
#include "ago.h"
#include "cdapfn.h"

#include "SND.h"

#include "DPT.h"

extern char DAT_005d28b8[];
void GLI_fn_vOpenBigFileTextures(char *p_szFileName);
void __cdecl VIG_fn_vCloseBigFileVignette(void);
void __cdecl VIG_fn_vOpenBigFileVignette(char *path);
void __cdecl fn_vSetEngineDLLPath(char *szDirectory);
void __cdecl fn_vSetLevelsDataPath(char *szDirectory);
void __cdecl fn_vSetOptionsDataPath(char *szDirectory);
void __cdecl fn_vSetSaveGameDataPath(char *szDirectory);
void __cdecl fn_vSetSoundDataPath(char *szDirectory);
void __cdecl fn_vSetVignettesDataPath(char *szDirectory);
void __cdecl fn_vSetWorldDataPath(char *szDirectory);

long __stdcall SND_fn_bAddDataDirectory(const char *czDir);

void __stdcall FUN_0043a5a0(void *);
void SND_fn_iInitSound(void *);
char *__cdecl fn_szGetEngineDLLPath(void);
void fn_vInitSoundStruct(void *p_vSndInit);
extern char gs_szApplicationName[];
enum tdeDisplayFixMode_
{
 DFM_DisplayAll       = 0xff,
 DFM_DisplayHitPoints = 0x01,
 DFM_DisplayGameSave  = 0x02,
 DFM_DisplayNothing   = 0x00,
 DFM_NumberOfMode
};
enum tdeInputMode_
{
 IM_Normal,
 IM_Commands,
 IM_NumberOfMode
};

typedef struct tdst3dData_* MS_tdxHandleTo3dData;

CDAPFN_DECLARE_GLOBAL(fn_vInitDeadLoop);

struct _SND_tdstInitStruct {
    int iNbIrxPath;
    int ppchIrxPath;
    int iNbIrxName;
    int ppchIrxName;
    struct _stIDisplay* pstIDisp;
};

struct _stIDisplay {
    int (*pfn_iGsInitialize)(unsigned short, unsigned short, unsigned short);
    void (*pfn_vStartLoop)(void);
    void (*pfn_vEndLoop)(void);
    void (*pfn_vTextDisplay)(int, int, char*);
};

struct stDynSpoInitialPosition {
    struct HIE_tdstSuperObject_* hDynSpo;
    struct MAT_tdstTransformation_ stMatrix;
};

struct stDynSpoInitialPosition g_a50_stDynSpoInitialPos[300];

void fn_vInitDeadLoop(void);
void fn_vReinitTheStaticHierarchie(struct HIE_tdstSuperObject_* hSuperObject);

void fn_vInitGameLoop(void)
{
    unsigned char ucEngineMode;

    ucEngineMode = g_stEngineStructure.eEngineMode;

    GAM_fn_vSetEngineInLevelMode();

    fn_vReinitEngineClock();
    HIE_fn_vInitGlobalMatrixFrameCounter(0);

    if (fn_bIsNextLevelNameValid())
    {
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vFreeNextLevelName();
    }
    else
    {
        fn_vSetLevelName(fn_p_szGetFirstLevelName());
    }

    fn_vInitAllObjectsWhenNewGameStart();
    SAI_fn_bInitAllWhen(1);

    fn_vChangeEngineMode(5);

    fn_vInitLevelLoop();
    fn_vChangeEngineMode(ucEngineMode);

    fn_vTestUnusedComport();
    TFMT_vInitTextAfficheStructure();
    GAM_MultiVP_fn_vInitMultiPlayerMode();
}

void CDAPFN0506_X_fn_vInitDeadLoop(void)
{
    CDAPFN_ENDMARK_X(fn_vInitDeadLoop);
}

void fn_vInitDeadLoop(void)
{
    int i;
    union _SND_tduRefEvt uSoundEvent;
    unsigned char uc_ViewPortIndex;
    struct HIE_tdstSuperObject_* hMaincharacter;

    g_stEngineStructure.stEngineTimer.ulTrameNumber = 0;
    g_stEngineStructure.bEngineFrozen = 0;
    g_stEngineStructure.cCameraMode = 0;
    InitListOfCheapCharacterList();
    fn_vStartEngineClock();
    fn_vReinitTheStaticHierarchie((struct HIE_tdstSuperObject_*)SECT_hFatherSector);

    for (i = 0; i < 300; i++)
    {
        if (g_a50_stDynSpoInitialPos[i].hDynSpo != NULL)
            *g_a50_stDynSpoInitialPos[i].hDynSpo->hLocalMatrix = g_a50_stDynSpoInitialPos[i].stMatrix;
    }

    for (i = 0; i < 300; i++)
    {
        if (g_a50_stDynSpoInitialPos[i].hDynSpo != NULL)
            HIE_fn_vUpdateGlobalMatrix(g_a50_stDynSpoInitialPos[i].hDynSpo);
    }

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++) CAM_fn_vActualizeAViewport(uc_ViewPortIndex);

    SECT_fn_vInitActivationSector((struct HIE_tdstSuperObject_*)g_hLoadedSuperObjectRoot);

    if (g_stEngineStructure.eEngineMode != EM_ModeEnterLevel && g_stEngineStructure.eEngineMode != EM_ModeEnterGame)
    {
        hMaincharacter = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        if (hMaincharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucHitPoints > 0)
        {
            SAI_fn_bInitAllWhen(SAI_eInitWhenPlayerDead);
            fn_vInitAllObjectsWhenPlayerDead();
            IPT_fn_vActivateAllEntryElements();
        }
        else
        {
            fn_vReinitTheMap();
            fn_vInitAllObjectsWhenMapJustLoaded();
        }

        if (g_stEngineStructure.bResurection)
        {
            *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(hMaincharacter, 3dData)) = g_stEngineStructure.stMainCharacterPosition;
            if (g_stEngineStructure.h_StdCamCaracter != NULL)
            {
                *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter, 3dData)) = g_stEngineStructure.stMainCameraPosition;
            }
        }

        g_stEngineStructure.bResurection = 0;
        for (i = 0; i < 4; i++)
            g_a_hSOCurrentMainSector[i] = NULL;
        GLI_cGlobalFogIsOn = 0;
        GLI_vInitWaterplaneModule();
    }

    fn_vReputCharacterSuperObjectAtTheWorld(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));

    if (g_stEngineStructure.eEngineMode == EM_ModeDeadLoop && g_bBeginMapSoundEventFlag)
    {
        uSoundEvent.pstPtr = GAM_p_stGetBlockEventSlotMemory(0);
        SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, uSoundEvent, NULL, NULL);
    }

    GAM_MultiVP_fn_vInitMultiPlayerMode();
    IPO_fn_vLevelReInitRLI();
    CAM_fn_vAssignCameraToAViewport(4, g_stEngineStructure.h_StdCamCaracter);
    CDAPFN_ENDMARK(fn_vInitDeadLoop);
}

void fn_vDesInitDeadLoop(void)
{
    fn_vDestructAllFatherSonLinks();
    fn_vKillAllAlways();
    AGO_vInit();
}

void fn_vReinitTheStaticHierarchie(struct HIE_tdstSuperObject_* hSuperObject)
{
    struct HIE_tdstSuperObject_* hChild;

    hSuperObject->lDrawModeMask |= 0xEE7FFFFF;
    for (hChild = hSuperObject->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        fn_vReinitTheStaticHierarchie(hChild);
}

unsigned char EngineIsFrozen(void)
{
    return g_stEngineStructure.bEngineFrozen;
}

void FUN_00443730(void)
{
    char szDirectory[260];
    char szPath[260];

    _getcwd(szDirectory, sizeof(szDirectory));
    if (DAT_005d28b8[0])
        SND_fn_bAddDataDirectory(DAT_005d28b8);
    else
        SND_fn_bAddDataDirectory(szDirectory);
    sprintf(szPath, "%s%s\\World\\Sound", g_stDataPath.szGameData, "BIN");
    strcat(szPath, "\\");
    SND_fn_bAddDataDirectory(szPath);
}

void FUN_004437b0(void)
{
    long a3_lSndInit[3];

    FUN_0043a5a0(fn_szGetEngineDLLPath());
    fn_vInitSoundStruct(a3_lSndInit);
    SND_fn_iInitSound(a3_lSndInit);
    fn_vReinitEngineClock(0);
    SND_fn_bInitDataLoadSnd(gs_szApplicationName);
}

void FUN_004437f0(void)
{
    char szPath[256];

    fn_vSetEngineDLLPath("DLL");
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World");
    fn_vSetWorldDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World\\Levels");
    fn_vSetLevelsDataPath(szPath);
    FUN_00443730();
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\SaveGame");
    fn_vSetSaveGameDataPath(szPath);
    VIG_fn_vCloseBigFileVignette();
    sprintf(szPath, "%sBIN\\%s", g_stDataPath.szGameData, FUN_00445f20());
    VIG_fn_vOpenBigFileVignette(szPath);
    GLI_fn_vCloseBigFileTextures();
    sprintf(szPath, "%sBIN\\%s", g_stDataPath.szGameData, FUN_00445db0());
    GLI_fn_vOpenBigFileTextures(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Vignette");
    fn_vSetVignettesDataPath(szPath);
    strcpy(szPath, "Videos");
    FUN_0055a9e0(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Options");
    fn_vSetOptionsDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World\\Sound");
    fn_vSetSoundDataPath(szPath);
}

void FUN_00443a50(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    g_stEngineStructure.eInputMode = IM_Normal;
    g_stEngineStructure.eDisplayFixMode = DFM_DisplayAll;
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    g_stEngineStructure.ucPreviousLevel = 0;
    g_stEngineStructure.ucExitIdToQuitPrevLevel = 0;
    g_stEngineStructure.ucLevelGlobalCounter = 0;
    g_stEngineStructure.ucNumberOfPlayersInMultiMode = 1;
    g_stEngineStructure.ucNumberOfColumnsInMultiMode = 1;
    g_stEngineStructure.ucMiniScreenRatioInMultiMode = 0;
    memset(g_stEngineStructure.a_hSO_CurrentMainPlayers, 0, sizeof(g_stEngineStructure.a_hSO_CurrentMainPlayers));
}

void FUN_00443af0(void)
{
    FUN_00442de0("Ubi.bik", 0, 0, 0, 0x4000);
}

void FUN_00443b10(void)
{
    FUN_004544e0(0, 0, 1500);
    FUN_004544e0(0, 1, 65534);
    FUN_004544e0(0, 2, 60000);
    FUN_004544e0(0, 3, 5000);
    FUN_004544e0(0, 4, 40000);
    FUN_004544e0(0, 5, 30000);
    FUN_004544e0(0, 6, 30000);
    FUN_004544e0(0, 7, 52000);
    FUN_004544e0(0, 8, 230000);
    FUN_004544e0(0, 9, 70000);
    FUN_004544e0(0, 10, 10000);
    FUN_004544e0(0, 11, 30000);
    FUN_004544e0(0, 12, 3000);
}

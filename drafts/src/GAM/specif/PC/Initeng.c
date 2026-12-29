#include "GAM.h"

#include "DPT.h"
#include "SVG.h"
#include "SND.h"
#include "GLI.h"
#include "GLI/Specif/DispMode.h"
#include "ago.h"
#include "IPT.h"
#include "AI.h"
#include "PLD.h"
#include "SCT.h"
#include "TXT.h"
#include "RM3.h"
#include "SPO.h"
#include "VID.h"
#include "FIL.h"
#include "GEO.h"
#include "RND.h"
#include "SAI.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_Surface.h"
#include "VIG/Specif/PC_Vignette.h"

HWND FUN_00401300(void);

extern char DAT_005d28b8[];
long __stdcall SND_fn_bAddDataDirectory(const char *czDir);
void __stdcall FUN_0043a5a0(void *);
void SND_fn_iInitSound(void *);
char *__cdecl fn_szGetEngineDLLPath(void);
void fn_vInitSoundStruct(void *p_vSndInit);
void GLI_fn_vOpenBigFileTextures(char *p_szFileName);
void __cdecl fn_vSetEngineDLLPath(char *szDirectory);
void __cdecl fn_vSetLevelsDataPath(char *szDirectory);
void __cdecl fn_vSetOptionsDataPath(char *szDirectory);
void __cdecl fn_vSetSaveGameDataPath(char *szDirectory);
void __cdecl fn_vSetSoundDataPath(char *szDirectory);
void __cdecl fn_vSetVignettesDataPath(char *szDirectory);
void __cdecl fn_vSetWorldDataPath(char *szDirectory);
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
void FUN_00401100(long);
void FUN_00442e80(void);
void FUN_00442f70(long _lPass);
void FUN_00443120(long _lViewport);
unsigned char FUN_004475a0(void);
void FUN_00554fc0(void);
void FUN_004475c0(unsigned char bLoading);
void FUN_00447620(unsigned char bLevelHasTransitionMemory);
void __cdecl GLD_PC_fn_vRestartFrameTimer(void);
void GLI_vComputeTextures(unsigned char ucMemoryChannel);
extern char DAT_005d2b50[];
void FUN_0044b150(void);
void FUN_00454510(void);
void fn_vStopEngineClock();
void GAM_fn_vReadUbiIniFileForGame(void);
void fn_vComputeTempDataPath(void);

char gs_szApplicationName[] = "Rayman3";
unsigned char DAT_005bd8c4 = 1;
unsigned char DAT_005bd8cf = 0;
unsigned char DAT_005bd8d0[64] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char DAT_005bd910[64] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char DAT_005bd950[64] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
struct MAT_tdstTransformation_ g_hCamLocalMatrix;
struct MAT_tdstTransformation_ g_hCamMatrix;
struct MAT_tdstTransformation_ g_hMCLocalMatrix;
struct MAT_tdstTransformation_ g_hMCMatrix;
struct DNM_stDynamics* (*g_a_pfnDynamicFunction[2])(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float);
struct GLI_tdstTexture_* DAT_007eba20;
struct HIE_tdstSuperObject_* gp_stPersoInDynamicHierarchy[30];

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

SYSTEMTIME DAT_007d9e40;
void FUN_00443da0(void);
void FUN_00443b10(void);
#pragma optimize("", off)
void fn_vFirstInitEngine(void)
{
    GetLocalTime(&DAT_007d9e40);
    G_DMM_CurrentAllocMode = 0;
    FUN_00401310();
    FUN_00401320();
    fn_vInitDefaultValuesForSoundVolumes();
    FUN_0048ca00();
    FUN_00443a50();
    MTH_fn_vInit();
    g_ucIsEdInGhostMode = 0;
    fn_vFirstInitEngineClock();
    fn_vVerifySomeProgramVariables();
    FUN_00401310();
    FUN_00401320();
    fn_vInitFrameLenght();
    GAM_fn_vCreateGameDeviceAndViewPorts();
    GLI_PC_fn_vSetOverlayDevice(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[0] - 1, g_stEngineStructure.hDrawSem);
    VIG_fn_vInitVignette();
    FON_fn_vInitFonts();
    DEMO_fn_vAllocateMemory();
    FUN_00443af0();
    FUN_004543e0();
    FUN_004437f0();
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
    VIG_fn_vDisplayVignette(1);
    FUN_00443da0();
    g_cChooseLevel = -1;
    FUN_00443b10();
    FUN_00401310();
    FUN_00401320();
    fn_v_InitInterpol();
    FUN_004437b0();
    GAM_fn_bInitSoundTypes();
    fn_vInitMicrosFunction();
    GAM_fn_vCreateListOfLevel();
    fn_vFirstInitObjectTypeStructure();
    PLD_fn_vLoadFix();
    FUN_005051a0(GAM_PC_fn_hGetAppInstance(), FUN_00401300(), 0);
    GLI_vComputeTextures(HMU_fn_ucGetFixNormalMemoryBlock() + 1);
    GLI_vComputeTextures(HMU_fn_ucGetFixNormalMemoryBlock());
    PLA_fn_vCreateAndInitHeaps();
    fn_vFirstTimeInitCollisionGeometricObject();
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    HIE_fn_vCreateMatrixStack();
    fn_vInitInGameMenu2D();
    FUN_004fb4a0();
    TFMT_vSetDefaultValuesCharacter(1.0f, 2.0f, 0.0f);
    FUN_004545c0();
    GLI_xCreateMaterial(&g_hMaterialForText);
    GLI_xSetMaterialType(g_hMaterialForText, 0x4DDC47F6);
    GLI_fn_vDoCompleteFadeOut(4);
}
#pragma optimize("", on)

void FUN_00443da0(void)
{
    char szText[512];
    RECT stRect;
    HWND hWnd;
    HDC hDC;
    char *pcText;
    unsigned char *pucSource;
    int i;

    hWnd = FUN_00401300();
    hDC = GetDC(hWnd);
    stRect.left = 0;
    stRect.right = GLI_fn_lDisplayModeWidth();
    stRect.top = 0;
    stRect.bottom = GLI_fn_lDisplayModeHeight();
    if (DAT_005bd8cf == 1)
    {
        pcText = szText;
        pucSource = DAT_005bd8d0;
        *pcText++ = 'U';
        *pcText++ = 's';
        *pcText++ = 'e';
        *pcText++ = 'r';
        *pcText++ = ' ';
        *pcText++ = 'N';
        *pcText++ = 'a';
        *pcText++ = 'm';
        *pcText++ = 'e';
        *pcText++ = ' ';
        *pcText++ = ':';
        *pcText++ = ' ';
        for (i = 0; i < 64; i++)
        {
            *pcText = *pucSource++;
            *pcText ^= 0xE1;
            if (*pcText == 0)
                break;
            pcText++;
        }
        *pcText++ = '\n';
        pucSource = DAT_005bd910;
        *pcText++ = 'U';
        *pcText++ = 's';
        *pcText++ = 'e';
        *pcText++ = 'r';
        *pcText++ = ' ';
        *pcText++ = 'C';
        *pcText++ = 'o';
        *pcText++ = 'm';
        *pcText++ = 'p';
        *pcText++ = 'a';
        *pcText++ = 'n';
        *pcText++ = 'y';
        *pcText++ = ' ';
        *pcText++ = ':';
        *pcText++ = ' ';
        for (i = 0; i < 64; i++)
        {
            *pcText = *pucSource++;
            *pcText ^= 0xE1;
            if (*pcText == 0)
                break;
            pcText++;
        }
        *pcText++ = '\n';
        pucSource = DAT_005bd950;
        *pcText++ = 'D';
        *pcText++ = 'a';
        *pcText++ = 't';
        *pcText++ = 'e';
        *pcText++ = ' ';
        *pcText++ = ':';
        *pcText++ = ' ';
        for (i = 0; i < 64; i++)
        {
            *pcText = *pucSource++;
            *pcText ^= 0xE1;
            if (*pcText == 0)
                break;
            pcText++;
        }
        SetTextColor(hDC, RGB(255, 0, 0));
        DrawTextA(hDC, szText, -1, &stRect, DT_CENTER);
    }
    ReleaseDC(hWnd, hDC);
}

void fn_vInitEngineWhenInitApplication(void)
{
    HMU_fn_vFirstInit();
    if (g_ucGameModuleId == 0xFF)
        g_ucGameModuleId = Erm_fn_ucInitErrMsg();
    fn_vComputeTempDataPath();
    GAM_fn_vReadUbiIniFileForGame();
    FUN_0045d2e0();
    GAM_fn_vTreatExeParameters();
    g_stEngineStructure.eEngineMode = 1;
    GEO_xInitGEOError();
    IPT_fn_vFirstInitInput();
    RND_fn_vFirstInitRandom();
    FUN_00554fc0();
    SAI_fn_vFirstInit();
    FIL_fn_vFirstInit();
    FON_fn_vFirstInit();
    AI_fn_vFirstInit();
    FUN_00588120();
    FUN_00500570();
    FUN_00442cc0();
    VIG_fn_vFirstInit();
    SAV2_fn_vFirstInit();
    fn_vInitAndRegisterAllScriptSections();
    HMU_fn_vInitNormalFixMemory(0x96000);
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
    HMU_fn_vInitTempFixMemory(0xC00000);
    HMU_fn_vInitBinaryMemory(0x1200000);
    GAM_fn_vSetEngineInFixMode();
}

void FUN_00443fc0(void)
{
    float a_xNear[5];
    struct tdstEngineTimerStructure_ stEngineTimer;
    char szFirstLevelName[260];
    char szNextLevelName[260];
    struct FIL_tdstFileNameList_* hLevelNameList;
    unsigned char eEngineMode;
    unsigned char ucPreviousLevel, ucExitIdToQuitPrevLevel;
    unsigned char ucIndex;
    void* hDrawSem;

    hLevelNameList = g_stEngineStructure.hLevelNameList;
    eEngineMode = g_stEngineStructure.eEngineMode;
    strcpy(szFirstLevelName, g_stEngineStructure.szFirstLevelName);
    strcpy(szNextLevelName, g_stEngineStructure.szNextLevelName);
    ucPreviousLevel = g_stEngineStructure.ucPreviousLevel;
    ucExitIdToQuitPrevLevel = g_stEngineStructure.ucExitIdToQuitPrevLevel;
    hDrawSem = g_stEngineStructure.hDrawSem;
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
        a_xNear[ucIndex] = ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear;
    stEngineTimer = g_stEngineStructure.stEngineTimer;
    if (fn_bLevelHadTransitionMemory())
    {
        fn_vInitTransitionHierarchy();
        fn_vBeginTransition();
    }
    if (fn_lGetTransitionBloc() != 1)
        fn_vSetTransitionBloc(1);
    else
        fn_vSetTransitionBloc(2);
    PLD_fn_vLoadLevel(g_stEngineStructure.szLevelName);
    DEMO_fn_vLoadDemoIfNeeded();
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
    {
        ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[ucIndex];
        ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear = a_xNear[ucIndex];
    }
    ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[4];
    ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->xNear = a_xNear[4];
    strcpy(g_stEngineStructure.szFirstLevelName, szFirstLevelName);
    strcpy(g_stEngineStructure.szNextLevelName, szNextLevelName);
    g_stEngineStructure.ucExitIdToQuitPrevLevel = ucExitIdToQuitPrevLevel;
    g_stEngineStructure.ucPreviousLevel = ucPreviousLevel;
    g_stEngineStructure.hDrawSem = hDrawSem;
    g_stEngineStructure.stEngineTimer = stEngineTimer;
    g_stEngineStructure.hLevelNameList = hLevelNameList;
    g_stEngineStructure.eEngineMode = eEngineMode;
}

void fn_vInitLevelLoop(void)
{
    char szText[1024];

    sprintf(szText, "Enter function = fn_vInitLevelLoop (%s)", fn_p_szGetLevelName());
    FUN_00447620(fn_bLevelHasTransitionMemory());
    fn_vSetLevelHasTransitionMemory(0);
    g_bLoadNewLevel = 1;
    InitListOfCheapCharacterList();
    SCT_fn_vInitMaterialForGoThrough();
    SECT_fnvInitGlobalsForActivity();
    FUN_00443fc0();
    fn_vReInitAllMiscFlagForAlwaysActiveState();
    GAM_fn_vInitFamiliesToLoad();
    GAM_fn_vInitActorsToLoad();
    GLI_g_bSaveFog = 0;
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    g_AlphabetCharacterPointer = 0;
    g_bInGameMenu = 0;
    fn_vSetDisplayFlag(NULL, 1);
    if (!fn_bLevelHasTransitionMemory())
        memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    GLI_vComputeTextures(HMU_fn_ucGetLevelNormalMemoryBlock());
    if (fn_bLevelHasTransitionMemory())
    {
        if (fn_lGetTransitionBloc() == 1)
        {
            HMU_fn_vSetMemoriesInTransition2Mode();
            GLI_vComputeTextures(HMU_fn_ucGetTransition2NormalMemoryBlock());
        }
        else
        {
            HMU_fn_vSetMemoriesInTransition1Mode();
            GLI_vComputeTextures(HMU_fn_ucGetTransition1NormalMemoryBlock());
        }
        HMU_fn_vSetMemoriesInLevelMode();
    }
    if (fn_bLevelHadTransitionMemory())
    {
        FUN_004475c0(0);
        while (FUN_004475a0())
            Sleep(0);
        fn_vEndTransition();
    }
    g_cChooseLevel = -1;
    FUN_00442e80();
    fn_vInitAllObjectsWhenMapJustLoaded();
    CAM_fn_vInitCameras();
    FUN_00470ed0(DAT_007eba20);
    g_hLoadedSuperObjectRoot = SECT_hFatherSector;
    PLD_fn_vReinitPositionOfFixCharacters();
    SAI_fn_bInitAllWhen(2);
    fn_vInitDeadLoop();
    GAM_fn_vActualizeAllGameViewportSize();
    TXT_vInit();
    if (g_stEngineStructure.eEngineMode == 5 || g_stEngineStructure.eEngineMode == 3)
    {
        if (g_bBeginMapSoundEventFlag)
        {
            GAM_fn_vSaveBlockEventSlotMemory(g_stBeginMapSoundEvent.pstPtr, 0);
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, g_stBeginMapSoundEvent, 0, NULL);
        }
    }
    InitArrayOfDynamicFunction(g_a_pfnDynamicFunction);
    IPT_fn_vResetInputEntry();
    PLA_fn_vInitHeaps();
    bFirst = 0;
    GLI_cGlobalFogIsOn = 0;
    GLI_vInitWaterplaneModule();
    SCT_fn_vInitMirrorFlagForAllSectors(SECT_hFatherSector);
    IPT_fn_vActivateAllEntryElements();
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    AGO_vInit();
    GAM_MultiVP_fn_vInitMultiPlayerMode();
    GLD_PC_fn_vRestartFrameTimer();
    g_bLoadNewLevel = 0;
    AGO_g_iIndexOfClippedSprite = -1;
    FUN_00442f70(0);
    FUN_00443120(0);
    FUN_00442f70(1);
    FUN_00443120(1);
    DAT_005bd8c4 = 0;
    FUN_00470350();
    if (fn_bLevelHadTransitionMemory() && fn_bLevelHasTransitionMemory())
        MEC_fn_vImposeActorMatrix(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));
    sprintf(szText, "Leave function = fn_vInitLevelLoop (%s)", fn_p_szGetLevelName());
    GLI_fn_vCloseBigFileTextures();
}

void fn_vDesInitLevelLoop(void)
{
    char szText[1024];
    long i;
    struct HIE_tdstSuperObject_* hCharacter;
    struct HIE_tdstSuperObject_* hNextCharacter;
    struct HIE_tdstSuperObject_* hMainChar;

    sprintf(szText, "Enter function = fn_vDesInitLevelLoop (%s)", fn_p_szGetLevelName());
    SND_fn_vKillAllObjectSound();
    if (DAT_005d2b50[0])
    {
        SAV2_fn_bSaveAllOnDisk(DAT_005d2b50);
        DAT_005d2b50[0] = 0;
    }
    FUN_0044b150();
    FUN_00470410();
    Toby_DestroyAll();
    DAT_00637dc8 = NULL;
    FUN_00401100(0);
    fn_vDesInitDeadLoop();
    if (!fn_bLevelHasTransitionMemory())
        fn_vStopEngineClock();
    SPO_ReinitSuperimposedArray();
    fn_vKillAllAlwaysModel();
    fn_vLastDesinitAlwaysStructure();
    CINE_fn_pResetCineList();
    PLD_fn_vUnLoadLevelFamilies();
    fn_vDesinitFamilyStructureForPriority(HMU_fn_ucGetLevelNormalMemoryBlock());
    if (!fn_bDoTransition())
        fn_vDestroyAllHierarchy(gp_stActualWorld);
    else
    {
        CAM_fn_vInvalidateViewports();
        hCharacter = gp_stDynamicWorld->hFirstElementDyn;
        hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter);
        while (hCharacter != NULL)
        {
            if (hCharacter->ulTypeOfLinkedObject == 2)
            {
                if (!fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter,SectInfo))->xTransition)
                    fn_vRemoveObjectInSectorList(hCharacter);
            }
            hCharacter = hNextCharacter;
            hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter);
        }
        fn_vRemoveCharactersFromTransitionSector(GAM_fn_hGetCurrentSector(g_stEngineStructure.h_StdCamCaracter));
        fn_vPartiallyDestroyHierarchy(gp_stActualWorld);
        for (i = 0; i < g_iNbPersoOfFixInDynamicHierarchy; i++)
            HIE_fn_vIsolate(gp_stPersoInDynamicHierarchy[i]);
        for (i = 0; i < g_iNbPersoOfFixInDynamicHierarchy; i++)
        {
            struct HIE_tdstSuperObject_* hPerso = gp_stPersoInDynamicHierarchy[i];
            struct HIE_tdstSuperObject_* hWorld = gp_stDynamicWorld;

            LST2_M_DynamicIsolate(hPerso);
            LST2_M_DynamicAddTail(hWorld, hPerso);
        }
        hMainChar = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        g_hMCMatrix = *hMainChar->hGlobalMatrix;
        g_hMCLocalMatrix = *hMainChar->hLocalMatrix;
        g_hCamMatrix = *g_stEngineStructure.h_StdCamCaracter->hGlobalMatrix;
        g_hCamLocalMatrix = *g_stEngineStructure.h_StdCamCaracter->hLocalMatrix;
        fn_vRemoveWorldSectInfo();
    }
    fn_vLastDeinitMorphTaskList();
    FUN_00454510();
    g_hLoadedSuperObjectRoot = NULL;
    fn_vRemoveAllMicros();
    fn_vReputGameViewportCamera();
    FUN_00485800();
    fn_vTakeControlOfLipChannel(NULL, 0);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    if (!fn_bLevelHasTransitionMemory())
        LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    fn_vFreeLevelAllowedMemory();
    if (fn_bLevelHasTransitionMemory() && !fn_bDoTransition())
        fn_vFreeTransitionAllocatedMemory();
    if (g_stEngineStructure.eEngineMode == 6)
        VID_fn_vPlayVideoIfAskedAfterLevel();
    sprintf(szText, "Leave function = fn_vDesInitLevelLoop (%s)", fn_p_szGetLevelName());
}

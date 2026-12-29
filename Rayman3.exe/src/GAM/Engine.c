#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "DPT.h"
#include "ERM.h"
#include "FIL.h"
#include "TMR.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "RM3.h"
#include "SHW.h"
#include "SVG.h"
#include "ago.h"
#include "GAM/TTrouble/Specif/DspFix.h"

void FUN_00401100(unsigned char);
void __stdcall SND_fn_vPurgeDataDirectory(void);

BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);

void (*p_fn_vReadInput)(void) = fn_vEngineReadInput;
void (*p_fn_vEngine)(int) = FUN_00401100;
void (*p_fn_vDisplayAll)(unsigned char) = FUN_00401100;
int bChangedGamedataDirectory = 0;
unsigned char g_ucCurrentViewport = 0;
unsigned char g_bSectorDisplayPriorityFixed = 0;
struct tdstDataPath_ g_stDataPath;

__inline unsigned char ENG_bIsModeDeadLoop(void)
{
    unsigned char b = 0;
    if (g_stEngineStructure.eEngineMode == 2)
        b = 1;
    return b;
}

unsigned char fn_bEndOfGame(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if (g_stEngineStructure.eEngineMode == 2)
        ucReturn = 1;
    return ucReturn;
}

unsigned char fn_bEndOfOneStep(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if ((g_stEngineStructure.eEngineMode == 2) ||
        (g_stEngineStructure.eEngineMode == 6) ||
        (g_stEngineStructure.eEngineMode == 8))
    {
        ucReturn = 1;
    }
    return ucReturn;
}

int FUN_00444810(void)
{
    return g_stEngineStructure.ucCurrentLanguage;
}

void fn_vChooseTheGoodInit(void)
{
    char szFixName[256];
    char szPath[256];

    g_stEngineStructure.ucCurrentImportance = 10;

    switch (g_stEngineStructure.eEngineMode)
    {
    case 10:
        g_stEngineStructure.eEngineMode = 1;

    case 1:
        fn_vFirstInitEngine();
        fn_vFreeNextLevelName();
        fn_vChangeEngineMode(3);

    case 3:
        GAM_fn_vActualizeAllGameViewportSize();
        fn_vInitGameLoop();
        p_fn_vEngine = fn_vEngine;
        if (!fn_bIsEngineInPause())
            p_fn_vDisplayAll = fn_vDisplayAll;
        else
            p_fn_vDisplayAll = FUN_00401100;
        fn_vChangeEngineMode(9);
        fn_vValidateAllOption();
        fn_vFreeNextLevelName();
        fn_vStartEngineClock();
        if (g_bFrozenWhenStart)
        {
            fn_vSaveEngineClock();
            g_stEngineStructure.bEngineFrozen = 1;
        }
        GLI_fn_vInitInstantFadeIn(4);
        SAV2_fn_vUpdateVibrations();
        break;

    case 5:
        if (bChangedGamedataDirectory)
        {
            bChangedGamedataDirectory = 0;
            sprintf(szPath, "%sBIN/fix.lvl", g_stDataPath.szGameData);
            if (_stricmp(szLastFixLoaded, szPath))
            {
                SND_fn_vPurgeDataDirectory();
                FUN_00443730();
                IPT_fn_vDesinitInput();
                PLD_fn_vUnLoadFix();
                PLD_fn_vLoadFix();
                FUN_005051a0(GAM_PC_fn_hGetAppInstance(), FUN_00401300(), 0);
                GLI_fn_vCloseBigFileTextures();
                VIG_fn_vCloseBigFileVignette();
                sprintf(szFixName, "%sBIN\\%s", g_stDataPath.szGameData, FUN_00445db0());
                GLI_fn_vOpenBigFileTextures(szFixName);
                sprintf(szFixName, "%sBIN\\%s", g_stDataPath.szGameData, FUN_00445f20());
                VIG_fn_vOpenBigFileVignette(szFixName);
                VIG_fn_vFreeVignette();
                VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
                VIG_fn_vDisplayVignette(1);
            }
        }
        p_fn_vEngine = fn_vEngine;
        if (!fn_bIsEngineInPause())
            p_fn_vDisplayAll = fn_vDisplayAll;
        else
            p_fn_vDisplayAll = FUN_00401100;
        fn_vInitLevelLoop();
        fn_vChangeEngineMode(9);
        fn_vValidateAllOption();
        GLI_fn_vInitInstantFadeIn(4);
        break;

    case 7:
        fn_vInitDeadLoop();
        fn_vValidateAllOption();
        fn_vChangeEngineMode(9);
        GLI_fn_vInitInstantFadeIn(4);
        break;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodInitInvalidMode);
        break;
    }
}

void fn_vChooseTheGoodDesInit(void)
{
    switch (g_stEngineStructure.eEngineMode)
    {
    case 2:
        fn_vDesInitLevelLoop();
        PLD_fn_vUnLoadFix();
        fn_vLastDesinitEngine();
        break;

    case 6:

        fn_vDesInitLevelLoop();
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vChangeEngineMode(5);
        break;

    case 8:
        fn_vDesInitDeadLoop();
        fn_vChangeEngineMode(7);
        break;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodDesinitInvalidMode);
        break;
    }
}

void fn_vOneTrame(void)
{
    int i;
    unsigned char uc_ViewPortIndex;

    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    if (!fn_bEndOfGame())
    {
        p_fn_vEngine(0);
        AI_vBatchProccessOrder();
        if (g_stEngineStructure.eEngineMode != 2)
        {
            if (g_stEngineStructure.eEngineMode != 8)
            {
                FUN_0047c000();
                if (!GLD_bFlipDeviceWithSynchro(g_stEngineStructure.hGLDDevice, 254))
                    M_GameFatalError(E_uwGameCantFlipDevice);
            }
            fn_vActualizeEngineClock();
            SHW_fn_vGlobalInitShadowCounter();
            GLD_bClearViewportWithChoice(g_stEngineStructure.hGLDDevice, 0, 3);
            if (g_bSectorDisplayPriorityFixed)
            {
                for (i = 0; i < 4; i++)
                {
                    uc_ViewPortIndex = g_a4_ucSectorDisplayPriority[i];
                    if (uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode)
                    {
                        g_ucCurrentViewport = uc_ViewPortIndex;
                        p_fn_vDisplayAll(uc_ViewPortIndex);
                    }
                }
            }
            else
            {
                for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
                {
                    g_ucCurrentViewport = uc_ViewPortIndex;
                    p_fn_vDisplayAll(uc_ViewPortIndex);
                }
            }
            g_ucCurrentViewport = 255;
            CAM_fn_vActualizeAViewport(4);
            HIE_fn_vInitMatrixStack();
            HIE_fn_bInitCameraMatrixStack(&g_stEngineStructure.a_stViewportAttr[4]);
            fn_vDisplayFix(4);
            fn_vClearPlayanimTempGeometricObjects();
            p_fn_vReadInput();
            DEMO_fn_vCloseFirstInit();
        }
    }
}

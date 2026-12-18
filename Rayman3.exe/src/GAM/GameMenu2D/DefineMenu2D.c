#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "TMR.h"
#include "GEO.h"
#include "GLI.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "GLI/Specif/cache.h"
#include "PLD.h"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "LDR/Specif/u_string.h"

struct anon_1 {
    unsigned int Reserved_Key;
    unsigned int Reserved_Key2;
    char Name[8];
    char DateTime[26];
    unsigned int ulScore;
    unsigned int ulNbCage;
};

struct anon_2 {
    unsigned int ulNbCage;
    unsigned int ulScore;
};

struct anon_1 g_aFileEntryArray[100];

static __inline void fn_vR3InlineRecomputeGlobalScore(void)
{
    int i;

    g_aEnvValue[0].ulScore = 0;
    for (i = 1; i < 10; i++)
    {
        g_aEnvValue[0].ulScore += g_aEnvValue[i].ulScore;
    }
    g_RevisitCurrentGlobalScore = g_aEnvValue[0].ulScore;
}

static __inline unsigned int fn_ulR3InlineGetEnvScore(unsigned int ulIndE)
{
    fn_vR3InlineRecomputeGlobalScore();
    if (ulIndE < 10)
        return g_aEnvValue[ulIndE].ulScore;
    return 0;
}

static __inline void fn_vR3InlineSetEnvScore(unsigned int ulIndE, unsigned int ulScore)
{
    if (ulIndE < 10)
        g_aEnvValue[ulIndE].ulScore = ulScore;
    fn_vR3InlineRecomputeGlobalScore();
}

extern void PS2MC_fn_vGetMemoryCardFileHeaders(struct anon_1* pEntries, int lMax, unsigned int* pNbFound, int lFlag);

extern void PS2MC_fn_vGetMemoryCardScreenShotsHeaders(struct anon_1* pEntries, int lMax, unsigned int* pNbFound);

static __inline unsigned int M2D_fn_ulGetEnvScore(unsigned int ulIndE)
{
    fn_vR3RecomputeGlobalScore();
    if (ulIndE < 10)
        return g_aEnvValue[ulIndE].ulScore;
    return 0;
}

static __inline void M2D_fn_vSetEnvScore(unsigned int ulIndE, unsigned int ulScore)
{
    if (ulIndE < 10)
        g_aEnvValue[ulIndE].ulScore = ulScore;
    fn_vR3RecomputeGlobalScore();
}

static __inline void M2D_fn_vGotoShortcutPage(int Page)
{
    if (g_CurrentMenu2DPage != Page)
    {
        fn_vPlaySoundInGameMenu2D(4);
        g_CurrentActionMenu2D = 2;
        g_GotoRight = 1;
        g_CurrentIndSubMenu = -1;
        g_MustCheckMC = 1;
        g_NextPage = Page;
        g_NotRight = 0;
        g_NotLeft = 0;
        g_NoBonusShortcut = 0;
        g_NoGameShortcut = 0;
        fn_vReinitGrayedEntries(Page);
    }
    else
    {
        fn_vPlaySoundInGameMenu2D(10);
    }
}

static __inline unsigned char fn_bIsSaveOK(void)
{
    switch (PS2MC_fn_iGetFunctionResult(0))
    {
    case 1:
        PS2MC_vClearFlag(0);
        return 1;
    case 2:
        PS2MC_vClearFlag(0);
        return 0;
    default:
        printf("ERROR ! fn_bIsSaveOK called when save still in progress \n");
        return 0;
    }
}

void fn_vR3SetEndOfGame(unsigned int ulValue)
{
    g_EndOfGameIsDone = ulValue;
}

void M2D_fn_vForbidExitFromMenu(void)
{
    g_ExitForbidden = 1;
}

unsigned int M2D_fn_ulGetRevisitEnvironmentNumber(void)
{
    if (g_RevisitMode != 0) {
    } else {
        return 0;
    }
    return g_RevisitIndCurrentEnv;
}

void fn_vR3SetEnvNbCage(unsigned int ulIndE, unsigned int ulNbCage)
{
    if (ulIndE < 10)
        g_aEnvValue[ulIndE].ulNbCage = ulNbCage;
}

unsigned int fn_ulR3GetEnvNbCage(unsigned int ulIndE)
{
    return g_aEnvValue[ulIndE].ulNbCage;
}

void fn_vUpdatePlayerGameName(void)
{
    strcpy(g_CurrentSaveName, g_aFileEntryArray[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry].Name);
}

void fn_vR3SetCurrentEnvNumber(unsigned int ulNum)
{
    g_IndCurrentEnv = ulNum;
    if (g_IndCurrentEnv > g_MaxIndCurrentEnv)
        g_MaxIndCurrentEnv = g_IndCurrentEnv;
    if (g_IndCurrentEnv != g_CurrentEnvInit)
    {

        g_CurrentEnvScoreAtBeginingOfLevel = g_aEnvValue[g_IndCurrentEnv].ulScore;
        g_CurrentEnvInit = g_IndCurrentEnv;
    }
}

void fn_vR3SetNbBonusOpen(unsigned int ulNum)
{
    g_NbArcadeOpen = ulNum;
}

void fn_vR3SetNbCineOpen(unsigned int ulNum)
{
    g_NbCinematicOpen = ulNum;
}

void CloseInGameMenu2D(void)
{
    unsigned int ulCurrentTime;

    DesinitGameMenu2D();

    if (g_stEngineStructure.bEngineFrozen)
        fn_vLoadEngineClock();
    g_stEngineStructure.bEngineFrozen = 0;

    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_InGameMenu2DActivated = 0;

    if (MENU_g_bVibration)
    {
        IPT_fn_vResumeAllConstantFFBEffectForAllDevices(ulCurrentTime);
    }
    else
    {
        IPT_fn_vPauseAllConstantFFBEffectForAllDevices(ulCurrentTime);
    }
}

void fn_vInitInGameMenu2D(void)
{

    fn_vInitMaterialForMenu();
    fn_vInitMenuPages();
}

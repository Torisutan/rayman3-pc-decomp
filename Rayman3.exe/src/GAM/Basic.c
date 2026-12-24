#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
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
#include "RND.h"
#include "TXT.h"
#include "Erm/PrivErm.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"
#include "GLI.h"
#include "SND.h"

#include "SVG.h"

unsigned char FIL_fn_bIsFileExist(char *_szFileName);
struct FIL_tdstFileNameList_* FIL_fn_hSearchFile(char *_szFileName,unsigned long ulAttrib);
void FIL_fn_vDestroyOnElementInFileNameList(struct FIL_tdstFileNameListElement_* hFileNameListElement);
char *__cdecl fn_szGetLevelsDataPath(void);
extern char g_szCDRomPath[];

typedef unsigned char tdeEngineMode;

struct stLoadingLevelProperty {
    unsigned short uwMaskValue;
    char szScriptTag[2];
};

static enum GAM_eLoadingMode GAM_gs_tdeLoadingMode;

struct stLoadingLevelProperty GAM_g_a_stLoadingLevel_Properties[2];

void fn_vSetGLIDisplayFlag(unsigned int* p_DisplayMode, unsigned int ulFlag, unsigned char ucValue);
void GAM_fn_vSetEngineInFixMode(void);
void GAM_fn_vSetEngineInLevelMode(void);
void GAM_fn_vSetEngineInTransitionMode(void);

void GAM_fn_vCreateListOfLevel(void)
{
    char szPath[260];
    struct FIL_tdstFileNameList_* hFileNameList;
    struct FIL_tdstFileNameListElement_* hFileNameListElement;
    struct FIL_tdstFileNameListElement_* hNextFileNameListElement;
    long i;

    sprintf(szPath, "%s/*", fn_szGetLevelsDataPath());
    hFileNameList = FIL_fn_hSearchFile(szPath, 0x10);
    g_stEngineStructure.hLevelNameList = hFileNameList;
    if (LST2_M_DynamicGetNumberOfElements(&hFileNameList->hFileNameListAnchor) != 0)
    {
        LST2_M_DynamicForEachMovingElementOf(&hFileNameList->hFileNameListAnchor, hFileNameListElement, hNextFileNameListElement, i)
        {
            sprintf(szPath, "%s/%s/%s.%s", fn_szGetLevelsDataPath(), hFileNameListElement->szFileName, hFileNameListElement->szFileName, "dsc");
            if (!FIL_fn_bIsFileExist(szPath))
                FIL_fn_vDestroyOnElementInFileNameList(hFileNameListElement);
        }
    }
    else
    {
        sprintf(szPath, "%s\\%s/*", g_szCDRomPath, fn_szGetLevelsDataPath());
        hFileNameList = FIL_fn_hSearchFile(szPath, 0x10);
        g_stEngineStructure.hLevelNameList = hFileNameList;
        LST2_M_DynamicForEachMovingElementOf(&hFileNameList->hFileNameListAnchor, hFileNameListElement, hNextFileNameListElement, i)
        {
            sprintf(szPath, "%s\\%s/%s/%s.%s", g_szCDRomPath, fn_szGetLevelsDataPath(), hFileNameListElement->szFileName, hFileNameListElement->szFileName, "dsc");
            if (!FIL_fn_bIsFileExist(szPath))
                FIL_fn_vDestroyOnElementInFileNameList(hFileNameListElement);
        }
    }
    g_stEngineStructure.lSubMapNumber = GAM_M_MakeSubMapNumber(0xFF, 0xFF);
}

void FUN_00444d80(void)
{
    char szPath[9];

    szPath[0] = 'G';
    szPath[1] = 'a';
    szPath[2] = 'm';
    szPath[3] = 'e';
    szPath[4] = 'D';
    szPath[5] = 'a';
    szPath[6] = 't';
    szPath[7] = 'a';
    szPath[8] = 0;
    fn_vSetGameDataPath(szPath);
}

long __cdecl fn_lAToI(char *szString)
{

    if ((szString[0]<'0'&&szString[0]>'9')&&szString[0]!='+'&&szString[0]!='-')
    {
        M_GameFatalError(E_uwGameAToIBadEntry);
    }
    return atoi(szString);
}

void fn_vInitAndRegisterAllScriptSections(void)
{
    TXT_fn_vLoadInit();
}

void fn_vSetFirstLevelName(char *_szName)
{
    strcpy(g_stEngineStructure.szFirstLevelName, _szName);
}

char* fn_p_szGetFirstLevelName(void)
{
    return g_stEngineStructure.szFirstLevelName;
}

void fn_vSetLevelName(char* _szName)
{
    char* p_cDelimiter;

    strcpy(g_stEngineStructure.szLevelName, _szName);
    p_cDelimiter = strchr(g_stEngineStructure.szLevelName, '$');
    if (p_cDelimiter == 0)
    {
        g_stEngineStructure.lSubMapNumber = 0;
    }
    else
    {
        long lSubMap, lEntry;

        *p_cDelimiter++ = 0;
        if (g_stEngineStructure.lSubMapNumber == 0)
            lSubMap = 0;
        else
            lSubMap = fn_lAToI(p_cDelimiter);

        p_cDelimiter = strchr(p_cDelimiter, '$');
        if (p_cDelimiter == 0)
            lEntry = 0;
        else
            lEntry = fn_lAToI(++p_cDelimiter);
        g_stEngineStructure.lSubMapNumber = GAM_M_MakeSubMapNumber(lSubMap, lEntry);
    }
    strcpy(SAV2_g_LevelNameToSave, g_stEngineStructure.szLevelName);
}

char* fn_p_szGetLevelName(void)
{
    return g_stEngineStructure.szLevelName;
}

int fn_lGetSubMapNumber(void)
{
    return g_stEngineStructure.lSubMapNumber;
}

void fn_vSetNextLevelName(char *_szName)
{
    strcpy(g_stEngineStructure.szNextLevelName, _szName);
}

char* fn_p_szGetNextLevelName(void)
{
    return g_stEngineStructure.szNextLevelName;
}

void fn_vFreeNextLevelName(void)
{
    g_stEngineStructure.szNextLevelName[0] = 0;
}

unsigned char fn_bIsNextLevelNameValid(void)
{
    if (g_stEngineStructure.szNextLevelName[0] == 0)
        return 0;
    else
        return 1;
}

void fn_vSetDisplayFlag(unsigned int ulFlag, unsigned char ucValue)
{
    fn_vSetGLIDisplayFlag(&g_stEngineStructure.ulDisplayMode, ulFlag, ucValue);
}

void fn_vSetGLIDisplayFlag(unsigned int* p_DisplayMode, unsigned int ulFlag, unsigned char ucValue)
{
    if (ulFlag == 0)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 0xFFFFFFFF;
        else
            *p_DisplayMode &= 0;
    }
    else if (ulFlag == 2)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 1;
        else
            *p_DisplayMode &= ~1;
    }
    else if (ulFlag == 1)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 2;
        else
            *p_DisplayMode &= ~2;
    }
    else if (ulFlag == 3)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 0x8000;
        else
            *p_DisplayMode &= ~0x8000;
    }
    else if (ulFlag == 4)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 0x1000;
        else
            *p_DisplayMode &= ~0x1000;
    }
    else if (ulFlag == 5)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 4;
        else
            *p_DisplayMode &= ~4;
    }
    else if (ulFlag == 6)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 0x400000;
        else
            *p_DisplayMode &= ~0x400000;
    }
}

unsigned short GAM_fn_uwGetEngineLoading(void)
{
    return (unsigned short)GAM_gs_tdeLoadingMode;
}

void FUN_004453f0(unsigned short usMode)
{
    if (GAM_gs_tdeLoadingMode != usMode)
    {
        switch (usMode)
        {
        case GAM_eFixLoading:
            GAM_fn_vSetEngineInFixMode();
            break;
        case GAM_eLevelLoading:
            GAM_fn_vSetEngineInLevelMode();
            break;
        case GAM_eTransitionLoading:
            GAM_fn_vSetEngineInTransitionMode();
            break;
        }
    }
}

unsigned char GAM_fn_bIsEngineInFixMode(void)
{
    return GAM_gs_tdeLoadingMode == GAM_eFixLoading ? 1 : 0;
}

unsigned char GAM_fn_bIsEngineInTransitionMode(void)
{
    return GAM_gs_tdeLoadingMode == GAM_eTransitionLoading ? 1 : 0;
}

void GAM_fn_vSetEngineInFixMode(void)
{
    GAM_gs_tdeLoadingMode = GAM_eFixLoading;
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
}

void GAM_fn_vSetEngineInLevelMode(void)
{
    GAM_gs_tdeLoadingMode = GAM_eLevelLoading;
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
}

void GAM_fn_vSetEngineInTransitionMode(void)
{
    if (g_bLevelHasTransitionMemory)
    {
        GAM_gs_tdeLoadingMode = GAM_eTransitionLoading;
        if (fn_lGetTransitionBloc() != 1)
        {
            HMU_fn_vSetMemoriesInTransition1Mode();
            GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetTransition1NormalMemoryBlock());
        }
        else
        {
            HMU_fn_vSetMemoriesInTransition2Mode();
            GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetTransition2NormalMemoryBlock());
        }
    }
}

void GAM_fn_vPushAllocMode(enum GAM_eLoadingMode eMode)
{
    g_a_cAllocModeStack[g_iAllocModePos++] = GAM_gs_tdeLoadingMode;
    FUN_004453f0(eMode);
}

void GAM_fn_vPopAllocMode(void)
{
    FUN_004453f0(g_a_cAllocModeStack[--g_iAllocModePos]);
}

void GAM_fn_vSetLoadingLevel(char* _szLevelTag)
{
    char cI;
    unsigned short uwMask;

    GAM_g_uwLoadingLevel = 0;
    if (_szLevelTag == NULL) return;
    cI = 0;
    for (cI = 0; cI < 2; cI++)
    {
        if (strcasecmp(GAM_g_a_stLoadingLevel_Properties[cI].szScriptTag, _szLevelTag) == 0)
        {
            uwMask = GAM_g_a_stLoadingLevel_Properties[cI].uwMaskValue;
            GAM_g_uwLoadingLevel = uwMask;
            break;
        }
    }
}

extern unsigned long GAM_g_ulEngineLoading;
unsigned char GAM_fn_vGetLoadingLevel(unsigned int _uiLevelTag)
{
    unsigned char bRet = ((unsigned short)GAM_g_ulEngineLoading & _uiLevelTag) != 0;
    return bRet;
}

unsigned char fn_bIsEngineInPause(void)
{
    return g_stEngineStructure.bEngineIsInPaused;
}

tdeEngineMode fn_eGetEngineMode(void)
{
    return g_stEngineStructure.eEngineMode;
}

void fn_vSetEngineInPaused(void)
{
    g_stEngineStructure.bEngineIsInPaused = 1;
    g_lCurrentFrameSave = HIE_gs_lCurrentFrame;
    fn_vSaveEngineClock();
    SND_fn_vPauseSound();
}

void fn_vResetEngineFromPaused(void)
{
    HIE_gs_lCurrentFrame = g_lCurrentFrameSave;
    g_stEngineStructure.bEngineIsInPaused = 0;
    fn_vLoadEngineClock();
    SND_fn_vResumeSound();
}

void GAM_fn_vGetRandomMapAndDemoName(char** pp_cMapName, char** pp_cDemoName)
{
    long lRandomValue;
    *pp_cMapName = 0;
    *pp_cDemoName = 0;
    if (g_stEngineStructure.ucNumberOfDemos > 0)
    {
        lRandomValue = RND_fn_lGetLongRandomValue(0, 0, g_stEngineStructure.ucNumberOfDemos - 1);
        *pp_cMapName = g_stEngineStructure.a_szDemoLevelName[lRandomValue];
        *pp_cDemoName = g_stEngineStructure.a_szDemoName[lRandomValue];
    }
}

unsigned char GAM_fn_bLoadBitmapForAGO(void)
{
    return 1;
}

void fn_vLastDesinitAlwaysStructure(void)
{
    fn_vKillAllAlways();
    if (g_stAlways.ulMaxNumberOfAlways != 0) {
        g_stAlways.d_stAlwaysEngineObjectInit = NULL;
        g_stAlways.d_stAlwaysSuperObject = NULL;
        g_stAlways.d_hAlwaysGenerator = NULL;
    }
}

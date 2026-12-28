#include <stddef.h>
#include "MTH.h"
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "TMR.h"
#include "GEO.h"
#include "HMU.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "Tmr/Specif/TimerPrv.h"
#include "GLI/Specif/Init_Gli.h"

#define CHEAT_CODE_DELTA_TIME	1
#define PRF_C_lMaxNbCheatCodeVariable 3
extern int a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];
extern void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void);

short __stdcall TMR_fn_wStopTimer( short wTimerHandle );

unsigned long GAM_g_ulMatc = 0;
unsigned long GAM_g_ulMai = 0;
long DAT_005d2ccc = 0;
unsigned int g_uiAnotherRandom;
struct _stTimerCount g_stRealTimerCountPaused;
struct _stTimerCount g_stRealTimerCount;
float GAM_g_a_xMat[5];
SYSTEMTIME DAT_007d9e50;

void fn_vReinitEngineClock(void)
{
}

void fn_vFirstInitEngineClock(void)
{

    unsigned long ulTimerFreq;

    TMR_fn_wInitLibrary();
    g_stEngineStructure.stEngineTimer.sTimerHandle = TMR_fn_wCreateTimer(1);
    ulTimerFreq        = fn_ulTimerTickPerSecond(1);
    g_stEngineStructure.stEngineTimer.ulTickPerMS = ulTimerFreq / 1000;
}

void __cdecl fn_vInitFrameLenght(void)
{
    MTH_tdxReal xTicks;

    xTicks = (MTH_tdxReal)GLI_g_ulFrameLength;
    g_stEngineStructure.stEngineTimer.xFrameLength = xTicks / (MTH_tdxReal)fn_ulTimerTickPerSecond(1);
}

unsigned int fn_ulDetermineUsefulDT(void)
{
    float xAverage;
    float xResult;
    unsigned long i;
    float xFrameLengthInMs;
    int lResult;

    xFrameLengthInMs = 1000.0f * g_stEngineStructure.stEngineTimer.xFrameLength;
    lResult = (int)g_stEngineStructure.stEngineTimer.ulDeltaTimerCount;

    if ((float)lResult < xFrameLengthInMs)
        lResult = MTH_M_xRealToLong(xFrameLengthInMs);
    else if (lResult > MTH_M_xRealToLong(8.0f * xFrameLengthInMs))
        lResult = MTH_M_xRealToLong(8.0f * xFrameLengthInMs);

    xResult = (float)lResult;
    xAverage = ceil((xResult / 1000.0f) / g_stEngineStructure.stEngineTimer.xFrameLength);
    GAM_g_a_xMat[GAM_g_ulMai] = xResult;

    GAM_g_ulMai++;
    GAM_g_ulMatc++;
    if (GAM_g_ulMai >= 5)
        GAM_g_ulMai = 0;

    xAverage = 0.0f;
    if (GAM_g_ulMatc >= 5)
    {
        GAM_g_ulMatc = 5;
        for (i = 0; i < 5; i++)
            xAverage += GAM_g_a_xMat[i];
        xAverage /= 5.0f;
    }
    else
    {
        for (i = 0; i <= GAM_g_ulMatc; i++)
            xAverage += GAM_g_a_xMat[i];
        xAverage /= (float)(GAM_g_ulMatc + 1);
    }
    return MTH_M_xRealToLong(xAverage);
}

void fn_vStartEngineClock(void)
{
    struct _stTimerCount stCurrent;
    unsigned long i;

    TMR_fn_wResetTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
    TMR_fn_wStartTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrent);

    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = stCurrent.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = stCurrent.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount = stCurrent.m_ulLowPart / g_stEngineStructure.stEngineTimer.ulTickPerMS;
    g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    g_stEngineStructure.stEngineTimer.ulTrameNumber = 1;
    g_stEngineStructure.stEngineTimer.a_ulCounter[0] = 1;
    for (i = 1; i < C_NumberOfCounter; i++)
        g_stEngineStructure.stEngineTimer.a_ulCounter[i] = 0;
}

void fn_vStopEngineClock(void)
{
    TMR_fn_wStopTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
}

void fn_vActualizeEngineClock(void)
{
    static unsigned long s_ulTimeRemainder;
    unsigned long i;
    struct _stTimerCount stCurrentTimerCount;
    unsigned long ulDeltaTime;

    DAT_005d2ccc++;
    if (DAT_005d2ccc >= 60)
    {
        GetLocalTime(&DAT_007d9e50);
        DAT_005d2ccc = 0;
    }

    g_stEngineStructure.stEngineTimer.ulTrameNumber++;

    if (a_lCheatCodeVariable[CHEAT_CODE_DELTA_TIME])
    {
        (*a_p_fnCheatCodeFonction[CHEAT_CODE_DELTA_TIME])();
    }

    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrentTimerCount);

    if (stCurrentTimerCount.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart)
    {
        ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else
    {
        if (stCurrentTimerCount.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart)
            ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
        else
            ulDeltaTime = stCurrentTimerCount.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
    }

    ulDeltaTime += s_ulTimeRemainder;
    g_stEngineStructure.stEngineTimer.ulDeltaTimerCount = ulDeltaTime / g_stEngineStructure.stEngineTimer.ulTickPerMS;
    s_ulTimeRemainder = ulDeltaTime % g_stEngineStructure.stEngineTimer.ulTickPerMS;

    g_stEngineStructure.stEngineTimer.stRealTimeCount = stCurrentTimerCount;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount += g_stEngineStructure.stEngineTimer.ulDeltaTimerCount;

    g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    g_uiAnotherRandom += g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_uiAnotherRandom = (g_uiAnotherRandom << 2) + g_uiAnotherRandom;

    for (i = 2; i < C_NumberOfCounter; i++)
    {
        if (g_stEngineStructure.stEngineTimer.a_ulCounter[i] == i - 1)
            g_stEngineStructure.stEngineTimer.a_ulCounter[i] = 0;
        else
            g_stEngineStructure.stEngineTimer.a_ulCounter[i]++;
    }
}

void fn_vSaveEngineClock(void)
{
    struct _stTimerCount stCurrentTimerCount;
    unsigned int ulDeltaTime;

    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrentTimerCount);

    if (stCurrentTimerCount.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart)
    {
        ulDeltaTime = (unsigned int)stCurrentTimerCount.m_ulLowPart - (unsigned int)g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else if (stCurrentTimerCount.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart)
    {
        ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else
    {
        ulDeltaTime = stCurrentTimerCount.m_ulLowPart + (0xFFFFFFFF - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
    }

    g_stEngineStructure.stEngineTimer.stPauseTime = stCurrentTimerCount;

    g_stEngineStructure.stEngineTimer.ulPauseTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount + ulDeltaTime / g_stEngineStructure.stEngineTimer.ulTickPerMS;
    g_stRealTimerCountPaused = g_stRealTimerCount;
}

void fn_vLoadEngineClock(void)
{
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = g_stEngineStructure.stEngineTimer.stPauseTime.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = g_stEngineStructure.stEngineTimer.stPauseTime.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount       = g_stEngineStructure.stEngineTimer.ulPauseTime;
    TMR_fn_wSetTimerValue(g_stEngineStructure.stEngineTimer.sTimerHandle,
                          &g_stEngineStructure.stEngineTimer.stRealTimeCount);
    TMR_fn_wStartTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
}

void fn_vInitCSOList(struct tdstAChannel_** p_hChannelArray, unsigned int ulNumberOfChannels)
{
    unsigned int ulI;

    *p_hChannelArray = (struct tdstAChannel_*)HMU_fn_p_vMalloc(ulNumberOfChannels * sizeof(struct tdstAChannel_), 1);

    for (ulI = 0; ulI < ulNumberOfChannels; ulI++)
    {
        (*p_hChannelArray)[ulI].hSupObject = NULL;
        (*p_hChannelArray)[ulI].hZoomSupObject = NULL;

        (*p_hChannelArray)[ulI].hZoomSupObject = NULL;
        (*p_hChannelArray)[ulI].p_stNextActiveChannel = NULL;
        (*p_hChannelArray)[ulI].p_stFatherChannel = NULL;
        (*p_hChannelArray)[ulI].bActiveChannel = 1;
        (*p_hChannelArray)[ulI].bControlledChannel = 0;
        (*p_hChannelArray)[ulI].bLipsChannel = 0;
    }
}

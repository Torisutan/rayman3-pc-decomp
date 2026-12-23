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

short __stdcall TMR_fn_wStopTimer( short wTimerHandle );

extern unsigned long GLI_g_ulFrameLength;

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

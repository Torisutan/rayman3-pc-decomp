#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "IPT.h"
#include "TMR.h"
#include "Tmr/Specif/TimerPrv.h"

unsigned char g_ucTmrModuleId = C_ucModuleNotInitialized;
short wTimerCount;
short TimerLibOk;
short TMR_g_wErmOK;
unsigned int a3_ulTimerFrequency[3];
unsigned int a3_ulEventFrequency[3];
struct _tdstTimer a_stTimerTab[16];

void HIE_vSetCharactereRLI(unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, float xPercent)
{
    if (ucNbRLI <= 2 || ucNbRLI >= 0)
    {
        g_ucNbRLIUse = ucNbRLI;
        g_ucIndex1 = (char)ucIndex1 - 1;
        g_ucIndex2 = (char)ucIndex2 - 1;
        g_xPercent = xPercent;
    }
}

void __cdecl fn_vAddTimerValues(struct _stTimerCount* stOp1, struct _stTimerCount* stOp2)
{
    unsigned long ulTmpValue;

    ulTmpValue = stOp1->m_ulLowPart + stOp2->m_ulLowPart;
    if ( ulTmpValue < stOp1->m_ulLowPart )
        stOp1->m_ulHighPart++;
    stOp1->m_ulLowPart = ulTmpValue;

    stOp1->m_ulHighPart += stOp2->m_ulHighPart;
}

void fn_vSubTimerValues(struct _stTimerCount* stOp1, struct _stTimerCount* stOp2)
{
    if ( stOp1->m_ulHighPart == stOp2->m_ulHighPart )
    {
        stOp1->m_ulLowPart -= stOp2->m_ulLowPart;
        stOp1->m_ulHighPart = 0;
    }
    else
    {
        if ( stOp1->m_ulLowPart >= stOp2->m_ulLowPart )
            stOp1->m_ulLowPart -= stOp2->m_ulLowPart;
        else
        {
            stOp1->m_ulLowPart += 0xffffffff - stOp2->m_ulLowPart + 1;
            stOp1->m_ulHighPart--;
        }
        stOp1->m_ulHighPart -= stOp2->m_ulHighPart;
    }
}

short __stdcall TMR_fn_wInitLibrary( void )
{

    if (TimerLibOk != 0) return (0);

    memset((unsigned char*)a_stTimerTab,0,sizeof(struct _tdstTimer)*C_uwTimerMaxCount);
    wTimerCount = 0;


    a3_ulTimerFrequency[C_wTimerFrequencyMedium] = fn_ulTimerTickPerSecond(C_wTimerFrequencyMedium);


    a3_ulEventFrequency[C_wTimerFrequencyMedium] = fn_ulTimerEventTickPerSecond(C_wTimerFrequencyMedium);

    if (!TMR_g_wErmOK)
    {
        Erm_M_InitErrMsg(Tmr);
        TMR_g_wErmOK = 1;
    }

    TimerLibOk++;

    return (0);
}

short __stdcall TMR_fn_wCreateTimer( short wTimerType )
{
    short   i;

    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError(Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerCount == C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError(Tmr, C_ucErmDefaultChannel, E_uwTmrMaxTimerCountReached, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerType > C_wTimerFrequencyMedium )
    {
        Erm_M_UpdateLastError(Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidType, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a3_ulTimerFrequency[wTimerType] == 0 )
    {
        Erm_M_UpdateLastError(Tmr, C_ucErmDefaultChannel, E_uwTmrTypeNotAvailable, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    for ( i = 0 ; i < C_uwTimerMaxCount ; i++ )
        if ( a_stTimerTab[i].m_wTimerState == C_wTimerUnused ) break;
    if ( i == C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError(Tmr, C_ucErmDefaultChannel, E_uwTmrMaxTimerCountReached, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    a_stTimerTab[i].m_wTimerType = wTimerType;
    a_stTimerTab[i].m_wTimerState = C_wTimerReady;
    wTimerCount++;

    return (i);
}

short __stdcall TMR_fn_wStartTimer( short wTimerHandle )
{
    short          wTimerType;
    struct _stTimerCount   stValue;

    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerHandle >= C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerUnused )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerType > C_wTimerFrequencyMedium )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidForEventTimer, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    wTimerType = a_stTimerTab[wTimerHandle].m_wTimerType;
    fn_vTimerGetCounter(wTimerType,&stValue);

    a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulLowPart = stValue.m_ulLowPart;
    a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulHighPart = stValue.m_ulHighPart;

    if ( a_stTimerTab[wTimerHandle].m_wTimerState != C_wTimerPaused )
    {
        a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulLowPart = 0;
        a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulHighPart = 0;
    }

    a_stTimerTab[wTimerHandle].m_wTimerState = C_wTimerRunning;

    return (0);
}

short __stdcall TMR_fn_wStopTimer( short wTimerHandle )
{
    short          wTimerType;
    struct _stTimerCount   stValue;

    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerHandle >= C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerUnused )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerType > C_wTimerFrequencyMedium )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidForEventTimer, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    wTimerType = a_stTimerTab[wTimerHandle].m_wTimerType;

    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerRunning )
    {
        fn_vTimerGetCounter(wTimerType,&stValue);
        a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulLowPart = stValue.m_ulLowPart;
        a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulHighPart = stValue.m_ulHighPart;
    }

    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerPaused )
    {
        a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulLowPart =
          a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulLowPart;
        a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulHighPart =
          a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulHighPart;

        a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulLowPart = 0;
        a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulHighPart = 0;
        a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulLowPart = 0;
        a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulHighPart = 0;
    }

    a_stTimerTab[wTimerHandle].m_wTimerState = C_wTimerStop;

    return (0);
}

short __stdcall TMR_fn_wSetTimerValue( short wTimerHandle, struct _stTimerCount *p_stValue )
{
    short           wTimerType;

    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerHandle >= C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerType > C_wTimerFrequencyMedium )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidForEventTimer, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    wTimerType = a_stTimerTab[wTimerHandle].m_wTimerType;

    a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulLowPart = p_stValue->m_ulLowPart;
    a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulHighPart = p_stValue->m_ulHighPart;

    a_stTimerTab[wTimerHandle].m_wTimerState = C_wTimerPaused;

    return (0);
}

short __stdcall TMR_fn_wReadTimer( short wTimerHandle, struct _stTimerCount *p_stTimerCount)
{
    short           wTimerState;
    struct _stTimerCount    stValue;




    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerHandle >= C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerUnused )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerType > C_wTimerFrequencyMedium )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidForEventTimer, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    wTimerState = a_stTimerTab[wTimerHandle].m_wTimerState;

    switch ( wTimerState )
    {


    case C_wTimerRunning:
        fn_vTimerGetCounter(a_stTimerTab[wTimerHandle].m_wTimerType,p_stTimerCount);
        stValue.m_ulLowPart = a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulLowPart;
        stValue.m_ulHighPart = a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulHighPart;
        fn_vSubTimerValues(p_stTimerCount,&stValue);
        break;


    case C_wTimerStop:
        p_stTimerCount->m_ulLowPart = a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulLowPart;
        p_stTimerCount->m_ulHighPart = a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulHighPart;
        stValue.m_ulLowPart = a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulLowPart;
        stValue.m_ulHighPart = a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulHighPart;
        fn_vSubTimerValues(p_stTimerCount,&stValue);
        break;


    case C_wTimerReady:
    case C_wTimerPaused:
        p_stTimerCount->m_ulHighPart = 0;
        p_stTimerCount->m_ulLowPart = 0;
        break;
    }


    stValue.m_ulLowPart = a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulLowPart;
    stValue.m_ulHighPart = a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulHighPart;
    fn_vAddTimerValues(p_stTimerCount,&stValue);

    return (0);
}

short __stdcall TMR_fn_wResetTimer( short wTimerHandle )
{
    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( wTimerHandle >= C_uwTimerMaxCount )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerUnused )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerType > C_wTimerFrequencyMedium )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidForEventTimer, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    a_stTimerTab[wTimerHandle].m_wTimerState = C_wTimerReady;

    a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulLowPart = 0;
    a_stTimerTab[wTimerHandle].m_stTimerCount_InitValue.m_ulHighPart = 0;
    a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulLowPart = 0;
    a_stTimerTab[wTimerHandle].m_stTimerCount_LastValue.m_ulHighPart = 0;
    a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulLowPart = 0;
    a_stTimerTab[wTimerHandle].m_stTimerCount_TotalValue.m_ulHighPart = 0;

    return (0);
}

short __stdcall TMR_fn_wGetTimerFrequency( short wTimerHandle , unsigned long *p_ulFrequency )
{
    if ( TimerLibOk == 0 )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrLibraryNotInitialized, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }
    if ( a_stTimerTab[wTimerHandle].m_wTimerState == C_wTimerUnused )
    {
        Erm_M_UpdateLastError (Tmr, C_ucErmDefaultChannel, E_uwTmrInvalidHandle, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return (C_wTimerError);
    }

    if ( a_stTimerTab[wTimerHandle].m_wTimerType <= C_wTimerFrequencyMedium )
        *p_ulFrequency = a3_ulTimerFrequency[a_stTimerTab[wTimerHandle].m_wTimerType];
    else
        *p_ulFrequency = a3_ulEventFrequency[a_stTimerTab[wTimerHandle].m_wTimerType - C_wTimerEvent];

    return (0);
}

short __stdcall TMR_fn_wWait(unsigned int ulTimeToWait)
{

    if (!TimerLibOk)
    {
        Erm_fn_v_UpdateLastError(1, g_ucTmrModuleId, 0, 2, -1, 255, 255, NULL);
        return 0x7FFF;
    }

    fn_vTimerWait(ulTimeToWait);

    return 0;
}

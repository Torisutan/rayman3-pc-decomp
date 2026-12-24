#include <windows.h>
#include <mmsystem.h>
#include "TMR.h"
#include "Tmr/Specif/TimerPrv.h"
#include "acp_base.h"

unsigned int fn_ulTimerTickPerSecond(short wTimerType)
{
    LARGE_INTEGER stFrequency;

    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            if (QueryPerformanceFrequency(&stFrequency) == TRUE)
                return stFrequency.LowPart;
    }
    return 0;
}

unsigned int fn_ulTimerEventTickPerSecond(short wTimerType)
{
    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            return 0;
    }
    return 0;
}

void fn_vTimerGetCounter(short wTimerType, void *p_vValue)
{
    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            QueryPerformanceCounter((LARGE_INTEGER *)p_vValue);
            break;
    }
}

void fn_vTimerWait(unsigned int ulTicksToWait)
{
    unsigned long ulStart = timeGetTime();

    while (timeGetTime() - ulStart < ulTicksToWait)
        ;
}

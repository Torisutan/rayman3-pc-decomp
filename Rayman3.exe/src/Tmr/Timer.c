#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "IPT.h"
#include "TMR.h"
#include "Tmr/Specif/TimerPrv.h"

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

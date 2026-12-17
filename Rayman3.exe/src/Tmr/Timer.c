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

#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "Ago.h"
#include "DPT.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "Ipt.h"
#include "PLD.h"
#include "SHW.h"
#include "SPO.h"
#include "SVG.h"
#include "rm3.h"
#include "GAM/TTrouble/Specif/DspFix.h"

__inline unsigned char ENG_bIsModeDeadLoop(void)
{
    unsigned char b = 0;
    if (g_stEngineStructure.eEngineMode == 2)
        b = 1;
    return b;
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

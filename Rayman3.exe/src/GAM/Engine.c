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

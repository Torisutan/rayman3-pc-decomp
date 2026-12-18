#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "PLD.h"

void fn_vEngineReadInput(void)
{

    if (g_stEngineStructure.eInputMode == 0)
    {
        IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        fn_vAnalyse3DOSSpecialInputActions();
    }
}

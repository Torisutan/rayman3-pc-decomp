#include <stddef.h>
#include "AI.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "PLD.h"

void fn_vFreeTransitionAllocatedMemory(void)
{
    PLD_fn_vUnLoadTransition();
    fn_vSetLevelHasTransitionMemory(0);
    HMU_fn_vSetMemoriesInFixMode();
}

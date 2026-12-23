#include <stddef.h>
#include "AI.h"
#include "COL.h"
#include "GAM.h"
#include "SCT.h"
#include "HMU.h"
#include "PLD.h"

void fn_vFreeTransitionAllocatedMemory(void)
{
    PLD_fn_vUnLoadTransition();
    fn_vSetLevelHasTransitionMemory(0);
    HMU_fn_vSetMemoriesInFixMode();
}

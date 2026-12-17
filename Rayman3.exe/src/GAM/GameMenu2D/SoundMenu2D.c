#include "GAM.h"
#include "AI.h"

void fn_vSetStereoGameMenu2D(unsigned int uiSet)
{
    if (uiSet == 1) {
        uiSet = 1;
    } else {
        uiSet = 0;
    }
    SND_fn_vSetStereoSound(uiSet);
}

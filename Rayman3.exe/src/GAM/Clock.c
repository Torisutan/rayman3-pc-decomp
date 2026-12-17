#include <stddef.h>
#include "AI.h"
#include "TMR.h"
#include "GAM.h"
#include "GEO.h"
#include "HMU.h"
#include "MEC.h"
#include "MTH.h"

void fn_vInitCSOList(struct tdstAChannel_** p_hChannelArray, unsigned int ulNumberOfChannels)
{
    unsigned int ulI;

    *p_hChannelArray = (struct tdstAChannel_*)HMU_fn_p_vMalloc(ulNumberOfChannels * sizeof(struct tdstAChannel_), 1);

    for (ulI = 0; ulI < ulNumberOfChannels; ulI++)
    {
        (*p_hChannelArray)[ulI].hSupObject = NULL;
        (*p_hChannelArray)[ulI].hZoomSupObject = NULL;

        (*p_hChannelArray)[ulI].hZoomSupObject = NULL;
        (*p_hChannelArray)[ulI].p_stNextActiveChannel = NULL;
        (*p_hChannelArray)[ulI].p_stFatherChannel = NULL;
        (*p_hChannelArray)[ulI].bActiveChannel = 1;
        (*p_hChannelArray)[ulI].bControlledChannel = 0;
        (*p_hChannelArray)[ulI].bLipsChannel = 0;
    }
}

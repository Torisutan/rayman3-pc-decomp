#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "ERM.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "PLD.h"

static __inline struct AI_tdstMind_* AI_M_p_stGetMind(struct tdstEngineObject_* p_stObject) { return p_stObject->h_Brain->p_stMind; }

void fn_vBrainDesinit(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Brain) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

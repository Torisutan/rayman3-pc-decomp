#ifndef __GAM_ACTIONS_BRAIN_H__
#define __GAM_ACTIONS_BRAIN_H__

#include "GAM/Objinit.h"

struct tdstEngineObject_;

void fn_vBrainAlloc(struct tdstEngineObject_* p_stObject);
void fn_vBrainCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vBrainDesinit(struct tdstEngineObject_* p_stObject);
void fn_vBrainFree(void);
void fn_vBrainInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);

#define AI_M_stGetMindOfSuperObj(hSupObj) ((struct AI_tdstMind_ *)fn_p_stBrainGetMind(M_GetMSHandle((hSupObj), Brain)))

#endif

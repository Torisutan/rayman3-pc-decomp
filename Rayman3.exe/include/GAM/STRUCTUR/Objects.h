#ifndef __GAM_STRUCTUR_OBJECTS_H__
#define __GAM_STRUCTUR_OBJECTS_H__

#include "GAM/InitEnum.h"

struct tdstEngineObject_;

struct tdstStructureHandleFunction_ {
    void (*p_fn_vCopyCloneMSFunction)(struct tdstEngineObject_*, struct tdstEngineObject_*);
    unsigned int (*p_fn_ulSizeOfFunction)(void);
    void (*p_fn_vAllocFunction)(struct tdstEngineObject_*);
    void (*p_fn_vFreeFunction)(struct tdstEngineObject_*);
    void (*p_fn_vInitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
    void (*p_fn_vDesinitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
};

#endif

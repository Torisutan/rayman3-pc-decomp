#ifndef __GAM_STRUCTUR_OBJECTS_H__
#define __GAM_STRUCTUR_OBJECTS_H__

#include "GAM/InitEnum.h"

struct tdst3dData_;
struct tdstBrain_;
struct tdstCineinfo_;
struct tdstCollSet_;
struct tdstDynam_;
struct tdstMSLight_;
struct tdstMSSound_;
struct tdstMSWay_;
struct tdstMicro_;
struct tdstSectInfo_;
struct tdstStandardGame_;

struct tdstEngineObject_ {
    struct tdst3dData_* h_3dData;
    struct tdstStandardGame_* h_StandardGame;
    struct tdstDynam_* h_Dynam;
    struct tdstBrain_* h_Brain;
    struct tdstCineinfo_* h_Cineinfo;
    struct tdstCollSet_* h_CollSet;
    struct tdstMSWay_* h_MSWay;
    struct tdstMSLight_* h_MSLight;
    struct tdstSectInfo_* h_SectInfo;
    struct tdstMicro_* h_Micro;
    struct tdstMSSound_* h_MSSound;
};

struct tdstStructureHandleFunction_ {
    void (*p_fn_vCopyCloneMSFunction)(struct tdstEngineObject_*, struct tdstEngineObject_*);
    unsigned int (*p_fn_ulSizeOfFunction)(void);
    void (*p_fn_vAllocFunction)(struct tdstEngineObject_*);
    void (*p_fn_vFreeFunction)(struct tdstEngineObject_*);
    void (*p_fn_vInitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
    void (*p_fn_vDesinitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
};

#endif

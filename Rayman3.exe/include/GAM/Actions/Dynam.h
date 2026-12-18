#ifndef __GAM_ACTIONS_DYNAM_H__
#define __GAM_ACTIONS_DYNAM_H__

#include "MTH/MTH3d.h"
#include "GAM/Objinit.h"
#include "acp_base.h"

struct DNM_stDynamics;
struct HIE_tdstSuperObject_;
struct tdstEngineObject_;

enum eDynamicSize_ {
    eDynamicSizeBase = 0,
    eDynamicSizeAdvanced = 1,
    eDynamicSizeComplex = 2,
};

struct DNM_stParsingDatas {
    struct MTH3D_tdstVector_ stPosition;
    float xOutAlpha;
    struct MTH3D_tdstVector_ stVector;
};

struct tdstDynam_ {
    struct DNM_stDynamics* p_stDynamics;
    struct DNM_stParsingDatas* p_stParsingDatas;
    int eUsedMechanics;
};

extern char g_cInitializingTransitionSPO;

struct DNM_stDynamics* fn_p_stDynamGetDynamics(struct tdstDynam_* h_Dynam);
struct DNM_stDynamics* fn_p_stDynamGetDynamicsSO(struct HIE_tdstSuperObject_* hSupObj);
struct DNM_stParsingDatas* fn_p_stDynamGetParsingDatas(struct tdstDynam_* h_Dynam);
unsigned int fn_ulCollSetSizeOf(void);
void fn_vDynamAlloc(struct tdstEngineObject_* p_stObject);
void fn_vDynamCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vDynamDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vDynamFree(struct tdstEngineObject_* p_stObject);
void fn_vDynamInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vDynamSetUsedMechanics(struct tdstDynam_* h_Dynam, int eUsedMechanics);
void fn_v_DynamicAlloc(struct tdstDynam_* h_Dynam, enum eDynamicSize_ eSize, ACP_tdxBool bCollision, ACP_tdxBool bAlways);
void fn_v_DynamicFree(struct tdstDynam_* h_Dynam);

void fn_vDynamSetDynamics(struct tdstDynam_* h_Dynam, struct DNM_stDynamics* p_stDynam);

#endif

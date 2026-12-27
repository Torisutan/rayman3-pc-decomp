#ifndef __GAM_ACTIONS_BRAIN_H__
#define __GAM_ACTIONS_BRAIN_H__

#include "SCT/Sector.h"

struct tdstEngineObject_;

void fn_vBrainAlloc(struct tdstEngineObject_* p_stObject);
void fn_vBrainCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vBrainDesinit(struct tdstEngineObject_* p_stObject);
void fn_vBrainFree(void);
void fn_vBrainInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
unsigned int fn_ulBrainSizeOf(void);

typedef struct tdstBrain_ *MS_tdxHandleToBrain;
#define AI_M_stGetMindOfSuperObj(hSupObj) ((struct AI_tdstMind_ *)fn_p_stBrainGetMind(M_GetMSHandle((hSupObj), Brain)))
#define M_pstGetMindOfBrain(h_Brain) fn_p_stBrainGetMind(h_Brain)
#define M_vSetLastCollidedGoThroughMaterialOfBrain(h_Brain, hGameMaterial) fn_vBrainSetLastCollidedGoThroughMaterial((h_Brain),(hGameMaterial))
#define M_vSetWarnMechanicsFlagOfBrain(h_Brain, bFlag) fn_vBrainSetWarnMechanicsFlag((h_Brain),(bFlag))
#define fn_bBrainWaterCollideSO(hSupObj)	fn_bBrainGetWarnMechanicsFlag(M_GetMSHandle(hSupObj,Brain))

static __inline ACP_tdxBool fn_bBrainGetWarnMechanicsFlag(struct tdstBrain_* h_Brain)
{
	return(h_Brain->bWarnMechanicsFlag);
}

__inline struct AI_tdstMind_ *fn_p_stBrainGetMind(struct tdstBrain_ *h_Brain)
	{ return(h_Brain->p_stMind); }

static __inline
void fn_vBrainSetLastCollidedGoThroughMaterial(struct tdstBrain_* h_Brain, struct GMT_tdstGameMaterial_* _hGameMaterial)
{
	h_Brain->hLastCollidedGoThroughMaterial = _hGameMaterial;
}

static __inline
void fn_vBrainSetWarnMechanicsFlag(struct tdstBrain_* h_Brain, ACP_tdxBool _bFlag)
{
	h_Brain->bWarnMechanicsFlag = _bFlag;
}

#endif

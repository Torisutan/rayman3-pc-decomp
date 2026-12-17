#ifndef __AI_AIGAME_ACTMAIN_H__
#define __AI_AIGAME_ACTMAIN_H__

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* fn_p_stExecuteActionInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stFrozenWaitInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
unsigned char fn_ucExecuteAction(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucFrozenWait(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucWaitEndOfAction(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucWaitEndOfAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fn_vInitDistanceWaypoint(void);

#endif

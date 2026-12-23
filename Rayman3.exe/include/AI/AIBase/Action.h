#ifndef __AI_AIBASE_ACTION_H__
#define __AI_AIBASE_ACTION_H__

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

extern unsigned char g_ucNewActionReturn;
extern unsigned char g_ucUseDefaultActionReturn;

struct tdstNodeInterpret_* fn_p_stDefaultActionInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);

#define M_TestActionReturn(ActionReturn,Flag) ( ( (ActionReturn) & (Flag) ) == (Flag) )

#endif

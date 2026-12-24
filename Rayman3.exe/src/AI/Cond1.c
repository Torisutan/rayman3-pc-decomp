#include "AI.h"

unsigned char IPT_fn_bIsJoystickControlAvailable(void);

struct tdstNodeInterpret_* fn_p_stAJoypadIsConnected(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *p_lValue = IPT_fn_bIsJoystickControlAvailable();
    return p_stTree;
}

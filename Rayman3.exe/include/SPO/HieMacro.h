#ifndef __SPO_HIEMACRO_H__
#define __SPO_HIEMACRO_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;

void HIE_fn_SO_SwitchSuperImposedTab(int lParam);
void HIE_fn_SO_vClearSuperimposedFlag(struct HIE_tdstSuperObject_* _hSO);
void HIE_fn_SO_vSetSuperimposedFlag(struct HIE_tdstSuperObject_* _hSO);
struct HIE_tdstSuperObject_* HIE_fn_hGetElementFormFixViewport(ACP_tdxIndex xIndex);

#define HIE_fn_SO_bHasZoomInsteadOfScale( _hSO ) (HIE_M_xGetSuperObjectMember( _hSO, ulFlags ) & HIE_C_Flag_ulZoomInsteadOfScale)

#endif

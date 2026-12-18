#ifndef __SPO_HIEMTSTK_H__
#define __SPO_HIEMTSTK_H__

#include "MAT/matsprot.h"
#include "acp_base.h"

struct GLD_tdstViewportAttributes_;
struct MAT_tdstTransformation_;

extern int HIE_g_lNbMatrixInStack;
extern int g_p_stCurrentInCamCoordsMatrix;
extern struct MAT_tdstTransformation_ HIE_g_a_stCameraMatrixStack[51];
extern unsigned int HIE_g_lNbMatrixInCameraStack;
extern struct MAT_tdstTransformation_* HIE_g_a_hMatrixStack[50];

ACP_tdxBool HIE_fn_bInitCameraMatrixStack(struct GLD_tdstViewportAttributes_* _hVpt);
ACP_tdxBool HIE_fn_bLoadIdentity(void);
void HIE_fn_vCreateMatrixStack(void);
void HIE_fn_vInitMatrixStack(void);

#endif

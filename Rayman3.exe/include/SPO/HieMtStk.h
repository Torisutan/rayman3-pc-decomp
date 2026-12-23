#ifndef __SPO_HIEMTSTK_H__
#define __SPO_HIEMTSTK_H__

#include "acp_base.h"
#include "HDL.h"
#include "MAT/matsprot.h"

struct MAT_tdstTransformation_;

extern int HIE_g_lNbMatrixInStack;
extern int g_p_stCurrentInCamCoordsMatrix;
extern struct MAT_tdstTransformation_ HIE_g_a_stCameraMatrixStack[51];
extern unsigned int HIE_g_lNbMatrixInCameraStack;
extern struct MAT_tdstTransformation_* HIE_g_a_hMatrixStack[50];

ACP_tdxBool HIE_fn_bInitCameraMatrixStack(GLD_tdxHandleToViewportAttributes _hVpt);
ACP_tdxBool HIE_fn_bLoadIdentity(void);
void HIE_fn_vCreateMatrixStack(void);
void HIE_fn_vInitMatrixStack(void);

#define HIE_C_lMaxMatrixInStack	50
#define OK 1

#endif

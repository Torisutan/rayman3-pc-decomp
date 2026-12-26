#ifndef __SPO_HIEMTSTK_H__
#define __SPO_HIEMTSTK_H__

#include "HDL.h"
#include "MAT/matsprot.h"

struct MAT_tdstTransformation_;

extern int HIE_g_lNbMatrixInStack;
extern struct MAT_tdstTransformation_* g_p_stCurrentInCamCoordsMatrix;
extern struct MAT_tdstTransformation_ HIE_g_a_stCameraMatrixStack[51];
extern unsigned int HIE_g_lNbMatrixInCameraStack;
extern struct MAT_tdstTransformation_* HIE_g_a_hMatrixStack[50];
extern struct MAT_tdstTransformation_* HIE_g_hCurrentMatrix;

ACP_tdxBool HIE_fn_bInitCameraMatrixStack(GLD_tdxHandleToViewportAttributes _hVpt);
ACP_tdxBool HIE_fn_bLoadIdentity(void);
void HIE_fn_vCreateMatrixStack(void);
void HIE_fn_vInitMatrixStack(void);
struct MAT_tdstTransformation_* GEO_fn_hCreateMatrix(void);
struct MAT_tdstTransformation_* HIE_fn_pGetCurrentInCamCoordsMatrix(void);

ACP_tdxBool HIE_fn_bPopMatrix(void);

#define HIE_C_lMaxMatrixInStack	50
#define OK 1

#endif

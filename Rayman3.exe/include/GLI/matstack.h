#ifndef __GLI_MATSTACK_H__
#define __GLI_MATSTACK_H__

#include "MAT/matsprot.h"

struct MAT_tdstTransformation_;

extern struct MAT_tdstTransformation_* g_p_stCurrentMatrix;
extern struct MAT_tdstTransformation_ g_aDEF_stMatrixStack[1];
extern int g_lNbMatrixInStack;

#define GLI_C_lMaxMatrixInStack 100

#endif

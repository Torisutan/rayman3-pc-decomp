#include "GLI.h"
#include "MAT.h"
#include "RM3.h"
#include "SPO.h"

struct MAT_tdstTransformation_ g_aDEF_stMatrixStack[1];
int g_lNbMatrixInStack;
struct MAT_tdstTransformation_* g_p_stCurrentMatrix;

void GLI_xInitMatrixStack ( void )
{
    short i;

    g_lNbMatrixInStack = 0;
    for ( i = 0 ; i < GLI_C_lMaxMatrixInStack ; i++ )
        MAT_fn_vSetIdentity(&g_aDEF_stMatrixStack[i]);
    g_p_stCurrentMatrix = &g_aDEF_stMatrixStack[g_lNbMatrixInStack];
    g_lNbMatrixInStack++;
}

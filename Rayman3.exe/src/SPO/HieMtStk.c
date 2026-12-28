#include "AI.h"
#include "GAM.h"
#include "GLI.h"
#include "MAT.h"
#include "HMU.h"
#include "IPT.h"
#include "SPO.h"

#define HIE_M_vUpdateStack()\
{\
	g_p_stCurrentMatrix=HIE_g_hCurrentMatrix=HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack-1];\
}
#define HIE_M_vUpdateCameraMatrixStack()	\
{\
	g_p_stCurrentInCamCoordsMatrix = &HIE_g_a_stCameraMatrixStack[HIE_g_lNbMatrixInCameraStack-1];	\
}

struct MAT_tdstTransformation_* g_p_stCurrentInCamCoordsMatrix;
unsigned int HIE_g_lNbMatrixInCameraStack;
struct MAT_tdstTransformation_ HIE_g_a_stCameraMatrixStack[51];
struct MAT_tdstTransformation_* HIE_g_hCurrentMatrix;
struct MAT_tdstTransformation_* HIE_g_a_hMatrixStack[50];

void HIE_fn_vCreateMatrixStack(void)
{
    HIE_g_a_hMatrixStack[0] = GEO_fn_hCreateMatrix();
    HIE_g_lNbMatrixInStack  = 1;
}

void HIE_fn_vInitMatrixStack(void)
{
    HIE_g_lNbMatrixInStack = 0;
    MAT_fn_vSetIdentity((struct MAT_tdstTransformation_*)HIE_g_a_hMatrixStack[0]);
    HIE_g_lNbMatrixInStack++;
    g_p_stCurrentMatrix = (struct MAT_tdstTransformation_*)(HIE_g_hCurrentMatrix = HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1]);
}

ACP_tdxBool HIE_fn_bLoadIdentity(void)
{
    unsigned int uIndex;
    struct MAT_tdstTransformation_* p_stMatrix;
    if (HIE_g_lNbMatrixInStack == 50) return 0;

    HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack] = HIE_g_a_hMatrixStack[0];
    HIE_g_lNbMatrixInStack++;
    g_p_stCurrentMatrix = (struct MAT_tdstTransformation_*)(HIE_g_hCurrentMatrix = HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1]);
    return 1;
}

ACP_tdxBool HIE_fn_bPopMatrix(void)
{
	if( HIE_g_lNbMatrixInStack == 0 )
		return 0;

	HIE_g_lNbMatrixInStack--;
	HIE_M_vUpdateStack();
	return 1;
}

ACP_tdxBool HIE_fn_bStoreMatrix( GEO_tdxHandleToMatrix _hMatrix )
{
	if( HIE_g_lNbMatrixInStack == HIE_C_lMaxMatrixInStack )
		return 0;

	HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack] = _hMatrix;

	HIE_g_lNbMatrixInStack++;
	HIE_M_vUpdateStack();
	return 1;
}

ACP_tdxBool HIE_fn_bInitCameraMatrixStack(GLD_tdxHandleToViewportAttributes _hVpt)
{
    HIE_g_lNbMatrixInCameraStack = 0;
    HIE_g_a_stCameraMatrixStack[0] = ((struct GLI_tdstSpecificAttributesFor3D_*)_hVpt->p_vSpecificToXD)->p_stCam->stMatrix;
    HIE_g_lNbMatrixInCameraStack++;
    HIE_M_vUpdateCameraMatrixStack();
    return 1;
}

ACP_tdxBool HIE_fn_bPushOnCameraMatrixStack( GEO_tdxHandleToMatrix _hMatrix )
{
	if( !HIE_g_lNbMatrixInCameraStack || HIE_g_lNbMatrixInCameraStack == HIE_C_lMaxMatrixInStack )
		return 0;

	POS_fn_vMulMatrixMatrix( &HIE_g_a_stCameraMatrixStack[HIE_g_lNbMatrixInCameraStack] , &HIE_g_a_stCameraMatrixStack[HIE_g_lNbMatrixInCameraStack-1]
																					    ,  (struct MAT_tdstTransformation_ *)_hMatrix );
	HIE_g_lNbMatrixInCameraStack++;
	HIE_M_vUpdateCameraMatrixStack();

	return 1;
}

ACP_tdxBool HIE_fn_bPopOnCameraMatrixStack(void)
{
	if( HIE_g_lNbMatrixInCameraStack == 0 )
		return 0;

	HIE_g_lNbMatrixInCameraStack--;
	HIE_M_vUpdateCameraMatrixStack();

	return 1;
}

struct MAT_tdstTransformation_* HIE_fn_pGetCurrentInCamCoordsMatrix(void)
{
	return g_p_stCurrentInCamCoordsMatrix;
}

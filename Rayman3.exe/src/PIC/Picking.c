#include "PIC.h"

#include "MTH.h"
#include "GLI.h"

#define MTH3D_M_xVectorGap(VectA, VectB)                                                \
                        (MTH_M_xSqrt( MTH3D_M_xVectorGapSqr(VectA, VectB) ))
void POS_fn_vMulMatrixVertex ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource ) ;

int PIC_bIntersectSegmentWithGeometricObject(struct MTH3D_tdstVector_ *p_stCameraPos,
                                              struct MTH3D_tdstVector_ *p_stVertex12,
                                              struct GEO_tdstGeometricObject_ *p_stObject ,
                                              GLI_tdstPickedObject *p_stPickedObject)
{

	ACP_tdxIndex xNbElements;
	int bTest,bReturn = FALSE;
	struct MTH3D_tdstVector_ stSouris3D;

	MTH3D_M_vAddVector(&stSouris3D, p_stCameraPos, p_stVertex12);

    bTest = INT_fn_bIntersectSegmentWithFaceOfCollideObject(p_stCameraPos,
		&stSouris3D,
		p_stVertex12,
		p_stObject,
		PIC_C_DepthPickingElements,
		&xNbElements,
		p_stPickedObject->aDEF_stDataOfElement);

    if( bTest )
    {
		struct MTH3D_tdstVector_ stTemp;
		ACP_tdxIndex i;

		POS_fn_vMulMatrixVertex(&stTemp, g_p_stCurrentMatrix, p_stCameraPos);

		for(i=0; i<xNbElements; i++)
		{
			POS_fn_vMulMatrixVertex(&(p_stPickedObject->aDEF_stDataOfElement[i].stHit),
				g_p_stCurrentMatrix,
				&(p_stPickedObject->aDEF_stDataOfElement[i].stHit));

			p_stPickedObject->aDEF_stDataOfElement[i].xDistance =
				MTH3D_M_xVectorGap(&stTemp, &(p_stPickedObject->aDEF_stDataOfElement[i].stHit));
		}
		p_stPickedObject->xNbElements = xNbElements;
		p_stPickedObject->xModePicking = PIC_C_ModePickingFace;

		bReturn = TRUE;
    }

	return bReturn;
}

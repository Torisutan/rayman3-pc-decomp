#include "AI.h"
#include "MTH.h"
#include "GEO.h"
#include "acp_base.h"
#include "HDL.h"
#include "GLD.h"
#include "GLI.h"
#include "MAT.h"
#include "ago.h"
#include "GLI/Specif/mater_st.h"

void GEO_vGetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3)
{
    struct GEO_tdstElementIndexedTriangles_* param0;
    param0 = hObject->d_stListOfElements[hElement];
    *p_xPoint1 = ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripled->a3_xIndex + 0))[xIndexOfFace].a3_xIndex[0];
    *p_xPoint2 = ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripled->a3_xIndex + 1))[xIndexOfFace].a3_xIndex[0];
    *p_xPoint3 = ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripled->a3_xIndex + 2))[xIndexOfFace].a3_xIndex[0];
}

void GEO_vSetIndexedUVOfFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xUV1, ACP_tdxIndex xUV2, ACP_tdxIndex xUV3)
{
    struct GEO_tdstElementIndexedTriangles_* param0;
    param0 = hObject->d_stListOfElements[hElement];
    ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripledIndexUV->a3_xIndex + 0))[xIndexOfFace].a3_xIndex[0] = xUV1;
    ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripledIndexUV->a3_xIndex + 1))[xIndexOfFace].a3_xIndex[0] = xUV2;
    ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripledIndexUV->a3_xIndex + 2))[xIndexOfFace].a3_xIndex[0] = xUV3;
}

int GEO_lGetIndexedTriangleNbFaces(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement)
{
    return ((struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[hElement])->xNbFaces;
}

void GEO_vSetUVOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfUV, struct ACP_tdst2DUVValues_* p_stUV)
{
    ((struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[hElement])->d_stListOfElementUV[xIndexOfUV] = *p_stUV;
}

void GEO_vSetVisualMaterialOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, struct GLI_tdstMaterial_* hVisualMaterial)
{
    ((struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[hElement])->hVisualMaterial = hVisualMaterial;
}

void GEO_vSetElementVisibleInPortalFlag(struct GEO_tdstGeometricObject_* hObject, short hElement, unsigned char bVisible)
{
    ((struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[hElement])->bVisibleInPortal = bVisible;
}

int GEO_lCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stSphereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, int _lCullingResult)
{
    struct MAT_tdstTransformation_ stTempMatrix;

    MAT_fn_vCompose(&stTempMatrix, &((struct GLI_tdstCamera_*)((struct GLI_tdstSpecificAttributesFor3D_*)p_stVpt->p_vSpecificToXD)->p_stCam)->stMatrix, p_stMatrix);
    return GEO_lMainCullingSphere(p_stVpt, p_stSphereCenter, xRadius, &stTempMatrix, p_stMatrix, _lCullingResult);
}

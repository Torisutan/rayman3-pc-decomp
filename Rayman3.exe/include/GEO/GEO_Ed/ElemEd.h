#ifndef __GEO_GEO_ED_ELEMED_H__
#define __GEO_GEO_ED_ELEMED_H__

#include "acp_base.h"
#include "HDL.h"

struct ACP_tdst2DUVValues_;
struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GEO_tdstElementIndexedTriangles_ {
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xNbFaces;
    short xNbElementUV;
    short xNbUVStages;
    struct GEO_tdstTripledIndex_* d_stListOfFacesTripled;
    struct GEO_tdstTripledIndex_* d_stListOfFacesTripledIndexUV;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    struct GEO_tdstTripledIndex_* d_stListOfFacesEdges;
    struct GEO_tdstTripledIndex_* d_stListOfFacesAdjacent;
    short* d_stListOfIndexUsedByThisElement;
    short xNumberOfIndexsUsed;
    short xIndexOfParallelBox;
    unsigned int glDisplayList;
    int p_xSpecialValue;
    unsigned char bVisibleInPortal;
    unsigned int pVertexArrays[4];
};

struct GEO_tdstTripledIndex_ {
    short a3_xIndex[3];
};

struct GLI_tdstSpecificAttributesFor3D_ {
    struct GLI_tdstCamera_* p_stCam;
    float xNear;
};

int GEO_lMainCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stShereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, struct MAT_tdstTransformation_* p_stObjectMatrix, int _lCullingResult);
int GEO_lCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stSphereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, int _lCullingResult);
int GEO_lGetIndexedTriangleNbFaces(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement);
void GEO_vGetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3);
void GEO_vSetElementVisibleInPortalFlag(struct GEO_tdstGeometricObject_* hObject, short hElement, unsigned char bVisible);
void GEO_vSetIndexedUVOfFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xUV1, ACP_tdxIndex xUV2, ACP_tdxIndex xUV3);
void GEO_vSetUVOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfUV, struct ACP_tdst2DUVValues_* p_stUV);
void GEO_vSetVisualMaterialOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, struct GLI_tdstMaterial_* hVisualMaterial);

#endif

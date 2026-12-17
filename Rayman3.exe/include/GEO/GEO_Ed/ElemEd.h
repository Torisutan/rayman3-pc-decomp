#ifndef __GEO_GEO_ED_ELEMED_H__
#define __GEO_GEO_ED_ELEMED_H__

struct ACP_tdst2DUVValues_;
struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GEO_tdstTripledIndex_ {
    short a3_xIndex[3];
};

struct GLI_tdstSpecificAttributesFor3D_ {
    struct GLI_tdstCamera_* p_stCam;
    float xNear;
};

int GEO_lMainCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stShereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, struct MAT_tdstTransformation_* p_stObjectMatrix, int _lCullingResult);
int GEO_lCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stSphereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, int _lCullingResult);
int GEO_lGetIndexedTriangleNbFaces(struct GEO_tdstGeometricObject_* hObject, short hElement);
void GEO_vGetFaceOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, short xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3);
void GEO_vSetElementVisibleInPortalFlag(struct GEO_tdstGeometricObject_* hObject, short hElement, unsigned char bVisible);
void GEO_vSetIndexedUVOfFaceOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, short xIndexOfFace, short xUV1, short xUV2, short xUV3);
void GEO_vSetUVOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, short xIndexOfUV, struct ACP_tdst2DUVValues_* p_stUV);
void GEO_vSetVisualMaterialOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, struct GLI_tdstMaterial_* hVisualMaterial);

#endif

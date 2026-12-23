#ifndef __GEO_GEO_ED_ELEMED_H__
#define __GEO_GEO_ED_ELEMED_H__

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

int GEO_lMainCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stShereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, struct MAT_tdstTransformation_* p_stObjectMatrix, int _lCullingResult);
void GEO_vSetElementVisibleInPortalFlag(struct GEO_tdstGeometricObject_* hObject, short hElement, unsigned char bVisible);
void GEO_vSetVisualMaterialOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, struct GLI_tdstMaterial_* hVisualMaterial);

#endif

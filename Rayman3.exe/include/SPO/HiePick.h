#ifndef __SPO_HIEPICK_H__
#define __SPO_HIEPICK_H__

struct GMT_tdstCollideMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct MAT_tdstTransformation_* GEO_fn_hCreateMatrix(void);
unsigned char HIE_bDetectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj);
unsigned char HIE_bIntersectSegmentWithFirstSuperObject(struct MTH3D_tdstVector_* _p_stVertexA, struct MTH3D_tdstVector_* _p_stVectAB, struct HIE_tdstSuperObject_* hSprObj, struct MTH3D_tdstVector_* _p_stHit, struct MTH3D_tdstVector_* _p_stNormal, struct HIE_tdstSuperObject_** _p_hSprObjHit, struct GMT_tdstCollideMaterial_** _p_hColMat);
char HIE_cDetectObjectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj, char cTypeOfSearch, int* a_lHandleOnResult, short* p_NbOfObjectsFound);

#endif

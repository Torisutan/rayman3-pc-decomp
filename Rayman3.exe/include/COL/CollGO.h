#ifndef __COL_COLLGO_H__
#define __COL_COLLGO_H__

#include "MAT/matsprot.h"
#include "acp_base.h"
#include "COL/CsSphElt.h"

struct COL_tdstCollideObject_;
struct COL_tdstGVForCollision_;
struct MAT_tdstTransformation_;

struct COL_tdstBoundingSphere_ {
    struct MTH4D_tdstVector_ stCenterPoint;
    float xRadius;
};

extern struct COL_tdstGVForCollision_ COL_g_stGVForCol;

ACP_tdxBool COL_fn_bDetectCollisionStaticGeomObjWithStaticGeomObj(struct COL_tdstBoundingSphere_* _hDynamicGeometricObject, struct MAT_tdstTransformation_* _p_stDynamicGeometricObjectMatrix, void* _hStaticGeometricObject, struct MAT_tdstTransformation_* _p_stStaticGeometricObjectMatrix, ACP_tdxBool _bStaticGeomObjHasNoTransformationMatrix, ACP_tdxBool _bDynamicGeomObjHasZoomInsteadOfScale, ACP_tdxBool _bHasABoxBoundingVolume);
void COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(struct COL_tdstCollideObject_* _hGeometricObject1, struct MAT_tdstTransformation_* _p_stGeometricObjectStartMatrix1, struct MAT_tdstTransformation_* _p_stGeometricObjectEndMatrix1, struct COL_tdstCollideObject_* _hGeometricObject2, struct MAT_tdstTransformation_* _p_stGeometricObjectMatrix2, void* _p_vParameter1, short _sParameter2, ACP_tdxBool _bStaticGeomObjHasNoTransformationMatrix, ACP_tdxBool _bDynamicGeomObjHasZoomInsteadOfScale);
void COL_fn_vInitCollideStaticGeomObjWithStaticGeomObj(struct COL_tdstGVForCollision_* p_stGV);
float MAT_fn_xGetMaxScaleTest(struct MAT_tdstTransformation_* _hTransform);

#endif

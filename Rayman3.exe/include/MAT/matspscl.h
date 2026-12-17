#ifndef __MAT_MATSPSCL_H__
#define __MAT_MATSPSCL_H__

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

typedef struct { float xX; float xY; float xZ; float xW; } MAT_tdstVec4U_;

#define M_MAX(a, b) (((a) > (b)) ? (a) : (b))

void MAT_fn_vGetScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScaleVector);
void MAT_fn_vRemoveScale(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
void MAT_fn_vScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScale);
void MAT_fn_vSetIdentity(struct MAT_tdstTransformation_* _hTransform);
void MAT_fn_vSetScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScale);
void MAT_fn_vSetZoom(struct MAT_tdstTransformation_* _hTransform, float _xZoomFactor);
float MAT_fn_xGetMaxScaleNonOpt(struct MAT_tdstTransformation_* _hTransform);
float MAT_fn_xGetXScale(struct MAT_tdstTransformation_* _hTransform);
float MAT_fn_xGetYScale(struct MAT_tdstTransformation_* _hTransform);

#endif

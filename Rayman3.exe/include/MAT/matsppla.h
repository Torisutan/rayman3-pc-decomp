#ifndef __MAT_MATSPPLA_H__
#define __MAT_MATSPPLA_H__

struct MAT_tdstTransformation_;

void MAT_fn_vInitTransformationWithNormQuaternion(struct MAT_tdstTransformation_* _hTransform, float* _a_xQuaternion);
float MTH_fn_xSqrAddSqrAddSqrOpt2(float a, float b, float c);

#endif

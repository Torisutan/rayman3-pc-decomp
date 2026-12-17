#ifndef __MAT_MATUTILS_H__
#define __MAT_MATUTILS_H__

struct MAT_tdstTransformation_;
struct MTH4D_tdstMatrix_;

void MAT_fn_vNormQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW);
void MAT_fn_vQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW);
void MAT_fn_vZoom(struct MAT_tdstTransformation_* _hTransform, float _xZoomFactor);

#endif

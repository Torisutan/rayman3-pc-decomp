#ifndef __MAT_MATSP_H__
#define __MAT_MATSP_H__

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstMatrix_;
struct MTH4D_tdstVector_;

enum MAT_tdeTranformationType_ {
    MAT_eTransform_Uninitialized = 0,
    MAT_eTransform_Identity = 1,
    MAT_eTransform_Translation = 2,
    MAT_eTransform_Zoom = 3,
    MAT_eTransform_Scale = 4,
    MAT_eTransform_Rotation = 5,
    MAT_eTransform_RotationZoom = 6,
    MAT_eTransform_RotationScale = 7,
    MAT_eTransform_ComplexRotationScale = 8,
    MAT_eTransform_Undefined = 9,
};

#define MTH_ABS_IN_PLACE(_value) _value = (float)fabs((double)(_value));
#define MAT_COPY_VECTOR(_stDest, _stSource) (*(struct MAT_v4*)&(_stDest) = *(struct MAT_v4*)&(_stSource))

unsigned char MAT_fn_bAreEquivalent(struct MAT_tdstTransformation_* _hTransform1, struct MAT_tdstTransformation_* _hTransform2);
unsigned char MAT_fn_bAreEquivalentWithEps(struct MAT_tdstTransformation_* _hTransform1, struct MAT_tdstTransformation_* _hTransform2, float _xEps);
void MAT_fn_vApplyOnVector(struct MTH3D_tdstVector_* _p_stDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stSource);
void MAT_fn_vCompose(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB);
void MAT_fn_vComposeWithoutTranslation(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB);
void MAT_fn_vFastInvert(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
void MAT_fn_vInitTransformationAndType(struct MAT_tdstTransformation_* _hTransform, enum MAT_tdeTranformationType_ _eType, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK, struct MTH3D_tdstVector_* _p_stTranslation);
void MAT_fn_vInitTransformationWithNonDiagonalScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScale, float* _a_xQuaternion);
void MAT_fn_vInvert(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
void MAT_fn_vMulScaleTranspose(struct MTH4D_tdstMatrix_* _p_stDest, struct MTH4D_tdstMatrix_* _p_stSrc, struct MTH4D_tdstVector_* _p_stScale);
void MAT_fn_vRotateVector(struct MTH3D_tdstVector_* _p_stDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stSource);
void MAT_fn_vTranslate(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stTranslation);
void MTH4D_fn_vInvertRotationMatrix2(struct MTH4D_tdstMatrix_* _p_stDest, struct MTH4D_tdstMatrix_* _p_stSource);
void MTH4D_fn_vMulMatrixVertexWithoutBuffer(struct MTH4D_tdstVector_* _p_stResult,
                                            struct MTH4D_tdstMatrix_* _p_stMatrix,
                                            struct MTH4D_tdstVector_* _p_stVector);
void MTH4D_fn_vSetIdentityMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix);

#define MAT_M_bTransformHasScale(_hTransform) \
	((_hTransform)->eType == MAT_eTransform_Scale || (_hTransform)->eType == MAT_eTransform_Zoom || \
	 (_hTransform)->eType == MAT_eTransform_RotationScale || (_hTransform)->eType == MAT_eTransform_RotationZoom || \
	 (_hTransform)->eType == MAT_eTransform_ComplexRotationScale)

__inline float MTH_xMulSubMul(float _a, float _b, float _c, float _d)
{
    float _r;
    _r = _a * _b - _c * _d;
    return _r;
}

#endif

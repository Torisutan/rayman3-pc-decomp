#ifndef __MAT_MATSPROT_H__
#define __MAT_MATSPROT_H__

#include "MAT/matsp.h"

struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;

struct MTH4D_tdstVector_ {
    float xX;
    float xY;
    float xZ;
    float xW;
};

struct MTH4D_tdstMatrix_ {
    struct MTH4D_tdstVector_ stCol_0;
    struct MTH4D_tdstVector_ stCol_1;
    struct MTH4D_tdstVector_ stCol_2;
    struct MTH4D_tdstVector_ stCol_3;
};

struct MAT_tdstTransformation_ {
    enum MAT_tdeTranformationType_ eType;
    struct MTH4D_tdstMatrix_ stTransformMatrix;
    struct MTH4D_tdstVector_ stScaleVector;
};

float cosf(float x);
float sinf(float x);
void MTH4D_fn_vMulMatrixVectorWithoutBuffer(struct MTH4D_tdstVector_* _p_stResult, struct MTH4D_tdstMatrix_* _p_stMatrix, struct MTH4D_tdstVector_* _p_stVector);
void MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(struct MTH4D_tdstMatrix_* _p_stResult,
                                                       struct MTH4D_tdstMatrix_* _p_stA,
                                                       struct MTH4D_tdstMatrix_* _p_stB);
void* ISI_hComputeBlendRLI(void* hRLI1, void* hRLI2, short xNumISILOD, float xPercent);
unsigned char MAT_fn_bAreRotationEquivalent(struct MAT_tdstTransformation_* param0, struct MAT_tdstTransformation_* _hTransform2);
void MAT_fn_vGetRotationMatrix(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotationMatrix);
void MAT_fn_vGetRotationVectorBaseI(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecI);
void MAT_fn_vGetRotationVectorBaseJ(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecJ);
void MAT_fn_vGetRotationVectorBaseK(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecK);
void MAT_fn_vGetRotationVectors(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecI, struct MTH3D_tdstVector_* _p_stVecJ, struct MTH3D_tdstVector_* _p_stVecK);
void MAT_fn_vInvertRotation(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
void MAT_fn_vNormalize(struct MAT_tdstTransformation_* _hTransform);
void MAT_fn_vRotateAroundAxis(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stAxisVector, float _xAngle);
void MAT_fn_vRotateAroundAxisNoTranslation(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stAxisVector, float _xAngle);
void MAT_fn_vSetRotationMatrix(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotationMatrix);
void MAT_fn_vSetRotationVectors(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecI, struct MTH3D_tdstVector_* _p_stVecJ, struct MTH3D_tdstVector_* _p_stVecK);
void MAT_fn_vSetXRotation(struct MAT_tdstTransformation_* _hTransform, float _xXAngle);
void MAT_fn_vSetZRotation(struct MAT_tdstTransformation_* _hTransform, float _xXAngle);

#include "MTH/MTH3d.h"
#include "MTH/MTH_flt.h"

#define MAT_M_vSetTranslation(_hMatrix, _p_stTrans) \
    { \
        if (((volatile struct MAT_tdstTransformation_*)(_hMatrix))->eType == MAT_eTransform_Identity) \
            ((volatile struct MAT_tdstTransformation_*)(_hMatrix))->eType = MAT_eTransform_Translation; \
        *(int*)&((volatile struct MAT_tdstTransformation_*)(_hMatrix))->stTransformMatrix.stCol_3.xX = *(int*)&((struct MTH3D_tdstVector_*)(_p_stTrans))->xX; \
        *(int*)&((volatile struct MAT_tdstTransformation_*)(_hMatrix))->stTransformMatrix.stCol_3.xY = *(int*)&((struct MTH3D_tdstVector_*)(_p_stTrans))->xY; \
        *(int*)&((volatile struct MAT_tdstTransformation_*)(_hMatrix))->stTransformMatrix.stCol_3.xZ = *(int*)&((struct MTH3D_tdstVector_*)(_p_stTrans))->xZ; \
        ((volatile struct MAT_tdstTransformation_*)(_hMatrix))->stTransformMatrix.stCol_3.xW = 1.0f; \
    }

__inline void MTH4D_M_vMulMatrixVertexWithoutBufferASM(struct MTH3D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    __asm
    {
        mov edx,VectDest
        mov ebx,VectA
        mov eax,MatA
        fld  dword ptr [eax+48]
        fld  dword ptr [eax+52]
        fld  dword ptr [eax+56]
        fld  dword ptr [ebx]
        fmul dword ptr [eax]
        fld  dword ptr [ebx]
        fmul dword ptr [eax+4]
        fld  dword ptr [ebx]
        fmul dword ptr [eax+8]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+16]
        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+20]
        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+24]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+32]
        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+36]
        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+40]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fxch st(2)
        fstp dword ptr [edx]
        fstp dword ptr [edx+4]
        fstp dword ptr [edx+8]
    }
}

__inline void MTH4D_M_vMulMatrixVertex(struct MTH3D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    if (VectA == VectDest)
    {
        struct MTH3D_tdstVector_ Vtmp;

        MTH3D_M_vCopyVector(&Vtmp, VectA);
        MTH4D_M_vMulMatrixVertexWithoutBufferASM(VectDest, MatA, &Vtmp);
    }
    else
        MTH4D_M_vMulMatrixVertexWithoutBufferASM(VectDest, MatA, VectA);
}

__inline void MTH4D_M_vMulMatrixVectorWithoutBuffer(struct MTH3D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xX, VectA->xX), MTH_M_xMul(MatA->stCol_1.xX, VectA->xY), MTH_M_xMul(MatA->stCol_2.xX, VectA->xZ));
    VectDest->xY = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xY, VectA->xX), MTH_M_xMul(MatA->stCol_1.xY, VectA->xY), MTH_M_xMul(MatA->stCol_2.xY, VectA->xZ));
    VectDest->xZ = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xZ, VectA->xX), MTH_M_xMul(MatA->stCol_1.xZ, VectA->xY), MTH_M_xMul(MatA->stCol_2.xZ, VectA->xZ));
}

__inline void MTH4D_M_vMulMatrixVector(struct MTH3D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    if (VectA == VectDest)
    {
        struct MTH3D_tdstVector_ Vtmp;

        MTH3D_M_vCopyVector(&Vtmp, VectA);
        MTH4D_M_vMulMatrixVectorWithoutBuffer(VectDest, MatA, &Vtmp);
    }
    else
        MTH4D_M_vMulMatrixVectorWithoutBuffer(VectDest, MatA, VectA);
}

#endif

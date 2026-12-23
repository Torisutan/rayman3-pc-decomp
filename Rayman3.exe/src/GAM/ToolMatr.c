#include "GAM.h"

#include "MTH.h"

#define CAM_C_xAngleEpsilon  ((MTH_tdxReal)1.0e-4f)
void POS_fn_vMulMatrixMatrix ( struct MAT_tdstTransformation_* _hDest , struct MAT_tdstTransformation_* _hA , struct MAT_tdstTransformation_* _hB ) ;
void POS_fn_vSetIdentityMatrix ( struct MAT_tdstTransformation_* _hMatrix );
void POS_fn_vSetRotationMatrix ( struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stI , struct MTH3D_tdstVector_ *_p_stJ , struct MTH3D_tdstVector_ *_p_stK );

void fn_vTurnMatrixX(struct MAT_tdstTransformation_ *_p_stMatrix, MTH_tdxReal _xAngle)
{
    struct MAT_tdstTransformation_ TmpMatrix;
    struct MTH3D_tdstVector_ I, J, K;
    MTH_tdxReal xCos, xSin;

    POS_fn_vSetIdentityMatrix(&TmpMatrix);
    xCos = MTH_M_xCos(_xAngle);
    xSin = MTH_M_xSin(_xAngle);
    if (MTH_M_bIsNullWithEpsilon(xCos, CAM_C_xAngleEpsilon))
        xCos = MTH_C_ZERO;
    if (MTH_M_bIsNullWithEpsilon(xSin, CAM_C_xAngleEpsilon))
        xSin = MTH_C_ZERO;
    MTH3D_M_vSetBaseIVector(&I);
    MTH3D_M_vSetVectorElements(&J, MTH_C_ZERO, xCos, xSin);
    MTH3D_M_vSetVectorElements(&K, MTH_C_ZERO, MTH_M_xNeg(xSin), xCos);
    POS_fn_vSetRotationMatrix(&TmpMatrix, &I, &J, &K);
    POS_fn_vMulMatrixMatrix(_p_stMatrix, _p_stMatrix, &TmpMatrix);
}

void fn_vTurnMatrixY(struct MAT_tdstTransformation_ *_p_stMatrix, MTH_tdxReal _xAngle)
{
    struct MAT_tdstTransformation_ TmpMatrix;
    struct MTH3D_tdstVector_ I, J, K;
    MTH_tdxReal xCos, xSin;

    POS_fn_vSetIdentityMatrix(&TmpMatrix);
    xCos = MTH_M_xCos(_xAngle);
    xSin = MTH_M_xSin(_xAngle);
    if (MTH_M_bIsNullWithEpsilon(xCos, CAM_C_xAngleEpsilon))
        xCos = MTH_C_ZERO;
    if (MTH_M_bIsNullWithEpsilon(xSin, CAM_C_xAngleEpsilon))
        xSin = MTH_C_ZERO;
    MTH3D_M_vSetVectorElements(&I, xCos, MTH_C_ZERO, MTH_M_xNeg(xSin));
    MTH3D_M_vSetBaseJVector(&J);
    MTH3D_M_vSetVectorElements(&K, xSin, MTH_C_ZERO, xCos);
    POS_fn_vSetRotationMatrix(&TmpMatrix, &I, &J, &K);
    POS_fn_vMulMatrixMatrix(_p_stMatrix, _p_stMatrix, &TmpMatrix);
}

void fn_vTurnMatrixZ(struct MAT_tdstTransformation_ *_p_stMatrix, MTH_tdxReal _xAngle)
{
    struct MAT_tdstTransformation_ TmpMatrix;
    struct MTH3D_tdstVector_ I, J, K;
    MTH_tdxReal xCos, xSin;

    POS_fn_vSetIdentityMatrix(&TmpMatrix);
    xCos = MTH_M_xCos(_xAngle);
    xSin = MTH_M_xSin(_xAngle);
    if (MTH_M_bIsNullWithEpsilon(xCos, CAM_C_xAngleEpsilon))
        xCos = MTH_C_ZERO;
    if (MTH_M_bIsNullWithEpsilon(xSin, CAM_C_xAngleEpsilon))
        xSin = MTH_C_ZERO;
    MTH3D_M_vSetVectorElements(&I, xCos, xSin, MTH_C_ZERO);
    MTH3D_M_vSetVectorElements(&J, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO);
    MTH3D_M_vSetBaseKVector(&K);
    POS_fn_vSetRotationMatrix(&TmpMatrix, &I, &J, &K);
    POS_fn_vMulMatrixMatrix(_p_stMatrix, _p_stMatrix, &TmpMatrix);
}

#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "PLD.h"
#include "SPO.h"

__inline void MEC_vCopyVectorWords(struct MTH3D_tdstVector_* _p_stDst, struct MTH3D_tdstVector_* _p_stSrc)
{
    ((int*)_p_stDst)[0] = ((int*)_p_stSrc)[0];
    ((int*)_p_stDst)[1] = ((int*)_p_stSrc)[1];
    ((int*)_p_stDst)[2] = ((int*)_p_stSrc)[2];
}

__inline float MTH3D_M_xDotProductVector(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float _xAX, _xAY, _xAZ, _xBX, _xBY, _xBZ, _xResult;

    _xBX = _p_stB->xX; _xBY = _p_stB->xY; _xBZ = _p_stB->xZ;
    _xAX = _p_stA->xX; _xAY = _p_stA->xY; _xAZ = _p_stA->xZ;
    _xResult = _xAX * _xBX + _xAY * _xBY + _xAZ * _xBZ;
    return _xResult;
}

#define MEC_M_vCrossWithoutBuffer(_d, _a, _b)                                 \
    {                                                                          \
        (_d)->xX = MEC_M_xCrossComponent((_a)->xY, (_b)->xZ, (_a)->xZ, (_b)->xY); \
        (_d)->xY = MEC_M_xCrossComponent((_a)->xZ, (_b)->xX, (_a)->xX, (_b)->xZ); \
        (_d)->xZ = MEC_M_xCrossComponent((_a)->xX, (_b)->xY, (_a)->xY, (_b)->xX); \
    }

__inline void MEC_vCopyCol3ToVector(struct MTH3D_tdstVector_* _p_stDst, struct MTH4D_tdstVector_* _p_stSrc)
{
    *(int*)&_p_stDst->xX = *(int*)&_p_stSrc->xX;
    *(int*)&_p_stDst->xY = *(int*)&_p_stSrc->xY;
    *(int*)&_p_stDst->xZ = *(int*)&_p_stSrc->xZ;
}

__inline void MEC_vCopyVectorToCol3(struct MTH4D_tdstVector_* _p_stDst, struct MTH3D_tdstVector_* _p_stSrc)
{
    *(int*)&_p_stDst->xX = *(int*)&_p_stSrc->xX;
    *(int*)&_p_stDst->xY = *(int*)&_p_stSrc->xY;
    *(int*)&_p_stDst->xZ = *(int*)&_p_stSrc->xZ;
}

__inline void MEC_vSetTranslation(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_hMatrix->eType == MAT_eTransform_Identity)
        _hMatrix->eType = MAT_eTransform_Translation;
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xX = ((int*)_p_stVector)[0];
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xY = ((int*)_p_stVector)[1];
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xZ = ((int*)_p_stVector)[2];
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

void MEC_vImposeRotationVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stX, struct MTH3D_tdstVector_* p_stY, struct MTH3D_tdstVector_* p_stZ)
{
    unsigned int ulFlags;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xX = p_stX->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xY = p_stX->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xZ = p_stX->xZ; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xX = p_stY->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xY = p_stY->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xZ = p_stY->xZ; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xX = p_stZ->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xY = p_stZ->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xZ = p_stZ->xZ;
        ulFlags = p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x20000000; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
    }
}

void MEC_vImposeRelativeRotation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstMatrix_* p_stRotationMatrix)
{
    struct MAT_tdstTransformation_ stTmp;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_fn_vInitTransformationAndType(&stTmp, MAT_eTransform_Rotation, &p_stRotationMatrix->stCol_0, &p_stRotationMatrix->stCol_1, &p_stRotationMatrix->stCol_2, NULL);
        MAT_fn_vCompose(hCurrentMatrix, hCurrentMatrix, &stTmp);
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) { MEC_fn_vCancelTilt(p_stDynamic); }
    }
}

void MEC_vInitTranslation(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MTH3D_tdstVector_* p_stVector)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;
    struct MAT_tdstTransformation_* hAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_* hPrevPreviousMatrix;

    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)
    {
        MEC_vSetTranslation(hSupObj->hGlobalMatrix, p_stVector);
    }
    else
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        hPreviousMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
        hPrevPreviousMatrix = hSupObj->hGlobalMatrix;
        MEC_vSetTranslation(hCurrentMatrix, p_stVector);
        MEC_vSetTranslation(hPreviousMatrix, p_stVector);
        *hPrevPreviousMatrix = *hCurrentMatrix;
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0)
        {
            hAbsolutePreviousMatrix = &p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            hPreviousMatrix = &p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MEC_vSetTranslation(hAbsolutePreviousMatrix, p_stVector);
            MEC_vSetTranslation(hPreviousMatrix, p_stVector);
        }
    }
    HIE_fn_vComputeNewRelativeMatrix(hSupObj);
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xX = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xY = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xZ = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 2) ? 1 : 0)
    {
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xX = 0.0f;
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xY = 0.0f;
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xZ = 0.0f;
    }
}

int DNM_fn_eIdentityCardGetType(void* _hCurrent)
{
    return ((struct DNM_stDynamicsBaseBlock*)_hCurrent)->m_lObjectType;
}

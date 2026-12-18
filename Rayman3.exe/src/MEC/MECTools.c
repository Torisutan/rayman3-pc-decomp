#include <stddef.h>
#include <stdio.h>
#include "MAT.h"
#include "AI.h"
#include "MTH.h"
#include "COL.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MMG.h"
#include "ago.h"

__inline unsigned char MEC_fn_bHasIdentityCardOfType1(struct DNM_stDynamics* p_stDynamic)
{
    return (p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard != 0) && (DNM_fn_eIdentityCardGetType((void*)p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard) == 1);
}

__inline unsigned char MTH3D_M_bIsNullVector(struct MTH3D_tdstVector_* p_stVector)
{
    return (MTH_xAbs(p_stVector->xX) < 0.001f) && (MTH_xAbs(p_stVector->xY) < 0.001f) && (MTH_xAbs(p_stVector->xZ) < 0.001f);
}

__inline unsigned char MEC_fn_bIn(float x, float b) { unsigned char r; if (x > -b && x < b) r = 1; else r = 0; return r; }

__inline unsigned char MEC_fn_bMaterialHasType4(struct GMT_tdstGameMaterial_* hMaterial)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & 0x10) == 0x10);
}

__inline float MTH_M_xTruncate(float _xValue)
{
    long _lResult;
    float _xResult;
    _lResult = (long)(_xValue);
    return _xResult;
}

__inline float MTH_M_xLastLongToReal(void) { float _xResult; ; return _xResult; }

__inline struct HIE_tdstSuperObject_* MEC_fn_hFA(struct HIE_tdstSuperObject_* h)
{
    if (h->ulTypeOfLinkedObject != 2)
    {
        do {
            h = h->hFatherDyn;
            if (h == NULL) return h;
        } while (h->ulTypeOfLinkedObject != 2);
    }
    return h;
}

unsigned char MEC_fn_bGroundNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal)
{

    if (p_stDynamic->m_tdstDynamicsBaseBlock.m_xCosSlope <= p_stNormal->xZ)
        return 1;
    else
        return 0;
}

unsigned char MEC_fn_bCeilObstacle(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle)
{

    if (p_stObstacle->m_stNorm.xZ < MEC_fn_xWallLimit(p_stDynamic))
        return 1;
    else
        return 0;
}

int MEC_fn_bDynamicsNeedCollide(struct DNM_stDynamics* p_stDynamic)
{
    return !MAT_fn_bAreEquivalent(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix);
}

float MEC_fn_xGetSlide(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle)
{
    float xSlide;

    if (p_stObstacle == NULL)
        return 0.0f;

    xSlide = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x80) ? 1 : 0)
        xSlide = p_stDynamic->m_tdstDynamicsBaseBlock.m_xSlide;
    return xSlide;
}

float MEC_fn_xGetRebound(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle)
{
    float xRebound;

    if (p_stObstacle == NULL)
        return 0.0f;

    xRebound = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x80) ? 1 : 0)
        xRebound = p_stDynamic->m_tdstDynamicsBaseBlock.m_xRebound;
    return xRebound;
}

void MEC_fn_vInitMatrix(struct DNM_stDynamics* p_stDynamic)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;

    hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
    hPreviousMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4) ? 1 : 0)
    {
        p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix = *hPreviousMatrix;
        p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix = *hCurrentMatrix;
    }
    *hPreviousMatrix = *hCurrentMatrix;
}

void MEC_fn_vCorrectMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hMatrix)
{
    MAT_fn_vNormalize(hMatrix);
    MAT_fn_vSetScale(hMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stScale);
}

void MEC_fn_vTranslateMatrixOff(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stMatrixTranslation)
{
    MAT_fn_vTranslate(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, p_stMatrixTranslation);
}

void MEC_fn_vAdjustScaleVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector)
{
    p_stVector->xX *= *(float*)((char*)p_stDynamic + 0x48);
    p_stVector->xY *= *(float*)((char*)p_stDynamic + 0x4C);
    p_stVector->xZ *= *(float*)((char*)p_stDynamic + 0x50);
}

float MEC_fn_vRoundReal(float xReal, float xEpsilon)
{
    long lValue;
    float xValue;

    xValue = xReal / xEpsilon;
    lValue = (long)xValue;
    xReal = (float)lValue;
    return xReal * xEpsilon;
}

struct HIE_tdstSuperObject_* MEC_fn_hGetFatherActor(struct HIE_tdstSuperObject_* hSupObj)
{
    struct HIE_tdstSuperObject_* hActor;

    for (hActor = hSupObj; hActor->ulTypeOfLinkedObject != 2; )
    {
        hActor = hActor->hFatherDyn;
        if (hActor == NULL)
            return hActor;
    }
    return hActor;
}

void MEC_fn_vSetInitialFrameTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector)
{
    MAT_fn_vTranslate(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, p_stVector);
}

void MEC_fn_vUpdatePlatform(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MAT_tdstTransformation_* hPreviousReferenceMatrix, struct MAT_tdstTransformation_* hInvPreviousReferenceMatrix)
{
    void* hIdCard;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct HIE_tdstSuperObject_* hChild;
    struct DNM_stDynamics* p_stChildDynamic;

    hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
    for (hChild = hSupObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (hChild->ulTypeOfLinkedObject == 2)
        {
            p_stChildDynamic = fn_p_stDynamGetDynamicsSO(hChild);
            if (p_stChildDynamic != NULL)
            {
                hIdCard = (void*)p_stChildDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard;
                if ((hIdCard != NULL) && (DNM_fn_eIdentityCardGetType(hIdCard) == 1))
                    MEC_fn_vDynamicComputeAbsoluteMatrix(p_stChildDynamic, hChild, hPreviousReferenceMatrix, hInvPreviousReferenceMatrix, hCurrentMatrix);
            }
        }
    }
}

unsigned char MEC_fn_bMainActor(struct HIE_tdstSuperObject_* hSupObj)
{

    return (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_RAYMAN_CUSTOM_BIT) == C_ulDNM_RAYMAN_CUSTOM_BIT;
}

#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "SPO.h"

__inline void MAT_M_vCopyMatrix(struct MAT_tdstTransformation_* _hDst, struct MAT_tdstTransformation_* _hSrc)
{
    *_hDst = *_hSrc;
}

void GAM_fn_vAddMovedOneToTable(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove)
{
    if (GAM_g_ucNbMovedOnes < 150) {
        GAM_a_hSolTableOfMovedOnesInTrame[GAM_g_ucNbMovedOnes] = (int)_hSpo;
        MTH3D_M_vCopyVector(&GAM_a_stSolTableOfMoves[GAM_g_ucNbMovedOnes], _p_stMove);
        GAM_g_ucNbMovedOnes++;
    }
}

unsigned char GAM_fn_bIsMovedOne(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove)
{
    unsigned char i;
    for (i = 0; i < GAM_g_ucNbMovedOnes; i++) {
        if ((int)_hSpo == GAM_a_hSolTableOfMovedOnesInTrame[i]) {
            MTH3D_M_vCopyVector(_p_stMove, &GAM_a_stSolTableOfMoves[i]);
            return 1;
        }
    }
    return 0;
}

void GAM_fn_vReAllocSOL(struct tdstSuperObjectLinks_* _hSOL, unsigned int Increment)
{
    unsigned int* p_ulNbLinkedObjects;
    void** NewLinkedObj;
    enum tdeSOL_ObjType_* eTypeOfNewLinkedObj;
    enum tdeSOL_ObjPersistence_* ePersistenceOfNewLinkedObj;
    struct MAT_tdstTransformation_* POS_NewInitOfLinkedObj;
    unsigned int ul;
    unsigned int* p_ulNbLinksAllocated;
    p_ulNbLinkedObjects = &_hSOL->ulNbLinkedObjects;
    p_ulNbLinksAllocated = &_hSOL->ulNbLinksAllocated;
    NewLinkedObj = (void**)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(void*), 0);
    eTypeOfNewLinkedObj = (enum tdeSOL_ObjType_*)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(enum tdeSOL_ObjType_), 0);
    ePersistenceOfNewLinkedObj = (enum tdeSOL_ObjPersistence_*)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(enum tdeSOL_ObjPersistence_), 0);
    POS_NewInitOfLinkedObj = (struct MAT_tdstTransformation_*)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(struct MAT_tdstTransformation_), 0);
    for (ul = 0; ul < *p_ulNbLinkedObjects; ul++) {
        NewLinkedObj[ul] = ((void**)_hSOL->LinkedObj)[ul];
        eTypeOfNewLinkedObj[ul] = _hSOL->eTypeOfLinkedObj[ul];
        ePersistenceOfNewLinkedObj[ul] = _hSOL->ePersistenceOfLinkedObj[ul];
        POS_NewInitOfLinkedObj[ul] = _hSOL->POS_InitOfLinkedObj[ul];
    }
    HMU_fn_vFree((void**)&_hSOL->LinkedObj, 0);
    HMU_fn_vFree((void**)&_hSOL->eTypeOfLinkedObj, 0);
    HMU_fn_vFree((void**)&_hSOL->ePersistenceOfLinkedObj, 0);
    HMU_fn_vFree((void**)&_hSOL->POS_InitOfLinkedObj, 0);
    _hSOL->LinkedObj = (int)NewLinkedObj;
    _hSOL->eTypeOfLinkedObj = eTypeOfNewLinkedObj;
    _hSOL->ePersistenceOfLinkedObj = ePersistenceOfNewLinkedObj;
    _hSOL->POS_InitOfLinkedObj = POS_NewInitOfLinkedObj;
    *p_ulNbLinkedObjects += Increment;
    *p_ulNbLinksAllocated += Increment;
}

unsigned int GAM_AlreadyReferencedInSOLinks(struct tdstSuperObjectLinks_* _hSOL, void* _pLinkedObj)
{
    unsigned int ul;
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++) {
        if (((void**)_hSOL->LinkedObj)[ul] == _pLinkedObj)
            return ul + 1;
    }
    return 0;
}

void GAM_fn_vDeleteObjetFromSOLinks(struct tdstSuperObjectLinks_* _hSOL, unsigned int ulPos)
{
    unsigned int ul;
    unsigned int* p_ulNbLinkedObjects;
    p_ulNbLinkedObjects = &_hSOL->ulNbLinkedObjects;
    if (ulPos) {
        for (ul = ulPos; ul < *p_ulNbLinkedObjects; ul++) {
            ((void**)_hSOL->LinkedObj)[ul - 1] = ((void**)_hSOL->LinkedObj)[ul];
            _hSOL->eTypeOfLinkedObj[ul - 1] = _hSOL->eTypeOfLinkedObj[ul];
            _hSOL->ePersistenceOfLinkedObj[ul - 1] = _hSOL->ePersistenceOfLinkedObj[ul];
            MAT_M_vCopyMatrix(&_hSOL->POS_InitOfLinkedObj[ul - 1], &_hSOL->POS_InitOfLinkedObj[ul]);
        }
        (*p_ulNbLinkedObjects)--;
    }
}

struct tdstSuperObjectLinks_* SOL_SearchSOLFromSPO(struct HIE_tdstSuperObject_* _hSPO)
{
    struct tdstSuperObjectLinks_* hSOL;
    unsigned int i;
    for (i = 0; i < g_stEngineStructure.ulNumberOfSOLLoaded; i++) {
        hSOL = g_stEngineStructure.p_hSOL[i];
        if (hSOL->h_SPORef == _hSPO)
            return hSOL;
    }
    return NULL;
}

int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void** _p_a_TreatedObjects, void* hObject)
{
    int n_obj;
    int bAlreadyDone;
    bAlreadyDone = 0;
    for (n_obj = 0; !bAlreadyDone && n_obj < _iNbOfTreatedObjects; n_obj++) {
        if (hObject == _p_a_TreatedObjects[n_obj]) {
            bAlreadyDone = 1;
        }
    }
    return bAlreadyDone;
}

void fn_v_SetOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MAT_tdstTransformation_* p_stMatrix = _hLinkedSpo->hGlobalMatrix;
    if (p_stMatrix->eType == MAT_eTransform_Identity)
        p_stMatrix->eType = MAT_eTransform_Translation;
    p_stMatrix->stTransformMatrix.stCol_3.xX = _p_stTranslation->xX;
    p_stMatrix->stTransformMatrix.stCol_3.xY = _p_stTranslation->xY;
    p_stMatrix->stTransformMatrix.stCol_3.xZ = _p_stTranslation->xZ;
    p_stMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_SetRotationMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct HIE_tdstSuperObject_* _p_stSpo, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    if (!((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)) {
        MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, _p_stI, _p_stJ, _p_stK);
        MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix, _p_stI, _p_stJ, _p_stK);
        if ((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) {
            MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix, _p_stI, _p_stJ, _p_stK);
            MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix, _p_stI, _p_stJ, _p_stK);
        }
    }
}

void fn_v_RotateOneSpoLinkedToOneSPO(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MAT_tdstTransformation_* p_Transformation)
{
    struct MAT_tdstTransformation_* pGlobal = _hLinkedSpo->hGlobalMatrix;
    MAT_fn_vCompose(pGlobal, p_Transformation, pGlobal);
    MAT_fn_vNormalize(pGlobal);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_TranslateMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct MTH3D_tdstVector_* _p_stVector)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;
    struct MAT_tdstTransformation_* hAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_* hPrevPreviousMatrix;
    struct MTH3D_tdstVector_ tmpVector;

    if (!((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)) {
        hCurrentMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_M_vGetTranslation(hCurrentMatrix, &tmpVector);
        MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
        MAT_M_vSetTranslation(hCurrentMatrix, &tmpVector);

        hPreviousMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
        MAT_M_vGetTranslation(hPreviousMatrix, &tmpVector);
        MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
        MAT_M_vSetTranslation(hPreviousMatrix, &tmpVector);

        if ((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) {
            hAbsolutePreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            MAT_M_vGetTranslation(hAbsolutePreviousMatrix, &tmpVector);
            MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
            MAT_M_vSetTranslation(hAbsolutePreviousMatrix, &tmpVector);

            hPrevPreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MAT_M_vGetTranslation(hPrevPreviousMatrix, &tmpVector);
            MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
            MAT_M_vSetTranslation(hPrevPreviousMatrix, &tmpVector);
        }
    }
}

void fn_v_RotateMechanicsLinkedToOneSPO(struct DNM_stDynamics* _p_stDynamic, struct MAT_tdstTransformation_* _p_Transformation)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_* hPrevPreviousMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;
    if (!((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)) {
        hCurrentMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_fn_vCompose(hCurrentMatrix, _p_Transformation, hCurrentMatrix);
        MAT_fn_vNormalize(hCurrentMatrix);
        hPreviousMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;

        if (1) {
        MAT_fn_vCompose(hPreviousMatrix, _p_Transformation, hPreviousMatrix);
        MAT_fn_vNormalize(hPreviousMatrix);
        hAbsolutePreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
        }
        if ((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) {
            hAbsolutePreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            MAT_fn_vCompose(hAbsolutePreviousMatrix, _p_Transformation, hAbsolutePreviousMatrix);
            MAT_fn_vNormalize(hAbsolutePreviousMatrix);
            hPrevPreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MAT_fn_vCompose(hPrevPreviousMatrix, _p_Transformation, hPrevPreviousMatrix);
            MAT_fn_vNormalize(hPrevPreviousMatrix);
        }
    }
}

void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL)
{
    fn_vReinitSOLTranslation(_hSOL);
    fn_vReinitSOLRotation(_hSOL);
}

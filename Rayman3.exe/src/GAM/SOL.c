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

void FUN_00469b20(struct DNM_stDynamics* _p_stDynamic, struct HIE_tdstSuperObject_* _p_stSpo, struct MTH3D_tdstVector_* _p_stTranslation);
void fn_v_TranslateMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct MTH3D_tdstVector_* _p_stVector);

void FUN_00469b20(struct DNM_stDynamics* _p_stDynamic, struct HIE_tdstSuperObject_* _p_stSpo, struct MTH3D_tdstVector_* _p_stTranslation);
typedef struct tdstDynam_* MS_tdxHandleToDynam;
static __inline
void POS_fn_vSetTranslationVectorInlined( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector((struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3, _p_stTrs);
	_hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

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

void GAM_fn_vAddObjetToSOLinks(struct tdstSuperObjectLinks_* _hSOL, void* _pLinkedObj, enum tdeSOL_ObjType_ _eType, struct MAT_tdstTransformation_* p_MatrixInit, enum tdeSOL_ObjPersistence_ _ePersistence)
{
    unsigned int* p_ulNbLinkedObjects;

    p_ulNbLinkedObjects = &_hSOL->ulNbLinkedObjects;
    if (GAM_AlreadyReferencedInSOLinks(_hSOL, _pLinkedObj))
        return;

    switch (_ePersistence)
    {
    case eSOL_Persistent:
        GAM_fn_vReAllocSOL(_hSOL, 1);
        break;
    case eSOL_NonPersistent:
        if (_hSOL->ulNbLinkedObjects < _hSOL->ulNbLinksAllocated) {
            (*p_ulNbLinkedObjects)++;
            break;
        }
        return;
    default:
        return;
    }
    ((void**)_hSOL->LinkedObj)[*p_ulNbLinkedObjects - 1] = _pLinkedObj;
    _hSOL->eTypeOfLinkedObj[*p_ulNbLinkedObjects - 1] = _eType;
    _hSOL->ePersistenceOfLinkedObj[*p_ulNbLinkedObjects - 1] = _ePersistence;
    _hSOL->POS_InitOfLinkedObj[*p_ulNbLinkedObjects - 1] = *p_MatrixInit;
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

void FUN_00469ab0(struct WP_tdstWayPoint_* _hWP, struct MTH3D_tdstVector_* _p_stPosition)
{
    if (_hWP->m_hSuperObject)
    {
        struct MAT_tdstTransformation_ stInverse;
        struct MTH3D_tdstVector_ stLocal;

        MAT_fn_vInvert(&stInverse, _hWP->m_hSuperObject->hGlobalMatrix);
        MAT_fn_vApplyOnVertex(&stLocal, &stInverse, _p_stPosition);
        _hWP->m_stVertex = stLocal;
    }
    else
        _hWP->m_stVertex = *_p_stPosition;
}

void FUN_00469b20(struct DNM_stDynamics* _p_stDynamic, struct HIE_tdstSuperObject_* _p_stSpo, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stTranslation;

    MTH3D_M_vCopyVector(&stTranslation, (struct MTH3D_tdstVector_ *)&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stTranslation, _p_stTranslation, &stTranslation);
    fn_v_TranslateMechanicsImmediateTeleportation(_p_stDynamic, &stTranslation);
}

void FUN_00469b90(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct DNM_stDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    POS_fn_vSetTranslationVectorInlined(_hPerso->hGlobalMatrix, _p_stTranslation);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    FUN_00469b20(p_stDynamics, _hPerso, _p_stTranslation);
}

void FUN_00469bf0(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    POS_fn_vSetTranslationVectorInlined(_hPerso->hGlobalMatrix, _p_stTranslation);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void FUN_00469c30(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        FUN_00469b90(_hPerso, _p_stTranslation);
    else
        FUN_00469bf0(_hPerso, _p_stTranslation);
}

void FUN_00469c50(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    MAT_fn_vSetRotationVectors(_hSpo->hLocalMatrix, _p_stI, _p_stJ, _p_stK);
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

void FUN_00469cd0(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    struct DNM_stDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    MAT_fn_vSetRotationVectors(_hPerso->hGlobalMatrix, _p_stI, _p_stJ, _p_stK);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_SetRotationMechanicsImmediateTeleportation(p_stDynamics, _hPerso, _p_stI, _p_stJ, _p_stK);
}

void FUN_00469d20(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    MAT_fn_vSetRotationVectors(_hPerso->hGlobalMatrix, _p_stI, _p_stJ, _p_stK);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void fn_v_SetRotationOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        FUN_00469cd0(_hPerso, _p_stI, _p_stJ, _p_stK);
    else
        FUN_00469d20(_hPerso, _p_stI, _p_stJ, _p_stK);
}

void fn_v_TranslateOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;
    struct MTH3D_tdstVector_ *p_stTrans;

    p_stTrans = (struct MTH3D_tdstVector_ *)&_hLinkedSpo->hGlobalMatrix->stTransformMatrix.stCol_3;
    stV1.xX = p_stTrans->xX;
    stV1.xY = p_stTrans->xY;
    stV1.xZ = p_stTrans->xZ;
    MTH3D_M_vAddVector(&stV2, &stV1, _p_stTranslation);
    fn_v_SetOneSpoImmediateTeleportation(_hLinkedSpo, &stV2);
}

void fn_v_TranslateOneWaypointImmediateTeleportation(struct WP_tdstWayPoint_* _hWP, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;

    WP_fnv_WayPoint_ComputeLocation(_hWP, &stV1);
    MTH3D_M_vAddVector(&stV2, &stV1, _p_stTranslation);
    FUN_00469ab0(_hWP, &stV2);
}

void fn_v_RotateOneWayPointLinkedToOneSPO(struct WP_tdstWayPoint_* _hWP, struct MAT_tdstTransformation_* p_Transformation)
{
    struct MAT_tdstTransformation_ stTemp;
    struct MTH3D_tdstVector_ stV1;

    WP_fnv_WayPoint_ComputeLocation(_hWP, &stV1);
    MAT_fn_vSetIdentity(&stTemp);
    POS_fn_vSetTranslationVectorInlined(&stTemp, &stV1);
    MAT_fn_vCompose(&stTemp, p_Transformation, &stTemp);
    stV1 = *(struct MTH3D_tdstVector_ *)&stTemp.stTransformMatrix.stCol_3;
    if (_hWP->m_hSuperObject)
    {
        struct MAT_tdstTransformation_ stInverse;

        MAT_fn_vInvert(&stInverse, _hWP->m_hSuperObject->hGlobalMatrix);
        MAT_fn_vApplyOnVertex(&stV1, &stInverse, &stV1);
        _hWP->m_stVertex = stV1;
    }
    else
        _hWP->m_stVertex = stV1;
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

void fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct DNM_stDynamics* p_stDynamics;
    struct MTH3D_tdstVector_ stCoordinatesBefore;
    struct MTH3D_tdstVector_ stCoordinatesAfter;
    struct MAT_tdstTransformation_* pGlobal;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    pGlobal = _hPerso->hGlobalMatrix;
    MTH3D_M_vCopyVector(&stCoordinatesBefore, (struct MTH3D_tdstVector_ *)&pGlobal->stTransformMatrix.stCol_3);
    MTH3D_M_vAddVector(&stCoordinatesAfter, &stCoordinatesBefore, _p_stTranslation);
    POS_fn_vSetTranslationVectorInlined(pGlobal, &stCoordinatesAfter);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_TranslateMechanicsImmediateTeleportation(p_stDynamics, _p_stTranslation);
}

void FUN_0046a2c0(struct HIE_tdstSuperObject_* _hPerso, struct MAT_tdstTransformation_* _p_Transformation)
{
    struct DNM_stDynamics* p_stDynamics;
    struct MAT_tdstTransformation_* pGlobal;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    pGlobal = _hPerso->hGlobalMatrix;
    MAT_fn_vCompose(pGlobal, _p_Transformation, pGlobal);
    MAT_fn_vNormalize(pGlobal);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_RotateMechanicsLinkedToOneSPO(p_stDynamics, _p_Transformation);
}

void FUN_0046a310(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stCoordinatesBefore;
    struct MTH3D_tdstVector_ stCoordinatesAfter;
    struct MAT_tdstTransformation_* pGlobal;

    pGlobal = _hPerso->hGlobalMatrix;
    MTH3D_M_vCopyVector(&stCoordinatesBefore, (struct MTH3D_tdstVector_ *)&pGlobal->stTransformMatrix.stCol_3);
    MTH3D_M_vAddVector(&stCoordinatesAfter, &stCoordinatesBefore, _p_stTranslation);
    POS_fn_vSetTranslationVectorInlined(pGlobal, &stCoordinatesAfter);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void fn_v_RotateOneSpoLinkedToOneSPO(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MAT_tdstTransformation_* p_Transformation)
{
    struct MAT_tdstTransformation_* pGlobal = _hLinkedSpo->hGlobalMatrix;
    MAT_fn_vCompose(pGlobal, p_Transformation, pGlobal);
    MAT_fn_vNormalize(pGlobal);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_TranslateOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(_hPerso, _p_stTranslation);
    else
        FUN_0046a310(_hPerso, _p_stTranslation);
}

void fn_v_RotateOneCharacterLinkedToOneSPO(struct HIE_tdstSuperObject_* _hPerso, struct MAT_tdstTransformation_* _p_Transformation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        FUN_0046a2c0(_hPerso, _p_Transformation);
    else
        fn_v_RotateOneSpoLinkedToOneSPO(_hPerso, _p_Transformation);
}

void fn_v_TranslateSOL(struct tdstSuperObjectLinks_* _hSOL, struct MTH3D_tdstVector_* _p_stTranslation)
{
    unsigned long ul;
    struct HIE_tdstSuperObject_* hCharacter;

    fn_v_TranslateOneSpoImmediateTeleportation(_hSOL->h_SPORef, _p_stTranslation);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            fn_v_TranslateOneSpoImmediateTeleportation(((struct HIE_tdstSuperObject_**)_hSOL->LinkedObj)[ul], _p_stTranslation);
            break;
        case eSOL_Character:
            hCharacter = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_**)_hSOL->LinkedObj)[ul]->h_StandardGame);
            if (hCharacter)
                fn_v_TranslateOneCharacterImmediateTeleportation(hCharacter, _p_stTranslation);
            break;
        case eSOL_Waypoint:
            fn_v_TranslateOneWaypointImmediateTeleportation(((struct WP_tdstWayPoint_**)_hSOL->LinkedObj)[ul], _p_stTranslation);
            break;
        default:
            return;
        }
    }
}

void fn_vReinitSOLTranslation(struct tdstSuperObjectLinks_* _hSOL)
{
    unsigned long ul;
    struct HIE_tdstSuperObject_* hSuperObj;
    struct MTH3D_tdstVector_ stPosition;
    struct MTH3D_tdstVector_ *p_stTrans;

    MTH3D_M_vCopyVector(&stPosition, (struct MTH3D_tdstVector_ *)&_hSOL->POS_SPO_Init.stTransformMatrix.stCol_3);
    fn_v_SetOneSpoImmediateTeleportation(_hSOL->h_SPORef, &stPosition);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            p_stTrans = (struct MTH3D_tdstVector_ *)&_hSOL->POS_InitOfLinkedObj[ul].stTransformMatrix.stCol_3;
            MTH3D_M_vCopyVector(&stPosition, p_stTrans);
            fn_v_SetOneSpoImmediateTeleportation(((struct HIE_tdstSuperObject_**)_hSOL->LinkedObj)[ul], &stPosition);
            break;
        case eSOL_Character:
            hSuperObj = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_**)_hSOL->LinkedObj)[ul]->h_StandardGame);
            if (hSuperObj)
            {
                p_stTrans = (struct MTH3D_tdstVector_ *)&_hSOL->POS_InitOfLinkedObj[ul].stTransformMatrix.stCol_3;
            MTH3D_M_vCopyVector(&stPosition, p_stTrans);
                FUN_00469c30(hSuperObj, &stPosition);
            }
            break;
        case eSOL_Waypoint:
            p_stTrans = (struct MTH3D_tdstVector_ *)&_hSOL->POS_InitOfLinkedObj[ul].stTransformMatrix.stCol_3;
            MTH3D_M_vCopyVector(&stPosition, p_stTrans);
            FUN_00469ab0(((struct WP_tdstWayPoint_**)_hSOL->LinkedObj)[ul], &stPosition);
            break;
        default:
            return;
        }
    }
}

void fn_vReinitSOLRotation(struct tdstSuperObjectLinks_* _hSOL)
{
    struct MTH3D_tdstVector_ stI;
    struct MTH3D_tdstVector_ stJ;
    struct MTH3D_tdstVector_ stK;
    unsigned long ul;
    struct HIE_tdstSuperObject_* hSuperObj;

    MAT_fn_vGetRotationVectors(&_hSOL->POS_SPO_Init, &stI, &stJ, &stK);
    FUN_00469c50(_hSOL->h_SPORef, &stI, &stJ, &stK);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            MAT_fn_vGetRotationVectors(&_hSOL->POS_InitOfLinkedObj[ul], &stI, &stJ, &stK);
            FUN_00469c50(((struct HIE_tdstSuperObject_**)_hSOL->LinkedObj)[ul], &stI, &stJ, &stK);
            break;
        case eSOL_Character:
            hSuperObj = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_**)_hSOL->LinkedObj)[ul]->h_StandardGame);
            if (hSuperObj)
            {
                MAT_fn_vGetRotationVectors(&_hSOL->POS_InitOfLinkedObj[ul], &stI, &stJ, &stK);
                fn_v_SetRotationOneCharacterImmediateTeleportation(hSuperObj, &stI, &stJ, &stK);
            }
            break;
        }
    }
}

void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL)
{
    fn_vReinitSOLTranslation(_hSOL);
    fn_vReinitSOLRotation(_hSOL);
}

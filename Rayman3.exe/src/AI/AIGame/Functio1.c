#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "SPO.h"
#include "ago.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_script.h"

struct SECT_tdstCharElement_ {
    struct HIE_tdstSuperObject_* hSuperObject;
    struct SECT_tdstCharElement_* p_stNextElement;
};

typedef struct tdst3dData_* MS_tdxHandleTo3dData;
typedef struct tdstCollSet_* MS_tdxHandleToCollSet;
static __inline
unsigned char fn_uc3dDataGetBrainComputationFrequency(struct tdst3dData_* h_3dData)
{
	return(unsigned char)(h_3dData ? h_3dData->ucBrainComputationFrequency : 1);
}

static __inline
unsigned char fn_uc3dDataGetLightComputationFrequency(struct tdst3dData_* h_3dData)
{
	return(unsigned char)(h_3dData ? h_3dData->ucLightComputationFrequency : 1);
}

__inline void MTH3D_M_vAbsSubVector(struct MTH3D_tdstVector_* R, struct MTH3D_tdstVector_* A, struct MTH3D_tdstVector_* B)
{
    R->xX = MTH_M_xAbs(A->xX - B->xX);
    R->xY = MTH_M_xAbs(A->xY - B->xY);
    R->xZ = MTH_M_xAbs(A->xZ - B->xZ);
}

__inline int DNM_M_bDynamicsIsFlag8(struct DNM_stDynamics* p_stDynamic)
{
    return (p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 8) ? 1 : 0;
}

__inline unsigned short fn_xGetObstacleMaterialId(struct DNM_stObstacle* p_stObstacle)
{
    void* hGameMat;
    struct GMT_tdstCollideMaterial_* hColMat;
    if (p_stObstacle != NULL) {
        hGameMat = p_stObstacle->hCollidedMaterial;
        if (GMT_fn_b_ulIsValid(hGameMat)) {
            hColMat = GMT_fn_hGetCollideMaterial(hGameMat);
            if (hColMat != NULL && hColMat != (struct GMT_tdstCollideMaterial_*)-1)
                return (unsigned short)GMT_fn_hGetCollideMaterialIdentifier((int)hColMat);
        }
    }
    return 0;
}

struct tdstNodeInterpret_* fn_p_stCode4LitCentreZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    struct COL_tdstCollideObject_* hGeoObj;
    int lZoneNumber;
    struct MTH3D_tdstVector_ stVectorMin;
    struct MTH3D_tdstVector_ stVectorMax;
    short xMaxPoint;
    short xMinPoint;
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_LitCentreZDM:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitCentreZDE:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitCentreZDD:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    if (hGeoObj != NULL) {
        switch (*hGeoObj->d_xListOfElementsTypes) {
        case 7:
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, hGeoObj->d_stListOfPoints);
            p_stValue->eType = E_vt_Vector;
            break;
        case 8:
            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);
            MTH3D_M_vAddVector(&stVectorMin, &stVectorMin, &stVectorMax);
            MTH3D_M_vMulScalarVector(&stVectorMin, 0.5f, &stVectorMin);
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
            p_stValue->eType = E_vt_Vector;
            break;
        default:
            stVectorMin.xX = 0.0f;
            stVectorMin.xY = 0.0f;
            stVectorMin.xZ = 0.0f;
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
            p_stValue->eType = E_vt_Vector;
            break;
        }
    } else {
        stVectorMin.xX = 0.0f;
        stVectorMin.xY = 0.0f;
        stVectorMin.xZ = 0.0f;
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
        p_stValue->eType = E_vt_Vector;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4LitAxeZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lZoneNumber;
    short xMaxPoint;
    short xMinPoint;
    struct MTH3D_tdstVector_ stVectorMin;
    struct MTH3D_tdstVector_ stVectorMax;
    struct MTH3D_tdstVector_ stAxisVector;
    float fMaxX;
    float fMaxY;
    float fMaxZ;
    enum tdeFuncId_ eFuncId;
    struct COL_tdstCollideObject_* hGeoObj;
    int lLocalGlobal;
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    lLocalGlobal = p_stValue->uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_LitAxeZDM:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitAxeZDE:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitAxeZDD:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    stAxisVector.xX = 0.0f;
    stAxisVector.xY = 0.0f;
    stAxisVector.xZ = 0.0f;
    if (hGeoObj != NULL) {
        switch (*hGeoObj->d_xListOfElementsTypes) {
        case 8:
            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);
            fMaxX = stVectorMax.xX;
            fMaxY = stVectorMax.xY;
            fMaxZ = stVectorMax.xZ;
            fMaxX -= stVectorMin.xX;
            fMaxY -= stVectorMin.xY;
            fMaxZ -= stVectorMin.xZ;
            if (fMaxX > fMaxY && fMaxX > fMaxZ) stAxisVector.xX = 1.0f;
            if (fMaxY > fMaxX && fMaxY > fMaxZ) stAxisVector.xY = 1.0f;
            if (fMaxZ > fMaxX && fMaxZ > fMaxY) stAxisVector.xZ = 1.0f;
            break;
        default:
            stVectorMin.xX = 0.0f;
            stVectorMin.xY = 0.0f;
            stVectorMin.xZ = 0.0f;
            break;
        }
    } else {
        stVectorMin.xX = 0.0f;
        stVectorMin.xY = 0.0f;
        stVectorMin.xZ = 0.0f;
    }
    if (lLocalGlobal == 1) MAT_fn_vRotateVector(&stAxisVector, p_SuperObjPerso->hGlobalMatrix, &stAxisVector);
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stAxisVector);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4LitPositionZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    struct COL_tdstCollideObject_* hGeoObj;
    int lZoneNumber;
    struct MTH3D_tdstVector_ stVectorMin;
    short xMaxPoint;
    short xMinPoint;
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_LitPositionZDM:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitPositionZDE:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitPositionZDD:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    if (hGeoObj != NULL) {
        switch (*hGeoObj->d_xListOfElementsTypes) {
        case 7:
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, hGeoObj->d_stListOfPoints);
            p_stValue->eType = E_vt_Vector;
            return p_stTree;
        case 8:
            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
            p_stValue->eType = E_vt_Vector;
            return p_stTree;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4VitesseHorizontaleDuPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct DNM_stReport* p_stDynamReport;
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport == NULL) {
        return p_stTree;
    }
    switch (eFuncId) {
    case eFunc_VitesseHorizontaleDuPerso:
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Float;
        return p_stTree;
    case eFunc_VitesseVerticaleDuPerso:
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Float;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetDTFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.xValue = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCollideCommunicationFunc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    short wIndex;
    struct tdstCollSet_* _hCollSet;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    wIndex = 0;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    _hCollSet = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_CollSet;
    switch (eFuncId) {
    case eFunc_GetColliderType:
        if (_hCollSet)
            wIndex = fn_ucCollSetGetColliderType(_hCollSet);
        p_stValue->uDummy.uParam.lValue = wIndex; p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_GetColliderActor:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        wIndex = (short)p_stValue->uDummy.uParam.lValue;
        if (_hCollSet) {
            p_stValue->uDummy.uParam.lValue = (fn_stCollSetGetColliderActor(_hCollSet, wIndex) == NULL) ? NULL : ((fn_stCollSetGetColliderActor(_hCollSet, wIndex)->ulTypeOfLinkedObject != 2) ? NULL : (void*)fn_stCollSetGetColliderActor(_hCollSet, wIndex)->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
        } else {
            p_stValue->uDummy.uParam.lValue = NULL; p_stValue->eType = E_vt_Perso;
        }
        break;
    case eFunc_GetColliderVector:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        wIndex = (short)p_stValue->uDummy.uParam.lValue;
        if (_hCollSet)
            p_stValue->uDummy.uParam.stVectorValue = fn_stCollSetGetColliderVector(_hCollSet, wIndex);
        else {
            p_stValue->uDummy.uParam.stVectorValue.xX = 0.0f; p_stValue->uDummy.uParam.stVectorValue.xY = 0.0f; p_stValue->uDummy.uParam.stVectorValue.xZ = 0.0f;
        }
        p_stValue->eType = E_vt_Vector;
        break;
    case eFunc_GetColliderReal:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        wIndex = (short)p_stValue->uDummy.uParam.lValue;
        p_stValue->uDummy.uParam.xValue = _hCollSet ? fn_xCollSetGetColliderReal(_hCollSet, wIndex) : 0.0f; p_stValue->eType = E_vt_Float;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetLastCollisionActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* p_SuperObjPersoTreated;
    struct HIE_tdstSuperObject_* p_SuperObjCollidedActor;
    struct tdstGetSetParam_ stParam;
    eFuncId = p_stTree[-1].uDummy.uId.eFuncId;
    if (eFuncId == eFunc_GetLastCollisionActor) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_SuperObjPersoTreated = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
        p_SuperObjCollidedActor = fn_hSuperObjectGetLastCollidedCharacter(p_SuperObjPersoTreated);
        p_stValue->uDummy.uParam.lValue = (p_SuperObjCollidedActor == NULL) ? NULL : ((p_SuperObjCollidedActor->ulTypeOfLinkedObject != 2) ? NULL : (void*)p_SuperObjCollidedActor->hLinkedObject.p_stCharacter);
        p_stValue->eType = E_vt_Perso;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stComputeRebondVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    float xDot, xCoef, xNorm;
    struct MTH3D_tdstVector_ stInitVector;
    struct MTH3D_tdstVector_ stNormalVector;
    struct MTH3D_tdstVector_ stReactionVector;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stInitVector = p_stValue->uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stNormalVector = p_stValue->uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    if (p_stValue->eType == E_vt_Float) { xNorm = p_stValue->uDummy.uParam.xValue; } else { xNorm = (float)p_stValue->uDummy.uParam.lValue; }
    xDot = MTH3D_M_xDotProductVector(&stInitVector, &stNormalVector);
    xCoef = -2.0f * xDot;
    MTH3D_M_vMulScalarVector(&stReactionVector, xCoef, &stNormalVector);
    MTH3D_M_vAddVector(&stReactionVector, &stReactionVector, &stInitVector);
    MTH3D_M_vMulScalarVector(&stReactionVector, xNorm, &stReactionVector);
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stReactionVector);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetCollidedSPO(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct DNM_stReport* p_stDynamReport;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* p_CollidedSPO;
    enum tdeFuncId_ param0;
    p_CollidedSPO = NULL;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(63), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam == NULL) {
        return p_stTree;
    }
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport != NULL) {
        param0 = p_stTree[-1].uDummy.uId.eFuncId;
        switch (param0) {
        case eFunc_GetSPO_GetCollidedSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 1) == 1) {
                p_CollidedSPO = p_stDynamReport->m_stGround.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedWallSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 4) == 4) {
                p_CollidedSPO = p_stDynamReport->m_stWall.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedCeilingSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 16) == 16) {
                p_CollidedSPO = p_stDynamReport->m_stCeil.mp_stSupObj;
            }
            break;
        default:
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = p_CollidedSPO;
    p_stValue->eType = E_vt_SuperObject;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetHierarchyLink(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* hFather;
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_Dynam = (struct tdstDynam_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam == NULL || fn_p_stDynamGetDynamics(h_Dynam) == NULL) {
        return p_stTree;
    }
    fn_p_stDynamGetDynamics(h_Dynam);
    switch (eFuncId) {
    case eFunc_HierGetFather:
        hFather = hNewSuperObjPerso;
        do {
            hFather = hFather->hFatherDyn;
        } while (hFather != NULL && hFather->ulTypeOfLinkedObject != 2);
        p_stValue->uDummy.uParam.lValue = (hFather == NULL) ? NULL : ((hFather->ulTypeOfLinkedObject != 2) ? NULL : (void*)hFather->hLinkedObject.p_stCharacter);
        p_stValue->eType = E_vt_Perso;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_GetComputationFrequency(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct HIE_tdstSuperObject_ *hPerso;
    unsigned char        ucFrequency;
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    switch( eFuncId )
    {
    case eFunc_GetBrainFrequency:
        ucFrequency = fn_uc3dDataGetBrainComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetCollisionFrequency:
        ucFrequency = fn_ucCollSetGetCollComputeFrequency( M_GetMSHandle(hPerso,CollSet) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetLightFrequency:
        ucFrequency = fn_uc3dDataGetLightComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return(p_stTree);
        break;
    }

    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_GetCustomValuesFunc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    short xIndex;
    enum tdeFuncId_ eFuncId;
    struct MTH3D_tdstVector_ stTmpVec;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xIndex = (short)stParam.uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_GetOneCustomFloat:
        p_stValue->uDummy.uParam.xValue = fn_xStandardGameGetCustomFloatSO(hPerso, xIndex);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_GetOneCustomLong:
        p_stValue->uDummy.uParam.lValue = fn_lStandardGameGetCustomLongSO(hPerso, xIndex);
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_GetOneCustomVector:
        fn_vStandardGameGetCustomVectorSO(hPerso, xIndex, &stTmpVec);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stTmpVec);
        p_stValue->eType = E_vt_Vector;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetButtonName(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stValue->uDummy.uParam.lValue = IPT_fn_szGetStringOf((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue); p_stValue->eType = E_vt_String;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetDriversAvailable(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCurrentLanguageId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = g_stEngineStructure.ucCurrentLanguage; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbLanguages(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = g_stEngineStructure.ucNbLanguages; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetLanguageText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stValue->uDummy.uParam.lValue = g_stEngineStructure.p_stLanguageTable[stParam.uDummy.uParam.lValue].szLanguageText; p_stValue->eType = E_vt_String;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTextToInt(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    char* pszString;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pszString = fn_szGetStringFromTextOrStringParam(&stParam);
    p_stValue->uDummy.uParam.lValue = atoi(pszString); p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSaveCurrentResolution(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    (void)p_SuperObjPerso;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetVideoOptions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 1;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetMSSoundValues(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdstMSSound_* hMSSound;
    unsigned int ulValue;
    int xSndValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    hMSSound = hPerso->hLinkedObject.p_stCharacter->h_MSSound;
    if (hMSSound != NULL) {
        switch (eFuncId) {
        case eFunc_GetSaturationDistance:
            xSndValue = fn_xMSSoundGetSaturationDistance(hMSSound);
            ulValue = xSndValue >> 16;
            break;
        case eFunc_GetBackgroundDistance:
            xSndValue = fn_xMSSoundGetBackGroundDistance(hMSSound);
            ulValue = xSndValue >> 16;
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = ulValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetStdGameLimit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdstStandardGame_* hStdGame;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    hStdGame = hPerso->hLinkedObject.p_stCharacter->h_StandardGame;
    if (hStdGame != NULL) {
        switch (eFuncId) {
        case eFunc_GetTooFarLimit:
            ulValue = hStdGame->ucTooFarLimit;
            break;
        case eFunc_GetTransparencyZoneMin:
            ulValue = hStdGame->ucTransparencyZoneMin;
            break;
        case eFunc_GetTransparencyZoneMax:
            ulValue = hStdGame->ucTransparencyZoneMax;
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = ulValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCurrentFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdst3dData_* h3dData;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    h3dData = hPerso->hLinkedObject.p_stCharacter->h_3dData;
    if (h3dData != NULL) {
        switch (eFuncId) {
        case eFunc_GetCurrentFrame:
            ulValue = (unsigned short)MTH_M_xRealToLong(h3dData->xCurrentFrame);
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = ulValue; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stComputeXor(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstGetSetParam_       stParam1, stParam2;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned long         ulResult = 0;
    unsigned long         ulModule;
    unsigned long         ulValue1;

    ulModule = (unsigned long)GetModuleHandleA(NULL);

    M_EvalNextParameter(&stParam1);
    ulValue1 = (unsigned long)M_GetSetParam_lValue(&stParam1);
    if (eFuncId == eFunc_GetMemoryValue)
    {
        ulResult = *(unsigned long *)(ulModule + ulValue1);
    }
    else
    {
        M_EvalNextParameter(&stParam2);
        switch (eFuncId)
        {
        case eFunc_Xor:         ulResult = ulValue1 ^ (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_And:       ulResult = ulValue1 & (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_Or:        ulResult = ulValue1 | (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_DivUnsigned: ulResult = ulValue1 / (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_MulUnsigned: ulResult = ulValue1 * (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_AddUnsigned: ulResult = ulValue1 + (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_SubUnsigned: ulResult = ulValue1 - (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        }
    }

    M_GetSetParam_lValue(p_stValue) = (long)ulResult;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stComputeNot(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stValue->uDummy.uParam.lValue = ~stParam1.uDummy.uParam.lValue;
    p_stValue->eType = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetXBoxRegion(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return p_stTree;
}

#include <stddef.h>
#include "ERM.h"
#include "MTH.h"
#include "AI.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GAM.h"
#include "MAT.h"
#include "SPO.h"
#include "ago.h"

void InitListOfCheapCharacterList(void)
{
    g_lNbListOfCheapCharacterList = 0;
}

void InitCheapCharacterList(unsigned int ulInd, unsigned int ulMax, struct HIE_tdstSuperObject_* pRefObj)
{
    struct _tdstCheapCharacterList* pCheapList;

    pCheapList = &g_aListOfCheapCharacterList[ulInd];
    pCheapList->NumberOfCheapCharacter = 0;
    if (ulMax > 40)
        ulMax = 40;
    pCheapList->MaxNumberOfCheapCharacter = ulMax;
    pCheapList->pReferenceObject = pRefObj;
    pCheapList->fSquaredMinDistance = 1.0f;
    pCheapList->fSquaredMaxDistance = 10.0f;
    pCheapList->lTimer = 0;
    pCheapList->cTestMode = 1;
    pCheapList->ulOptionFlags = 0;
    pCheapList->SDL = 0;
    pCheapList->pMatrixList = NULL;
    pCheapList->hAuraVisualMaterial = NULL;
    pCheapList->bAurasNeedToBeDrawn = 0;
}

int lCreateCheapCharacterList(unsigned int ulMax, struct HIE_tdstSuperObject_* pRefObj)
{
    int lListIndex;

    if (g_lNbListOfCheapCharacterList < 10)
        lListIndex = g_lNbListOfCheapCharacterList++;
    else
        lListIndex = -1;
    if (lListIndex >= 0)
        InitCheapCharacterList(lListIndex, ulMax, pRefObj);
    return lListIndex;
}

void fn_vResetCheapCharacterList(unsigned int ulInd)
{
    struct _tdstCheapCharacterList* pCheapList;
    unsigned int i;

    pCheapList = &g_aListOfCheapCharacterList[ulInd];
    pCheapList->NumberOfCheapCharacter = 0;
    pCheapList->pReferenceObject = NULL;
    pCheapList->ulOptionFlags = 0;
    for (i = 0; i < pCheapList->MaxNumberOfCheapCharacter; i++)
        pCheapList->List[i].cActivity = 0;
    pCheapList->hAuraVisualMaterial = NULL;
    pCheapList->bAurasNeedToBeDrawn = 0;
}

void AddCheapCharacter(unsigned int ulInd, struct MTH3D_tdstVector_* pPos)
{
    struct _tdstCheapCharacterList* pCheapList;

    pCheapList = &g_aListOfCheapCharacterList[ulInd];
    if (pCheapList->NumberOfCheapCharacter < pCheapList->MaxNumberOfCheapCharacter)
    {
        MTH3D_M_vCopyVector(&pCheapList->List[pCheapList->NumberOfCheapCharacter].stPosition, pPos);
        MTH3D_M_vNullVector(&pCheapList->List[pCheapList->NumberOfCheapCharacter].stDirection);
        pCheapList->List[pCheapList->NumberOfCheapCharacter].cActivity = 1;
        pCheapList->List[pCheapList->NumberOfCheapCharacter].lTakenTime = 0;
        pCheapList->NumberOfCheapCharacter++;
    }
}

void AddCheapCharacterListAura(unsigned int ulInd, struct GLI_tdstMaterial_* hVisualMaterial, struct MTH3D_tdstVector_* pSizeParam, float fTransparencyParam, float fTransparencyBlinkParam)
{
    struct _tdstCheapCharacterList* pCheapList;
    pCheapList = &g_aListOfCheapCharacterList[ulInd];
    if (pSizeParam->xX - pSizeParam->xZ < 0.0f)
        pSizeParam->xZ = pSizeParam->xX;
    if (pSizeParam->xY - pSizeParam->xZ < 0.0f)
        pSizeParam->xZ = pSizeParam->xY;
    if (fTransparencyParam - fTransparencyBlinkParam < 0.0f)
        fTransparencyBlinkParam = fTransparencyParam;
    if (fTransparencyParam + fTransparencyBlinkParam > 255.0f)
        fTransparencyBlinkParam = 255.0f - fTransparencyParam;
    pCheapList->hAuraVisualMaterial = hVisualMaterial;
    pCheapList->p_fAuraSizes[0] = pSizeParam->xX;
    pCheapList->p_fAuraSizes[1] = pSizeParam->xY;
    pCheapList->fAuraSizeBlinkRange = pSizeParam->xZ;
    pCheapList->fAuraTransparencyMidLevel = (1.0f / 255.0f) * fTransparencyParam;
    pCheapList->fAuraTransparencyBlinkRange = (1.0f / 255.0f) * fTransparencyBlinkParam;
    pCheapList->bAurasNeedToBeDrawn = 0;
}

void ActivateCheapCharacter(unsigned int ulInd, unsigned int ulIndChar, unsigned char bActivate)
{
    g_aListOfCheapCharacterList[ulInd].List[ulIndChar].cActivity = bActivate ? 1 : 0;
}

unsigned int TestPositionOfCheapCharacter(unsigned int ulIndList, struct HIE_tdstSuperObject_* hCharacter)
{
    struct _tdstCheapCharacterList* pCheapList;
    struct MTH3D_tdstVector_* pPos;
    float x, y, z;
    float fSquaredDistance;
    float fMinSqDistance, fMaxSqDistance;
    unsigned int i;

    fMinSqDistance = 1e9f;
    fMaxSqDistance = 0.0f;
    pCheapList = &g_aListOfCheapCharacterList[ulIndList];
    pCheapList->lIndOfFurthestDesactivateCharacter = 40;
    pCheapList->lIndOfClosestDesactivateCharacter = 40;
    pPos = (struct MTH3D_tdstVector_*)&hCharacter->hGlobalMatrix->stTransformMatrix.stCol_3;
    for (i = 0; i < pCheapList->NumberOfCheapCharacter; i++)
    {
        if (pCheapList->List[i].cActivity)
        {
            x = pCheapList->List[i].stPosition.xX - pPos->xX;
            y = pCheapList->List[i].stPosition.xY - pPos->xY;
            z = pCheapList->List[i].stPosition.xZ - pPos->xZ;
            fSquaredDistance = x * x + y * y + z * z;
            if (fSquaredDistance < fMinSqDistance)
            {
                pCheapList->lIndOfClosestDesactivateCharacter = i;
                fMinSqDistance = fSquaredDistance;
            }
            if (fSquaredDistance >= fMaxSqDistance)
            {
                pCheapList->lIndOfFurthestDesactivateCharacter = i;
                fMaxSqDistance = fSquaredDistance;
            }
        }
    }

    if ((pCheapList->cTestMode & 1) && (fMinSqDistance <= pCheapList->fSquaredMinDistance))
    {
        pCheapList->List[pCheapList->lIndOfClosestDesactivateCharacter].cActivity = 0;
        pCheapList->List[pCheapList->lIndOfClosestDesactivateCharacter].lTakenTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        return 2;
    }
    if ((pCheapList->cTestMode & 2) && (fMaxSqDistance >= pCheapList->fSquaredMaxDistance))
    {
        pCheapList->List[pCheapList->lIndOfFurthestDesactivateCharacter].cActivity = 0;
        if (pCheapList->cTestMode == 3)
            pCheapList->List[pCheapList->lIndOfFurthestDesactivateCharacter].lTakenTime = 0;
        else
            pCheapList->List[pCheapList->lIndOfFurthestDesactivateCharacter].lTakenTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        return 2;
    }
    return 0;
}

unsigned int FUN_004c9690(unsigned int ulIndList)
{
    struct _tdstCheapCharacterList* pCheapList;
    unsigned int i;

    pCheapList = &g_aListOfCheapCharacterList[ulIndList];
    pCheapList->lIndOfReactivateCharacter = 0;
    if (pCheapList->lTimer)
    {
        for (i = 0; i < pCheapList->NumberOfCheapCharacter; i++)
        {
            if (!pCheapList->List[i].cActivity && pCheapList->List[i].lTakenTime
                && (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pCheapList->List[i].lTakenTime >= pCheapList->lTimer))
            {
                pCheapList->List[i].cActivity = 1;
                pCheapList->lIndOfReactivateCharacter = i;
                pCheapList->List[i].lTakenTime = 0;
                return 1;
            }
        }
    }
    return 0;
}

struct tdstNodeInterpret_* fn_p_stCreateCheapCharacterList(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    int lListIndex;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lListIndex = lCreateCheapCharacterList(M_GetSetParam_ulValue(&stParam), hNewSuperObjPerso);
    if (lListIndex >= 0)
    {
        M_Full_GetSetParam_Integer(p_stValue, lListIndex);
    }
    else
    {
        Erm_fn_iMessageBox("too many cheap character lists", "ERROR", 0x10);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTestCheapCharacterList(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hCharacter;
    unsigned int ulInd;
    unsigned int ulTestRes;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharacter = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    ulTestRes = FUN_004c9690(ulInd);
    ulTestRes += TestPositionOfCheapCharacter(ulInd, hCharacter);
    M_Full_GetSetParam_Integer(p_stValue, ulTestRes);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCheapCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    unsigned int ulRes;
    unsigned int ulIndList;
    struct tdstGetSetParam_ stParam;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulIndList = M_GetSetParam_ulValue(&stParam);
    switch (eFuncId) {
    case eFunc_GetClosestCheapCharacter:
        ulRes = g_aListOfCheapCharacterList[ulIndList].lIndOfClosestDesactivateCharacter;
        break;
    case eFunc_GetFurthestCheapCharacter:
        ulRes = g_aListOfCheapCharacterList[ulIndList].lIndOfFurthestDesactivateCharacter;
        break;
    case eFunc_GetReactivateCheapCharacter:
        ulRes = g_aListOfCheapCharacterList[ulIndList].lIndOfReactivateCharacter;
        break;
    default:
        ulRes = 0;
        break;
    }
    M_Full_GetSetParam_Integer(p_stValue, ulRes);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterDistance(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    unsigned int ulInd;
    float fDistance;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fDistance = MTH_M_xSqr(M_GetSetParam_xValue(&stParam));
    if (eProcedureId == eProc_SetCheapCharacterListMinDistance)
        g_aListOfCheapCharacterList[ulInd].fSquaredMinDistance = fDistance;
    else
        g_aListOfCheapCharacterList[ulInd].fSquaredMaxDistance = fDistance;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterTimer(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned int ulInd;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    g_aListOfCheapCharacterList[ulInd].lTimer = M_GetSetParam_ulValue(&stParam);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterRefObj(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned int ulInd;
    struct HIE_tdstSuperObject_* hCharacter;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharacter = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    g_aListOfCheapCharacterList[ulInd].pReferenceObject = hCharacter;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned int ulInd;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    g_aListOfCheapCharacterList[ulInd].cTestMode = M_GetSetParam_cValue(&stParam);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterPos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    unsigned int ulInd;
    struct MTH3D_tdstVector_ stPosition;
    struct _tdstCheapCharacterList* pCheapList;
    unsigned int ulIndChar;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulIndChar = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    stPosition = M_GetSetParam_stVectorValue(&stParam);

    pCheapList = &g_aListOfCheapCharacterList[ulInd];
    if (ulIndChar > pCheapList->NumberOfCheapCharacter)
        return p_stTree;

    if (eProcedureId == eProc_SetCheapCharacterNewPos)
    {
        pCheapList->List[ulIndChar].stPosition.xX = stPosition.xX;
        pCheapList->List[ulIndChar].stPosition.xY = stPosition.xY;
        pCheapList->List[ulIndChar].stPosition.xZ = stPosition.xZ;
    }
    else if (eProcedureId == eProc_SetCheapCharacterNewDir)
    {
        pCheapList->List[ulIndChar].stDirection.xX = stPosition.xX;
        pCheapList->List[ulIndChar].stDirection.xY = stPosition.xY;
        pCheapList->List[ulIndChar].stDirection.xZ = stPosition.xZ;
        MTH3D_M_vNormalizeVector(&pCheapList->List[ulIndChar].stDirection, &pCheapList->List[ulIndChar].stDirection);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAddCheapCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned int ulInd;
    struct tdstGetSetParam_ stParam;
    struct MTH3D_tdstVector_ stPosition;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    stPosition = M_GetSetParam_stVectorValue(&stParam);
    AddCheapCharacter(ulInd, &stPosition);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stResetCheapCharacterList(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vResetCheapCharacterList(M_GetSetParam_ulValue(&stParam));
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stActivateCheapCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned int ulIndChar;
    enum tdeProcedureId_ eProcedureId;
    struct _tdstCheapCharacterList* pCheapList;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pCheapList = &g_aListOfCheapCharacterList[M_GetSetParam_ulValue(&stParam)];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulIndChar = M_GetSetParam_ulValue(&stParam);
    if (ulIndChar < pCheapList->NumberOfCheapCharacter) {
        if (eProcedureId == eProc_ActivateCheapCharacter)
            pCheapList->List[ulIndChar].cActivity = 1;
        else
            pCheapList->List[ulIndChar].cActivity = 0;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterListAura(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    float fTransparencyBlinkParam;
    float fTransparencyParam;
    unsigned int ulInd;
    struct GLI_tdstMaterial_* hVisualMaterial;
    struct MTH3D_tdstVector_ vSizeParam;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hVisualMaterial = M_GetSetParam_Param(&stParam)->hVisualMaterial;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    vSizeParam = M_GetSetParam_stVectorValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fTransparencyParam = M_ReturnParam_xValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fTransparencyBlinkParam = M_ReturnParam_xValue(&stParam);
    AddCheapCharacterListAura(ulInd, hVisualMaterial, &vSizeParam, fTransparencyParam, fTransparencyBlinkParam);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterOptions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned int ulBit;
    unsigned int ulValue;
    enum tdeProcedureId_ eProcedureId;
    struct _tdstCheapCharacterList* pCheapList;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pCheapList = &g_aListOfCheapCharacterList[M_GetSetParam_ulValue(&stParam)];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulBit = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulValue = M_GetSetParam_ulValue(&stParam);
    if (eProcedureId == eProc_SetCheapCharacterOptions) {
        if (ulValue == 1)
            pCheapList->ulOptionFlags |= 1 << (ulBit - 1);
        else
            pCheapList->ulOptionFlags &= ~(1 << (ulBit - 1));
    }
    return p_stTree;
}

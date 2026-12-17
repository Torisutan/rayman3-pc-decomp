#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "INO.h"
#include "PLD.h"
#include "AI/AIGame/Specif/AITools.h"
#include "GMT/GmtMacro.h"

static __inline unsigned char fn_bZDMMaterialMatch(struct GMT_tdstGameMaterial_* hGameMat, unsigned short xTestMask)
{
    struct GMT_tdstCollideMaterial_* hCollideMat;
    unsigned short xId;
    if (!GMT_fn_b_ulIsValid(hGameMat))
        return 0;
    hCollideMat = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollideMat == (struct GMT_tdstCollideMaterial_*)-1)
        return 0;
    xId = GMT_fn_hGetCollideMaterialIdentifier(hCollideMat);
    return (xTestMask & xId) == xTestMask;
}

static __inline unsigned char fn_bIsTypeOfGMTCollide(struct HIE_tdstSuperObject_* p_SuperObjPerso, unsigned short xTestMask)
{
    struct DNM_stReport* p_stDynamReport;
    p_stDynamReport = fn_pstGetDNMReport(p_SuperObjPerso);
    if (p_stDynamReport == NULL)
        return 0;
    return fn_bZDMMaterialMatch(p_stDynamReport->m_stGround.hCollidedMaterial, xTestMask);
}

struct tdstNodeInterpret_* fn_p_stBooleanCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    int l1;
    struct tdstNodeInterpret_* p_stTreeInit;
    enum tdeCondId_ eCondId;
    struct tdstGetSetParam_ stValue;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    *p_lValue = stValue.uDummy.uParam.lValue;
    switch (eCondId) {
    case 0:
        if (*p_lValue == 0) {
            if (p_stTree->uwNodeToSkip) {
                p_stTreeInit = p_stTree;
                p_stTree = (struct tdstNodeInterpret_*)(p_stTree->uwNodeToSkip * sizeof(struct tdstNodeInterpret_) + (char*)p_stTree);
            } else {
                p_stTreeInit = p_stTree;
                p_stTree = fn_p_stSwapNextParameter(p_stTree);
                p_stTreeInit->uwNodeToSkip = (unsigned short)(p_stTree - p_stTreeInit);
            }
        } else {
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
            *p_lValue = stValue.uDummy.uParam.lValue;
        }
        return p_stTree;
    case 1:
        if (*p_lValue != 0) {
            if (p_stTree->uwNodeToSkip) {
                p_stTreeInit = p_stTree;
                p_stTree = (struct tdstNodeInterpret_*)(p_stTree->uwNodeToSkip * sizeof(struct tdstNodeInterpret_) + (char*)p_stTree);
            } else {
                p_stTreeInit = p_stTree;
                p_stTree = fn_p_stSwapNextParameter(p_stTree);
                p_stTreeInit->uwNodeToSkip = (unsigned short)(p_stTree - p_stTreeInit);
            }
        } else {
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
            *p_lValue = stValue.uDummy.uParam.lValue;
        }
        return p_stTree;
    case 2:
        *p_lValue = (*p_lValue == 0) ? 1 : 0;
        return p_stTree;
    case 3:
        l1 = *p_lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        *p_lValue = (l1 ^ *p_lValue) ? 1 : 0;
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stZDDCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hCharacter1;
    struct HIE_tdstSuperObject_* hCharacter2;
    enum tdeCondId_ eCondId;
    unsigned char ucChannelNumber;
    unsigned char ucModuleOrCharacter;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharacter1 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eCondId) {
    case 10:
    case 11:
        ucModuleOrCharacter = (eCondId == 10) ? 0 : 1;
        ucChannelNumber = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        if (hCharacter1 != NULL)
            *p_lValue = fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(hCharacter1, ucModuleOrCharacter, ucChannelNumber, hCharacter2);
        else
            *p_lValue = 0;
        return p_stTree;
    case 12:
        hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        if (hCharacter1 != NULL && hCharacter2 != NULL)
            *p_lValue = fn_bIsCharacterTWODetectedByCharacterOne(hCharacter1, hCharacter2);
        else
            *p_lValue = 0;
        return p_stTree;
    case 13:
    case 14:
        ucModuleOrCharacter = (eCondId == 13) ? 0 : 1;
        ucChannelNumber = stParam.uDummy.uParam.ucValue;
        if (hCharacter1 != NULL)
            *p_lValue = fn_ucAtLeastOnePersoInZdd(hCharacter1, ucModuleOrCharacter, ucChannelNumber);
        else
            *p_lValue = 0;
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stListCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    switch (eCondId) {
    case 38:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        *p_lValue = fn_bFindPersoInList((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue, fn_h_StandardGameGetSuperObject(stParam2.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;
    case 39:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        *p_lValue = fn_bFindModelInList((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue, stParam2.uDummy.uParam.p_stModel);
        return p_stTree;
    case 40:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        *p_lValue = fn_bFindFamilyInList((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue, stParam2.uDummy.uParam.hFamily);
        return p_stTree;
    case 41:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        *p_lValue = ((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue)->ucNbElt == 0;
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stTimeCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    unsigned int ulCurrentTime;
    unsigned int ulSavedTime;
    unsigned int ulLimitDeltaTime;

    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulSavedTime = stParam.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulLimitDeltaTime = stParam.uDummy.uParam.ulValue;
    *p_lValue = (ulCurrentTime >= ulSavedTime ? ulCurrentTime - ulSavedTime : -(ulCurrentTime - ulSavedTime)) >= ulLimitDeltaTime;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSectorCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    enum tdeCondId_ eCondId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* pPerso1;
    struct HIE_tdstSuperObject_* pPerso2;
    struct MTH3D_tdstVector_ stVertex1;
    struct MTH3D_tdstVector_ stVertex2;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case 58:
        pPerso1 = hNewSuperObjPerso;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pPerso2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        fn_vGetCenterOfBoundingVolume(pPerso1, &stVertex1);
        fn_vGetCenterOfBoundingVolume(pPerso2, &stVertex2);
        *p_lValue = !fn_bPerso1Point1IntersectPerso2Point2(pPerso1, &stVertex1, pPerso2, &stVertex2);
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stLightCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeCondId_ eCondId;
    struct tdstMSLight_* h_MSLight;
    int lValue;

    lValue = 0;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_MSLight = M_GetEngineObject(hNewSuperObjPerso)->h_MSLight;
    if (h_MSLight != NULL) {
        switch (eCondId) {
        case 62:
            lValue = fn_ucMSLightGetOnOff(h_MSLight);
            break;
        case 63:
            lValue = fn_bMSLightGetPulse(h_MSLight);
            break;
        case 64:
            lValue = fn_bMSLightGetGiroPhare(h_MSLight);
            break;
        }
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stRLITransitionCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    int lValue;
    lValue = 0;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    switch (eCondId) {
    case eCond_IsRLITransitionInProgress:
        lValue = IPO_fn_bRLITransitionInProgress();
        break;
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAlwaysActiveCond(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    int lValue;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;

    lValue = 0;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case 66:
        lValue = fn_bGetIfCharacterIsInAlwaysActiveCharacterList(hNewSuperObjPerso);
        break;
    case 67:
        lValue = fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(hNewSuperObjPerso);
        break;
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSAV2Condition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    int lValue;
    struct tdstGetSetParam_ stParam;
    char* p_szElementName;

    lValue = 0;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_szElementName = fn_szGetStringFromTextOrStringParam(&stParam);
    switch (eCondId) {
    case 70:
        lValue = SAV2_fn_bIsExist(p_szElementName);
        break;
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stComparisonOfObjectsCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam1 = {0};
    struct tdstGetSetParam_ stParam2 = {0};
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
    *p_lValue = stParam1.uDummy.uParam.p_stEngObjValue == stParam2.uDummy.uParam.p_stEngObjValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCineIsPlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct CINE_tdstCine_* hCine;
    struct tdstGetSetParam_ stParam;
    char* p_szString;
    enum tdeCondId_ eCondId;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    switch (eCondId) {
    case 149:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        hCine = CINE_fn_pFindCine(p_szString);
        if (hCine)
            *p_lValue = CINE_fn_bIsCinePlaying(hCine);
        else
            *p_lValue = 0;
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stDummyCondition(int lUnused, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    *p_lValue = 1;
    return p_stTree;
}

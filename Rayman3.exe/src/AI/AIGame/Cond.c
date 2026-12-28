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

#include "Safe.h"

#define M_AI_DEBUG_ASSERT(bCond,ErrorRaised)

#define M_EvalNextTwoParameter() \
	    M_EvalNextParameter(&stParam1); \
		M_EvalNextParameter(&stParam2);
#define AI_MTH_C_EpsilonPlus  1.0e-5f

unsigned char IPT_fn_bIsValidJoystick(long lJoystick);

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

ACP_tdxBool __cdecl fn_bTestTypeOfGameMaterial(struct GMT_tdstGameMaterial_* hGameMat,
                                               GMT_tdxMask xTestMask)
{
    struct GMT_tdstCollideMaterial_* hCollMat;
    GMT_tdxMask                    xCollMask;

    if (!GMT_fn_b_ulIsValid(hGameMat))
        return FALSE;
    hCollMat = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollMat == (struct GMT_tdstCollideMaterial_*)GMT_C_InvalidCollideMaterial)
        return FALSE;
    xCollMask = GMT_fn_hGetCollideMaterialIdentifier(hCollMat);
    return ((xCollMask & xTestMask) == xTestMask);
}

ACP_tdxBool __cdecl fn_bIsTypeOfGMT(struct HIE_tdstSuperObject_ *p_SuperObjPerso, GMT_tdxMask xTestMask)
{
	struct DNM_stReport *p_stDynamReport;

	if ((p_stDynamReport = fn_pstGetDNMReport(p_SuperObjPerso)) == NULL)
		return FALSE;
	return fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetGround(p_stDynamReport)), xTestMask);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stComparisonCondition(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
    struct tdstGetSetParam_    stParam1 = {0}, stParam2 = {0};
    enum tdeCondId_    eCondId = M_eCondIdInterpret(p_stTree - 1);
    long               lIsFloat;
    MTH_tdxReal        xParam1, xParam2;

    M_EvalNextTwoParameter();

    lIsFloat = (long)M_GetSetParam_Type(&stParam1);
    if (lIsFloat == (long)M_GetSetParam_Type(&stParam2))
    {
        if (lIsFloat == E_vt_Float)
        {

            xParam1 = M_GetSetParam_xValue(&stParam1);
            xParam2 = M_GetSetParam_xValue(&stParam2);
        }
        else if (lIsFloat == E_vt_Vector)
        {
            switch (eCondId)
            {
            case eCond_Equal :
                *p_lValue = MTH3D_M_bEqualVector(&M_GetSetParam_stVectorValue(&stParam1) , &M_GetSetParam_stVectorValue(&stParam2));
                break;

            case eCond_Different :
                *p_lValue = !MTH3D_M_bEqualVector(&M_GetSetParam_stVectorValue(&stParam1) , &M_GetSetParam_stVectorValue(&stParam2));
                break;

            default:

                *p_lValue=(long) FALSE;
                break;
            }
            return(p_stTree);
        }
        else
        {

            switch (eCondId)
            {
            case eCond_Equal :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) == M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_Different :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) != M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_Lesser :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) < M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_Greater :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) > M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_LesserOrEqual :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) <= M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_GreaterOrEqual:
                *p_lValue = (M_GetSetParam_lValue(&stParam1) >= M_GetSetParam_lValue(&stParam2));
                break;

            default:
                *p_lValue=(long) FALSE;
                break;
            }
            return(p_stTree);
        }
    }
    else
    {

        if (lIsFloat == E_vt_Float)
        {
            xParam1 = M_ReturnParam_xValue(&stParam1);
            xParam2 = MTH_M_xLongToReal(M_GetSetParam_lValue(&stParam2));
        }
        else
        {
            xParam1 = MTH_M_xLongToReal(M_GetSetParam_lValue(&stParam1));
            xParam2 = M_ReturnParam_xValue(&stParam2);
        }
    }

    switch (eCondId)
    {
    case eCond_Equal :
        *p_lValue = MTH_M_bEqual(xParam1, xParam2);
        break;

    case eCond_Different :
        *p_lValue = MTH_M_bDifferent(xParam1, xParam2);
        break;

    case eCond_Lesser :
        *p_lValue = MTH_M_bLess(xParam1, xParam2);
        break;

    case eCond_Greater :
        *p_lValue = MTH_M_bGreater(xParam1, xParam2);
        break;

    case eCond_LesserOrEqual :
        *p_lValue = MTH_M_bLessEqual(xParam1, xParam2);
        break;

    case eCond_GreaterOrEqual:
        *p_lValue = MTH_M_bGreaterEqual(xParam1, xParam2);
        break;

    default:
        *p_lValue=(long) FALSE;
        break;
    }
    return(p_stTree);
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
    case eCond_Et:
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
    case eCond_Ou:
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
    case eCond_Not:
        *p_lValue = (*p_lValue == 0) ? 1 : 0;
        return p_stTree;
    case eCond_XOr:
        l1 = *p_lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        *p_lValue = (l1 ^ *p_lValue) ? 1 : 0;
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stButtonCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    unsigned char ucButtonNumber;
    unsigned char ucPadNumber;
    enum tdeCondId_ eCondId;
    struct tdstGetSetParam_ stParam;

    eCondId = M_eCondIdInterpret(p_stTree - 1);
    switch (eCondId) {
    case eCond_PressedBut:
        M_EvalNextParameter(&stParam);
        *p_lValue = IPT_fn_bIsValidated((struct IPT_tdstEntryElement_ *)M_GetSetParam_lValue(&stParam));
        return p_stTree;
    case eCond_JustPressedBut:
        M_EvalNextParameter(&stParam);
        *p_lValue = IPT_fn_bIsJustValidated((struct IPT_tdstEntryElement_ *)M_GetSetParam_lValue(&stParam));
        return p_stTree;
    case eCond_ReleasedBut:
        M_EvalNextParameter(&stParam);
        *p_lValue = IPT_fn_bIsInvalidated((struct IPT_tdstEntryElement_ *)M_GetSetParam_lValue(&stParam));
        return p_stTree;
    case eCond_JustReleasedBut:
        M_EvalNextParameter(&stParam);
        *p_lValue = IPT_fn_bIsJustInvalidated((struct IPT_tdstEntryElement_ *)M_GetSetParam_lValue(&stParam));
        return p_stTree;
    case eCond_PressedPadBut:
        M_EvalNextParameter(&stParam);
        ucPadNumber = M_GetSetParam_ucValue(&stParam);
        if (ucPadNumber > 15)
            ucPadNumber = 0;
        M_EvalNextParameter(&stParam);
        ucButtonNumber = M_GetSetParam_ucValue(&stParam);
        if (ucButtonNumber > 15)
            ucButtonNumber = 0;
        *p_lValue = IPT_fn_bIsValidatedPadButton(ucPadNumber, ucButtonNumber);
        return p_stTree;
    case eCond_JustPressedPadBut:
        M_EvalNextParameter(&stParam);
        ucPadNumber = M_GetSetParam_ucValue(&stParam);
        if (ucPadNumber > 15)
            ucPadNumber = 0;
        M_EvalNextParameter(&stParam);
        ucButtonNumber = M_GetSetParam_ucValue(&stParam);
        if (ucButtonNumber > 15)
            ucButtonNumber = 0;
        *p_lValue = IPT_fn_bIsJustValidatedPadButton(ucPadNumber, ucButtonNumber);
        return p_stTree;
    case eCond_ReleasedPadBut:
        M_EvalNextParameter(&stParam);
        ucPadNumber = M_GetSetParam_ucValue(&stParam);
        if (ucPadNumber > 15)
            ucPadNumber = 0;
        M_EvalNextParameter(&stParam);
        ucButtonNumber = M_GetSetParam_ucValue(&stParam);
        if (ucButtonNumber > 15)
            ucButtonNumber = 0;
        *p_lValue = IPT_fn_bIsInvalidatedPadButton(ucPadNumber, ucButtonNumber);
        return p_stTree;
    case eCond_JustReleasedPadBut:
        M_EvalNextParameter(&stParam);
        ucPadNumber = M_GetSetParam_ucValue(&stParam);
        if (ucPadNumber > 15)
            ucPadNumber = 0;
        M_EvalNextParameter(&stParam);
        ucButtonNumber = M_GetSetParam_ucValue(&stParam);
        if (ucButtonNumber > 15)
            ucButtonNumber = 0;
        *p_lValue = IPT_fn_bIsJustInvalidatedPadButton(ucPadNumber, ucButtonNumber);
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
    return p_stTree;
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
    case eCond_CollidePersoZDDNoWithPerso:
    case eCond_CollideModuleZDDNoWithPerso:
        ucModuleOrCharacter = (eCondId == 10) ? 0 : 1;
        ucChannelNumber = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        if (hCharacter1 != NULL)
            *p_lValue = fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(hCharacter1, ucModuleOrCharacter, ucChannelNumber, hCharacter2);
        else
            *p_lValue = 0;
        return p_stTree;
    case eCond_CollidePersoAllZDDWithPerso:
        hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        if (hCharacter1 != NULL && hCharacter2 != NULL)
            *p_lValue = fn_bIsCharacterTWODetectedByCharacterOne(hCharacter1, hCharacter2);
        else
            *p_lValue = 0;
        return p_stTree;
    case eCond_CollidePersoZDDWithAnyPerso:
    case eCond_CollideModuleZDDWithAnyPerso:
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

struct tdstNodeInterpret_* fn_p_stZDECondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hCharacter1 = NULL;
    struct HIE_tdstSuperObject_* hCharacter2 = NULL;
    enum tdeCondId_ eCondId = p_stTree[-1].uDummy.uId.eCondId;

    switch (eCondId) {
    case eCond_CollidePersoZDENoWithPersoZDENo:
    case eCond_CollideModuleZDENoWithPersoZDENo:
    case eCond_CollidePersoZDENoWithModuleZDENo:
    case eCond_CollideModuleZDENoWithModuleZDENo:
        {
            unsigned char ucChannelNumber1, ucChannelNumber2;
            unsigned char ucModuleOrCharacter1 = 0, ucModuleOrCharacter2 = 0;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            hCharacter1 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            ucChannelNumber1 = stParam.uDummy.uParam.ucValue;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            ucChannelNumber2 = stParam.uDummy.uParam.ucValue;

            if (eCondId == 15) {
                ucModuleOrCharacter1 = 0;
                ucModuleOrCharacter2 = 0;
            } else if (eCondId == 16) {
                ucModuleOrCharacter1 = 1;
                ucModuleOrCharacter2 = 0;
            } else if (eCondId == 17) {
                ucModuleOrCharacter1 = 0;
                ucModuleOrCharacter2 = 1;
            } else if (eCondId == 18) {
                ucModuleOrCharacter1 = 1;
                ucModuleOrCharacter2 = 1;
            }

            if (hCharacter1 != NULL && hCharacter2 != NULL)
                *p_lValue = fn_bThisZdeFromOneVsThisZdeFromTwo(hCharacter1, ucModuleOrCharacter1, ucChannelNumber1, hCharacter2, ucModuleOrCharacter2, ucChannelNumber2);
            else
                *p_lValue = 0;
        }
        return p_stTree;
    case eCond_CollidePersoZDENoWithPersoTypeZDE:
    case eCond_CollideModuleZDENoWithPersoTypeZDE:
        {
            unsigned char ucChannelNumber;
            unsigned char ucModuleOrCharacter = 0;
            unsigned short xMask;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            hCharacter1 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            ucChannelNumber = stParam.uDummy.uParam.ucValue;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            xMask = stParam.uDummy.uParam.xMask;

            if (eCondId == 19) {
                ucModuleOrCharacter = 0;
            } else if (eCondId == 20) {
                ucModuleOrCharacter = 1;
            }
            if (hCharacter1 != NULL && hCharacter2 != NULL)
                *p_lValue = fn_bThisZdeFromOneVsAllZdeFromTwo(hCharacter1, ucModuleOrCharacter, ucChannelNumber, hCharacter2, xMask);
            else
                *p_lValue = 0;
        }
        return p_stTree;
    case eCond_CollidePersoTypeZDEWithPersoTypeZDE:
    case eCond_CollidePersoTypeZDEWithPersoAllZDE:
    case eCond_CollidePersoAllZDEWithPersoAllZDE:
    case eCond_CollidePersoAllZDEWithPersoTypeZDE:
        {
            unsigned short xMask1;
            unsigned short xMask2;

            GMT_fn_vResetEntireMask(&xMask1);
            GMT_fn_vResetEntireMask(&xMask2);

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            hCharacter1 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            if (eCondId == 22) {
                hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            } else if (eCondId == 24) {
                hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                xMask2 = stParam.uDummy.uParam.xMask;
            } else if (eCondId == 23) {
                xMask1 = stParam.uDummy.uParam.xMask;
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            } else if (eCondId == 21) {
                xMask1 = stParam.uDummy.uParam.xMask;
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                hCharacter2 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                xMask2 = stParam.uDummy.uParam.xMask;
            }

            if (hCharacter1 != NULL && hCharacter2 != NULL)
                *p_lValue = fn_bThisTypeFromOneVsThisTypeFromTwo(hCharacter1, xMask1, hCharacter2, xMask2);
            else
                *p_lValue = 0;
        }
        return p_stTree;
    case eCond_CollidePersoZDENoWithTypeZDE:
    case eCond_CollideModuleZDENoWithTypeZDE:
        {
            unsigned char ucModuleOrCharacter = (eCondId == 25) ? 0 : 1;
            unsigned char ucChannelNumber;
            unsigned short xMask;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            hCharacter1 = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            ucChannelNumber = stParam.uDummy.uParam.ucValue;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            xMask = stParam.uDummy.uParam.xMask;

            if (hCharacter1 != NULL)
                *p_lValue = fn_ucAtLeastOnePersoInZde(hCharacter1, ucModuleOrCharacter, ucChannelNumber, xMask);
            else
                *p_lValue = 0;
        }
        return p_stTree;
    default:
        break;
    }
    *p_lValue = 0;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stReportOnSurfaceCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    unsigned int ulSurfState;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeCondId_ eCondId;
    struct DNM_stReport* p_stDynamReport;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport == NULL) {
        *p_lValue = 0;
        return p_stTree;
    }
    ulSurfState = p_stDynamReport->m_ulCurrSurfaceState;
    switch (eCondId) {
    case eCond_CollideWithGround:
        *p_lValue = (ulSurfState & 1) == 1;
        return p_stTree;
    case eCond_CollideWithWall:
        *p_lValue = (ulSurfState & 4) == 4;
        return p_stTree;
    case eCond_CollideWithNothing:
        *p_lValue = ulSurfState == 0;
        return p_stTree;
    case eCond_CollideWithCeiling:
        *p_lValue = (ulSurfState & 0x10) == 0x10;
        return p_stTree;
    case eCond_CollideWithPerso:
        *p_lValue = (ulSurfState & 0x10000) == 0x10000;
        return p_stTree;
    case eCond_CollideWithWater:
        *p_lValue = (ulSurfState & 0x40) == 0x40;
        return p_stTree;
    default:
        *p_lValue = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stReportThisPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* hSupObj;
    struct HIE_tdstSuperObject_* hPersoSupObj;
    struct tdstGetSetParam_ stParam;
    struct DNM_stReport* p_stDynamReport;
    enum tdeCondId_ eCondId = (p_stTree - 1)->uDummy.uId.eCondId;

    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPersoSupObj = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport == NULL) {
        *p_lValue = 0;
        return p_stTree;
    }
    if ((p_stDynamReport->m_ulCurrSurfaceState & 0x10000) == 0x10000 && p_stDynamReport->m_stCharacter.mp_stSupObj != NULL) {
        hSupObj = MEC_fn_hGetFatherActor(p_stDynamReport->m_stCharacter.mp_stSupObj);
        *p_lValue = hSupObj == hPersoSupObj;
        return p_stTree;
    }
    *p_lValue = 0;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stReportOnZDMSurfaceCondition(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
    struct tdstGetSetParam_   stParam;
    struct DNM_stReport      *p_stDynamReport;
    unsigned long        ulSurfState;
    GMT_tdxMask          xTestMask;
    enum tdeCondId_      eCondId = M_eCondIdInterpret(p_stTree - 1);

    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

    if ((p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso)) == NULL)
    {
        *p_lValue = (long)FALSE;
        return p_stTree;
    }

    ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);

    M_EvalNextParameter(&stParam);
    xTestMask = (GMT_tdxMask) M_GetSetParam_xMaskValue(&stParam);

    switch (eCondId)
    {
    case eCond_ZDMCollideWithGround:
        if ((ulSurfState & C_WOT_ulGround) == C_WOT_ulGround)
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(DNM_M_p_stReportGetGround(p_stDynamReport)), xTestMask);
        else
            *p_lValue = (long)FALSE;
        return p_stTree;
        break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
    case eCond_ZDMCollideWithWall:
        if ((ulSurfState & C_WOT_ulWall) == C_WOT_ulWall)
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(DNM_M_p_stReportGetWall(p_stDynamReport)), xTestMask);
        else
            *p_lValue = (long)FALSE;
        return p_stTree;
        break;

    case eCond_ZDMCollideWithNothing:
        if (ulSurfState != C_WOT_ulNoObstacle)
        {
            if (   ((ulSurfState & C_WOT_ulGround) == C_WOT_ulGround)
                  )
                *p_lValue = (long)!fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(DNM_M_p_stReportGetGround(p_stDynamReport)), xTestMask);
            else if (   ((ulSurfState & C_WOT_ulWall) == C_WOT_ulWall)   )
                *p_lValue = (long)!fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(DNM_M_p_stReportGetWall(p_stDynamReport)), xTestMask);
      else if ((ulSurfState & C_WOT_ulCeiling) == C_WOT_ulCeiling)
                *p_lValue = (long)!fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(DNM_M_p_stReportGetCeil(p_stDynamReport)), xTestMask);
            else
                *p_lValue = (long)TRUE;
        }
        else
            *p_lValue = (long)TRUE;
        return p_stTree;
        break;

    case eCond_ZDMCollideWithCeiling:
        if ((ulSurfState & C_WOT_ulCeiling) == C_WOT_ulCeiling)
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(DNM_M_p_stReportGetCeil(p_stDynamReport)), xTestMask);
        else
            *p_lValue = (long)FALSE;
        return p_stTree;
        break;
#endif

    default:
        break;
    }
    *p_lValue = (long) FALSE;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stListCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;

    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    switch (eCondId) {
    case eCond_IsPersoInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        *p_lValue = fn_bFindPersoInList((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue, fn_h_StandardGameGetSuperObject(stParam2.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;
    case eCond_IsModelInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        *p_lValue = fn_bFindModelInList((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue, stParam2.uDummy.uParam.p_stModel);
        return p_stTree;
    case eCond_IsFamilyInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        *p_lValue = fn_bFindFamilyInList((struct tdstList_*)stParam1.uDummy.uParam.p_stEngObjValue, stParam2.uDummy.uParam.hFamily);
        return p_stTree;
    case eCond_ListEmptyTest:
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

struct tdstNodeInterpret_ *__cdecl fn_p_stValidityCondition(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
    struct tdstGetSetParam_ stParam;
    enum tdeCondId_ eCondId=M_eCondIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);

    switch(eCondId)
    {
    case eCond_IsValidWayPoint:
        *p_lValue=(long) ((M_GetSetParam_WayPointValue(&stParam))!=NULL);
        return(p_stTree);
        break;

    case eCond_IsValidVMT:
        *p_lValue=(long) ((stParam.uDummy.uParam.hVisualMaterial)!=NULL);
        return(p_stTree);
        break;

    case eCond_IsValidSPO:
        *p_lValue=(long) ((M_GetSetParam_SuperObjectValue(&stParam))!=NULL);
        return(p_stTree);
        break;

    case eCond_IsValidGraph:
        *p_lValue=(long) (M_GetSetParam_GraphValue(&stParam)!=NULL);
        return(p_stTree);
        break;

    case eCond_IsValidGMT:
        *p_lValue=(long) ((M_GetSetParam_hGameMaterial(&stParam))!=NULL);
        return(p_stTree);
        break;

    case eCond_IsValidAction:
        *p_lValue=(long) ((M_GetSetParam_ActionValue(&stParam))!=NULL);
        return(p_stTree);
        break;

    case eCond_IsValidText:
        *p_lValue = (long) ( M_GetSetParam_hText(&stParam) != -1 );
        return(p_stTree);
        break;

    case eCond_IsValidObject:
        {
            struct tdstStandardGame_* hStdGame;
            struct tdstEngineObject_ *hObject = M_GetSetParam_p_stEngineObjValue(&stParam);
            *p_lValue = (long) (	( hObject != NULL )
            && ( (hStdGame = hObject->h_StandardGame) != NULL )
            && !fn_bf1StandardGameGetIsDesactivateAtAll(hStdGame)
            && ( hStdGame->otObjectFamilyType != -1 )
            );
        }
        return(p_stTree);
        break;

    default:
        break;
    }
    *p_lValue=(long) FALSE;
    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stMiscCondition(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
	struct tdstGetSetParam_ stParam;
	enum tdeCondId_ eCondId=M_eCondIdInterpret(p_stTree-1);

	switch ( eCondId )
	{
	case eCond_EngineReinitRequested :

		*p_lValue = (long) ( g_stEngineStructure . eEngineMode != EM_ModePlaying ) ;
		return p_stTree;
		break;

	case eCond_CmtIdentifierContainsMask:
		{
			GMT_tdxMask xTestedMask, xBits;

			M_EvalNextParameter(&stParam);
			xTestedMask = (GMT_tdxMask) M_GetSetParam_xMaskValue(&stParam);

			M_EvalNextParameter(&stParam);
			xBits = (GMT_tdxMask) M_GetSetParam_xMaskValue(&stParam);

			*p_lValue = (long) (( xTestedMask & xBits ) ? TRUE : FALSE);

		}
		return p_stTree;
		break;

	case eCond_HitByCollider:
		{
			MS_tdxHandleToCollSet hCollSet = M_GetMSHandle(p_SuperObjPerso,CollSet);
			if ( (*p_lValue = ((hCollSet && fn_ucCollSetGetColliderPriority(hCollSet)) ? TRUE : FALSE)) )

				fn_vCollSetSetColliderPriority(hCollSet, 0);
		}
		return p_stTree;
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eCond_IsTypeOfGMTCollide:
		{
			GMT_tdxMask xTestMask;
			unsigned long ulSurfState;
			struct DNM_stReport *p_stDynamReport;

			M_EvalNextParameter(&stParam);

			if ((p_stDynamReport=fn_pstGetDNMReport(p_SuperObjPerso))==NULL)
			{
				*p_lValue = (long)FALSE;
				return p_stTree;
				break;
			}

			ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);
			if (ulSurfState != C_WOT_ulNoObstacle)
			{
				xTestMask = (GMT_tdxMask) M_GetSetParam_xMaskValue(&stParam);

				*p_lValue = fn_bIsTypeOfGMT(p_SuperObjPerso, xTestMask);
			}
			else
				*p_lValue = FALSE;
		}
		return(p_stTree);
		break;
#endif

	case eCond_IsInReflexComport:
	case eCond_IsInComport:
		{
			struct HIE_tdstSuperObject_ *hTempPerso;
			struct tdstIntelligence_ *p_stIntelligence;

			M_EvalNextParameter(&stParam);
			hTempPerso=M_GetSetParam_p_stSupObjValue(&stParam);

			SAF_M_AssertWithMsg(hTempPerso, "l'acteur spécifié est nul");

			M_EvalNextParameter(&stParam);
			p_stIntelligence = (eCondId == eCond_IsInComport) ? AI_M_p_stGetIntelligence(AI_M_stGetMindOfSuperObj(hTempPerso))
															  : AI_M_p_stGetReflex(AI_M_stGetMindOfSuperObj(hTempPerso));

			if (p_stIntelligence!=NULL)
				*p_lValue = (long) (M_GetCurrentComport(p_stIntelligence) == M_GetSetParam_pComport(&stParam) );
			else
				*p_lValue =(long) FALSE;
		}
		return(p_stTree);
		break;

	case eCond_ChangeActionEnable:
		M_EvalNextParameter(&stParam);
		*p_lValue = (unsigned long)PLA_fn_bTestNewState(p_SuperObjPerso, M_GetSetParam_ActionValue(&stParam));
		return(p_stTree);
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eCond_IsThereMechEvent:
		{
			unsigned char ucVarId;
			unsigned short uwNbFrame;
#if defined(__DEBUG_AI__)
			M_AI_DEBUG_ASSERT((M_GetTypeInterpret(p_stTree) == E_ti_DsgVarRef), E_uwAIBadLeftInAffectation);
#endif
			ucVarId = (unsigned char) M_ucVarIdInterpret(p_stTree);
			p_stTree++;
			uwNbFrame = fn_uwGetNbEngineFrameSinceLastMechEvent(p_SuperObjPerso);
			if (uwNbFrame != LME_INVALID)
			{
				M_Full_GetSetParam_Integer(&stParam, uwNbFrame);
				if (fn_ucSetDsgVar(ucVarId, 0,AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam) == C_INVALID_SET)
				{

					*p_lValue = (long) FALSE;
				}
				else
					*p_lValue = (long) TRUE;
			}
			else
				*p_lValue = (long) FALSE;
		}
		return(p_stTree);
		break;
#endif

	default:
		break;
  }
  *p_lValue=(long) FALSE;
  return(p_stTree);
}

unsigned char fn_bPerso1Point1IntersectPerso2Point2(struct HIE_tdstSuperObject_* hPerso1, struct MTH3D_tdstVector_* p_stVertex1, struct HIE_tdstSuperObject_* hPerso2, struct MTH3D_tdstVector_* p_stVertex2)
{
    struct MTH3D_tdstVector_ stTempVector;
    struct HIE_tdstSuperObject_* hSector1;
    struct HIE_tdstSuperObject_* hSector2;
    int i;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hList;

    hSector1 = GAM_fn_hGetCurrentSector(hPerso1);
    if (hSector1 == NULL)
        return 0;
    hSector2 = GAM_fn_hGetCurrentSector(hPerso2);
    if (hSector2 == NULL)
        return 0;
    MTH3D_M_vSubVector(&stTempVector, p_stVertex2, p_stVertex1);
    if (HIE_bDetectIntersectSegmentWithSuperObject(p_stVertex1, &stTempVector, hSector1))
        return 1;
    if (hSector1 != hSector2 && HIE_bDetectIntersectSegmentWithSuperObject(p_stVertex1, &stTempVector, hSector2))
        return 1;
    i = hSector1->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction.lNumberOfElementsSLk;
    hList = hSector1->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction.hFirstElementSLk;
    for (; i > 0; i--, hList = hList->hNextBrotherSLk) {
        if (hList->hPointerOfSectorSO != hSector2 && HIE_bDetectIntersectSegmentWithSuperObject(p_stVertex1, &stTempVector, hList->hPointerOfSectorSO))
            return 1;
    }
    return 0;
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
    case eCond_SeePerso:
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
        case eCond_IsPersoLightOn:
            lValue = fn_ucMSLightGetOnOff(h_MSLight);
            break;
        case eCond_IsPersoLightPulseOn:
            lValue = fn_bMSLightGetPulse(h_MSLight);
            break;
        case eCond_IsPersoLightGyroPhareOn:
            lValue = fn_bMSLightGetGiroPhare(h_MSLight);
            break;
        }
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_ActivationCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeCondId_ eCondId = (p_stTree - 1)->uDummy.uId.eCondId;

    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    *p_lValue = (unsigned char)((M_GetEngineObject(hNewSuperObjPerso)->h_StandardGame->ucMiscFlags & 2) ? 1 : 0) == 1;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_HandledCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *p_lValue = (fn_ulStandardGameGetLastTrame(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame) == g_stEngineStructure.stEngineTimer.ulTrameNumber);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_UserEvent_IsSet(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* _p_lValue)
{
    struct tdstGetSetParam_ stParam;
    struct MAT_tdstTransformation_ stGlobalMatrix;
    struct MTH3D_tdstVector_ stPosition;
    struct MTH3D_tdstVector_ stSighting;
    unsigned char ucEventIndex;
    unsigned char ucVarId;
    unsigned char ucVarId2;
    enum tdeCondId_ eCondId;

    ucVarId = 0;
    ucVarId2 = 0;
    eCondId = M_eCondIdInterpret(p_stTree-1);

    switch (eCondId) {
    case eCond_UserEvent_IsSet:
    case eCond_UserEvent_IsSet2:
    case eCond_UserEvent_IsSet3:
        break;
    default:
        return p_stTree;
    }

    M_EvalNextParameter(&stParam);
    ucEventIndex = M_GetSetParam_ucValue(&stParam);
    if ((eCondId == eCond_UserEvent_IsSet2) || (eCondId == eCond_UserEvent_IsSet3)) {
        ucVarId = M_ucVarIdInterpret(p_stTree);
        p_stTree++;
    }
    if (eCondId == eCond_UserEvent_IsSet3) {
        ucVarId2 = M_ucVarIdInterpret(p_stTree);
        p_stTree++;
    }
    if (ucEventIndex <= 7) {
        *_p_lValue = fn_b3dDataGetUserEventFlag(M_GetMSHandle(p_SuperObjPerso, 3dData), ucEventIndex, &stGlobalMatrix);
        if ((*_p_lValue != 0) && ((eCondId == eCond_UserEvent_IsSet2) || (eCondId == eCond_UserEvent_IsSet3))) {
            MAT_M_vGetTranslation(&stGlobalMatrix, &stPosition);
            M_Full_GetSetParam_p_stVertex(&stParam, &stPosition);
            if (fn_ucSetDsgVar(ucVarId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam) == C_INVALID_SET)
                *_p_lValue = 0;
        }
        if ((*_p_lValue != 0) && (eCondId == eCond_UserEvent_IsSet3)) {
            stSighting.xX = 0.0f;
            stSighting.xY = -1.0f;
            stSighting.xZ = 0.0f;
            MAT_fn_vApplyOnVector(&stSighting, &stGlobalMatrix, &stSighting);
            M_Full_GetSetParam_p_stVertex(&stParam, &stSighting);
            if (fn_ucSetDsgVar(ucVarId2, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam) == C_INVALID_SET)
                *_p_lValue = 0;
        }
    } else {
        *_p_lValue = 0;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAlw_IsMine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    struct tdstGetSetParam_   stParam;
    struct tdstEngineObject_ *hAlwaysObject;

    fn_vGetUltraOperatorPerso(
        fn_ucGetConditionUltraOperator(eCond_Alw_IsMine), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    hAlwaysObject = M_GetSetParam_p_stEngineObjValue(&stParam);

    *p_lValue = (hAlwaysObject != NULL && hAlwaysObject->h_StandardGame != NULL)
        ? (long)fn_ucIsAlwaysGeneratedByMe(
                     M_GetSetParam_p_stSupObjValue(&stParam), hNewSuperObjPerso)
        : 0;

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
    case eCond_IsInAlwaysActiveList:
        lValue = fn_bGetIfCharacterIsInAlwaysActiveCharacterList(hNewSuperObjPerso);
        break;
    case eCond_IsAlwaysActive:
        lValue = fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(hNewSuperObjPerso);
        break;
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInputCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    int lValue;
    struct tdstGetSetParam_ stParam;

    lValue = 0;
    eCondId = M_eCondIdInterpret(p_stTree - 1);
    switch (eCondId) {
    case eCond_IsAnActivePad:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lValue = IPT_fn_bIsValidJoystick(M_GetSetParam_lValue(&stParam));
        break;
    case eCond_IsMultitap:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lValue = 0;
        break;
    }
    *p_lValue = lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stScreenCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    int lValue;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    lValue = 0;
    switch (eCondId) {
    case eCond_IsWidescreen:
        lValue = 0;
        break;
    case eCond_EngineIsInPAL:
        lValue = 1;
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
    case eCond_SAV2_IsValid:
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
    case eCond_IsCinePlaying:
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

struct tdstNodeInterpret_ *__cdecl fn_p_stCustomBitsCond(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    enum tdeCondId_ eCondId = M_eCondIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    switch ( eCondId )
    {
    case eCond_IsCustomBitSet:
        {
            short wBit = (short)(M_GetSetParam_lValue(&stParam) - 1);
            if (wBit < 32)
                *p_lValue = (M_GetMSHandle(hNewSuperObjPerso,StandardGame)->ulCustomBits & (1 << wBit)) ? TRUE : FALSE;
            else
                *p_lValue = (M_GetMSHandle(hNewSuperObjPerso,StandardGame)->ulAICustomBits & (1 << (wBit - 32))) ? TRUE : FALSE;
        }
        break;

    case eCond_IsCurrentStateCustomBitSet:
        {
            unsigned long		ulMask;
            struct tdstState_*	h_State;

            ulMask  = (unsigned long)M_GetSetParam_CapsValue(&stParam);

            h_State = fn_h3dDataGetCurrentState(M_GetMSHandle(hNewSuperObjPerso,3dData));
            *p_lValue = ( (h_State && (fn_ucGetStateCustomBits(h_State) & ulMask)) ? TRUE : FALSE);
        }
        break;

    default:
        *p_lValue = FALSE;
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCollisionWP(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
	struct tdstGetSetParam_			stParam;
	struct HIE_tdstSuperObject_			*hPerso;
	struct WP_tdstWayPoint_*				hWP;
	struct MTH3D_tdstVector_			stPosWP;

	M_EvalNextParameter( &stParam );
	hPerso = (struct HIE_tdstSuperObject_ *) M_GetSetParam_p_stSupObjValue( &stParam );

	M_EvalNextParameter( &stParam );
	hWP = (struct WP_tdstWayPoint_*) M_GetSetParam_WayPointValue( &stParam );

	if ((hPerso==0) || (hWP==0))
	{
		*p_lValue=FALSE;
		return(p_stTree);
	}

	if (hWP->m_hSuperObject)
	{
		WP_fnv_WayPoint_ComputeLocation(hWP,&stPosWP);

		MTH3D_M_vSubVector(&stPosWP,&stPosWP,POS_fn_vGetTranslationVectorReadOnly(hPerso->hGlobalMatrix));
	}
	else

		MTH3D_M_vSubVector(&stPosWP,&hWP->m_stVertex, POS_fn_vGetTranslationVectorReadOnly(hPerso->hGlobalMatrix));

	if MTH_M_bGreaterZero(MTH_M_xSub(MTH3D_M_xSqrVector(&stPosWP),MTH_M_xSqr(hWP->m_xRadius)))
		*p_lValue=FALSE;
	else
		*p_lValue=TRUE;

    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stNullVector(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
  struct tdstGetSetParam_ stParam;
			struct MTH3D_tdstVector_ *p_stVector;

			M_EvalNextParameter(&stParam);
			p_stVector=&M_GetSetParam_stVectorValue(&stParam);

			*p_lValue = ( MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(p_stVector), AI_MTH_C_EpsilonPlus) && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(p_stVector), AI_MTH_C_EpsilonPlus) && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(p_stVector), AI_MTH_C_EpsilonPlus) )
			? TRUE
			: FALSE;
  return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stDummyCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    *p_lValue = 1;
    return p_stTree;
}

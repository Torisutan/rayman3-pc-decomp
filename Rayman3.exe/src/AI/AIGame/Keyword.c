#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "SVG.h"
#include "ago.h"

#define M_AIWarningErrorAndNeverStopForDebug(ErrorNum, ucOpenInfoWindow, szMytxt)\
 \
{ \
 if (ErrorNum > E_uwAIStartOfWarning) \
 { \
    Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, ErrorNum, C_lErmNoDebugData, ucOpenInfoWindow, C_ucNeverStopForDebug, szMytxt);\
	Erm_M_ClearLastError(C_ucErmDefaultChannel);\
 } \
 else \
 { \
    M_AIFatalError(E_uwAIFatalNotAFatalError);\
 } \
}

struct tdst_WhileInfo_ {
    struct tdstNodeInterpret_* Tree;
    struct tdstNodeInterpret_* TreeInit;
    struct tdstNodeInterpret_* TreeCondition;
};

struct tdst_WhileInfo_ a_stWhileInfo[50];

struct tdstNodeInterpret_ *__cdecl fn_p_stSkipThenElseParameter(struct tdstNodeInterpret_ *p_stTree, struct tdstNodeInterpret_ *p_stTreeInit);

char gcSimulateRelease = 1;
char gcSimulateNotU64 = 0;
int iNumWhile = 0;
unsigned char g_ucNRule;
struct tdstIntelligence_* g_p_stIntelligence;

__inline struct tdstNodeInterpret_* fn_p_stSkipNode(struct tdstNodeInterpret_* p_stNode, struct tdstNodeInterpret_* p_stStart)
{
    struct tdstNodeInterpret_* p_stNext;
    if (p_stNode->uwNodeToSkip)
        return p_stNode + p_stNode->uwNodeToSkip;
    p_stNext = fn_p_stSwapNextParameter(p_stStart);
    p_stNode->uwNodeToSkip = (unsigned short)(p_stNext - p_stNode);
    return p_stNext;
}

__inline struct tdstNodeInterpret_* fn_p_stSkipElseNode(struct tdstNodeInterpret_* p_stNode)
{
    struct tdstNodeInterpret_* p_stNext;
    if (p_stNode->uwNodeToSkip)
    {
        p_stNext = p_stNode;
        p_stNext += p_stNode->uwNodeToSkip;
        return p_stNext;
    }
    p_stNext = fn_p_stSwapNextParameter(p_stNode + 1);
    p_stNode->uwNodeToSkip = (unsigned short)(p_stNext - p_stNode);
    return p_stNext;
}

struct tdstNodeInterpret_* fn_p_stNoActionKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.p_stMacro = NULL;
    p_stValue->eType = E_vt_Action;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMeKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.p_stEngObjValue = (p_SuperObjPerso->ulTypeOfLinkedObject != 2) ? NULL : p_SuperObjPerso->hLinkedObject.p_stCharacter;
    p_stValue->eType = E_vt_Perso;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMainActorKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.p_stEngObjValue = (MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->ulTypeOfLinkedObject != 2) ? NULL : MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->hLinkedObject.p_stCharacter;
    p_stValue->eType = E_vt_Perso;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoInputKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    *(unsigned int *)&p_stValue->uDummy.uParam.xMask = 0;
    p_stValue->eType = E_vt_Button;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoSuperObjectKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hSuperObject = NULL;
    p_stValue->eType = E_vt_SuperObject;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoSOLinksWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hSOLinks = NULL;
    p_stValue->eType = E_vt_SOLinks;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoSoundEventKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.pSoundEvent = NULL;
    p_stValue->eType = E_vt_SoundEvent;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNobodyKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.p_stEngObjValue = NULL;
    p_stValue->eType = E_vt_Perso;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNowhereKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.m_hWayPoint = NULL;
    p_stValue->eType = E_vt_WayPoint;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEmptyTextKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hText = -1;
    p_stValue->eType = E_vt_Text;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCapsNullKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    *(unsigned int *)&p_stValue->uDummy.uParam.xMask = 0;
    p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoGraphKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hGraph = NULL;
    p_stValue->eType = E_vt_Graph;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoGMTKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hGameMaterial = NULL;
    p_stValue->eType = E_vt_GameMaterial;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoVMTKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hVisualMaterial = NULL;
    p_stValue->eType = E_vt_VisualMaterial;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stThenKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, p_stValue);
}

struct tdstNodeInterpret_* fn_p_stBeginWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, p_stValue);
}

struct tdstNodeInterpret_ *fn_p_stElseKeyWord(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    p_stTree--;
    return fn_p_stSkipThenElseParameter(p_stTree, p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stSkipThenElseParameter(struct tdstNodeInterpret_ *p_stTree, struct tdstNodeInterpret_ *p_stTreeInit)
{
	if(M_NodeToSkip(p_stTreeInit))
	{
		return (p_stTreeInit+M_NodeToSkip(p_stTreeInit));
	}
	else
	{
		p_stTree = fn_p_stSwapNextParameter(p_stTree + 1);
		M_NodeToSkip(p_stTreeInit)=(unsigned short) (p_stTree-p_stTreeInit);
	}
	return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stIfDebug(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeKeyWordId_	eKeyId=M_eKeyWordIdInterpret(p_stTree-1);

	p_SuperObjPerso=p_SuperObjPerso;
	p_stValue=p_stValue;

	if((eKeyId == eKeyWord_IfDebug) && (gcSimulateRelease))
	{
		p_stTree = fn_p_stSkipThenElseParameter(p_stTree-1, p_stTree-1);
	}

	M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

struct tdstNodeInterpret_ *fn_p_stIfNotU64(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeKeyWordId_	eKeyId=M_eKeyWordIdInterpret(p_stTree-1);

	p_SuperObjPerso=p_SuperObjPerso;
	p_stValue=p_stValue;

	if((eKeyId == eKeyWord_IfNotU64) && (gcSimulateNotU64))
	{
		p_stTree = fn_p_stSkipThenElseParameter(p_stTree-1, p_stTree-1);
	}

	M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stIfKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstNodeInterpret_	*p_stTreeInit=p_stTree-1;
    char				cMax;
    char				cInvert = 0;

    if(M_eKeyWordIdInterpret(p_stTreeInit) == eKeyWord_If)
    {
        M_EvalNextParameter(p_stValue);
    }
    else
    {
        switch(M_eKeyWordIdInterpret(p_stTreeInit))
        {
        case eKeyWord_IfNot2:
            cInvert = 1;
        case eKeyWord_If2:
            cMax = gcGlobAleat & 0x01;
            goto ComIf;
        case eKeyWord_IfNot4:
            cInvert = 1;
        case eKeyWord_If4:
            cMax = gcGlobAleat & 0x03;
            goto ComIf;
        case eKeyWord_IfNot8:
            cInvert = 1;
        case eKeyWord_If8:
            cMax = gcGlobAleat & 0x07;
            goto ComIf;
        case eKeyWord_IfNot16:
            cInvert = 1;
        case eKeyWord_If16:
            cMax = gcGlobAleat & 0x0F;
            goto ComIf;
        case eKeyWord_IfNot32:
            cInvert = 1;
        case eKeyWord_If32:
            cMax = gcGlobAleat & 0x1F;
            goto ComIf;
        case eKeyWord_IfNot64:
            cInvert = 1;
        case eKeyWord_If64:
            cMax = gcGlobAleat & 0x3F;
            goto ComIf;
            ComIf:
            if(cMax)
            {
                M_GetSetParam_lValue(p_stValue) = 0;
                p_stTree = fn_p_stSkipThenElseParameter(p_stTreeInit, p_stTree);
            }
            else
            {
                M_EvalNextParameter(p_stValue);
                if (cInvert)
                    M_GetSetParam_lValue(p_stValue) = M_GetSetParam_lValue(p_stValue) != 0 ? 0 : 1;
            }
            break;

        case eKeyWord_IfNot:
            M_EvalNextParameter(p_stValue);
            M_GetSetParam_lValue(p_stValue) = M_GetSetParam_lValue(p_stValue) != 0 ? 0 : 1;
            break;

        default:
            break;

        }
    }




    if (M_GetSetParam_lValue(p_stValue) != 0)
        {
        p_stTree++;
    }
    else
        {
        if (!M_IsTheEndOfTree(p_stTree))
            p_stTree = fn_p_stSkipThenElseParameter(p_stTree, p_stTreeInit);

        if (M_DepthInterpret(p_stTree) == M_DepthInterpret(p_stTreeInit))
        {
            if (   (M_GetTypeInterpret(p_stTree) == E_ti_KeyWord)
                && (M_eKeyWordIdInterpret(p_stTree) == eKeyWord_Else))
            {
                p_stTree++;
            }
        }
    }
    M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stSkipWhile(struct tdstNodeInterpret_* p_stTreeInit)
{
    struct tdstNodeInterpret_* p_stTree;
    int iLevel;

    iLevel = 0;
    p_stTree = p_stTreeInit;
    if (p_stTreeInit->uwNodeToSkip) return p_stTreeInit + p_stTreeInit->uwNodeToSkip;
    while (p_stTree->eType != 8)
    {
        if (p_stTree->eType == 0)
        {
            if (p_stTree->uDummy.uId.eKeyWordId == eKeyWord_While)
            {
                iLevel++;
            }
            else if (p_stTree->uDummy.uId.eKeyWordId == eKeyWord_EndWhile)
            {
                iLevel--;
                if (iLevel <= 0)
                {
                    p_stTree++;
                    break;
                }
            }
        }
        p_stTree++;
    }
    p_stTreeInit->uwNodeToSkip = p_stTree - p_stTreeInit;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstNodeInterpret_* p_stTreeInit = p_stTree - 1;
    struct tdstGetSetParam_ stValue = { 0 };
    struct tdst_WhileInfo_* p_stWhileInfo = &a_stWhileInfo[iNumWhile];

    p_stWhileInfo->TreeInit = p_stTreeInit;
    p_stWhileInfo->TreeCondition = p_stTree;
    M_EvalNextParameter(&stValue);
    if (!M_GetSetParam_lValue(&stValue)) return fn_p_stSkipWhile(p_stTreeInit);
    p_stWhileInfo->Tree = p_stTree;
    iNumWhile++;
    M_GetSetParam_lValue(p_stValue) = 0;
    p_stValue->eType = E_vt_MetaActionReturn;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEndWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stValue;
    struct tdst_WhileInfo_* p_stWhileInfo;

    if (iNumWhile == 0) return p_stTree;
    p_stWhileInfo = &a_stWhileInfo[iNumWhile - 1];
    fn_p_stEvalTree(p_SuperObjPerso, p_stWhileInfo->TreeCondition, &stValue);
    if (stValue.uDummy.uParam.lValue) return p_stWhileInfo->Tree;
    iNumWhile--;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEngineGotoKeyWord(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    char szForErrorString[200];
    struct tdstNodeInterpret_ *p_stTempTree;
    long lValue;

    M_EvalNextParameter(p_stValue);
    lValue = M_ReturnParam_lValue(p_stValue);

    M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);

    if (lValue == 0)
    {
        sprintf(szForErrorString,"parameter zero in %s", AI_M_szGetSuperObjectName(p_SuperObjPerso));
        M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningEngineGoto,C_ucErmOpenInfoWindow,szForErrorString);
    }
    else
        if (lValue < 0)
    {
        struct tdstNodeInterpret_ *p_stBeginTree = M_GetNodeInterpret(M_GetRuleN(g_p_stIntelligence, g_ucNRule));
        p_stTempTree = p_stTree+lValue;
        if (p_stTempTree < p_stBeginTree)
        {
            sprintf(szForErrorString,"out of interpret tree (negative) in %s", AI_M_szGetSuperObjectName(p_SuperObjPerso));
            M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningEngineGoto,C_ucErmOpenInfoWindow,szForErrorString);
        }
        else
            return p_stTempTree;
    }
    else

    {
        long i;
        p_stTempTree = p_stTree;
        for (i = 0; i < lValue; i++)
        {
            if (M_IsTheEndOfTree(p_stTempTree))
            {
                sprintf(szForErrorString,"out of interpret tree (positive) in %s", AI_M_szGetSuperObjectName(p_SuperObjPerso));
                M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningEngineGoto,C_ucErmOpenInfoWindow,szForErrorString);
                return p_stTree;
            }
            else
                p_stTempTree++;
        }
        return p_stTempTree;

    }
    return(p_stTree);
}

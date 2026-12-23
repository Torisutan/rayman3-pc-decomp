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

struct tdst_WhileInfo_ {
    struct tdstNodeInterpret_* Tree;
    struct tdstNodeInterpret_* TreeInit;
    struct tdstNodeInterpret_* TreeCondition;
};

struct tdst_WhileInfo_ a_stWhileInfo[50];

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

struct tdstNodeInterpret_* fn_p_stEndWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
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

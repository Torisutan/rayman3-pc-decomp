#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "IPT.h"
#include "MTH.h"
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

#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "COL.h"

short COL_g_xSelectedDepth;
short COL_g_xDepth;

static __inline void COL_fn_vInsertNodeSortedByT(struct COL_tdstOctreeNode_* p_stNode, float xT, struct COL_tdstOctreeNode_** d_pstSelectedNode, float* d_xSelectedT, short* p_xNumberOfSelectedNodes)
{
    short i;

    for (i = *p_xNumberOfSelectedNodes; i > 0 && xT < d_xSelectedT[i - 1]; i--)
    {
        if (i < 100)
        {
            d_pstSelectedNode[i] = d_pstSelectedNode[i - 1];
            d_xSelectedT[i] = d_xSelectedT[i - 1];
        }
    }
    if (i < 100)
    {
        d_pstSelectedNode[i] = p_stNode;
        d_xSelectedT[i] = xT;
        if (*p_xNumberOfSelectedNodes < 100)
            (*p_xNumberOfSelectedNodes)++;
    }
}

void COL_fn_vExploreRecursiveOctreeWithBox(struct COL_tdstOctreeNode_* p_stNodeToBeExplored, struct MTH3D_tdstVector_* p_stMinSituation, struct MTH3D_tdstVector_* p_stMaxSituation, struct COL_tdstOctreeNode_** d_pstSelectedNode, short* p_xNumberOfSelectedNodes)
{
    COL_g_xDepth++;

    if (INT_fn_bIntersectBoxWithBox(p_stMinSituation, p_stMaxSituation, &p_stNodeToBeExplored->stMinPart, &p_stNodeToBeExplored->stMaxPart))
    {
        if (p_stNodeToBeExplored->p_pstChildList)
        {
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[0], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[1], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[2], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[3], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[4], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[5], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[6], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithBox(p_stNodeToBeExplored->p_pstChildList[7], p_stMinSituation, p_stMaxSituation, d_pstSelectedNode, p_xNumberOfSelectedNodes);
        }
        else if (p_stNodeToBeExplored->d_xFaceIndexList)
        {
            if (*p_xNumberOfSelectedNodes < 100)
            {
                d_pstSelectedNode[*p_xNumberOfSelectedNodes] = p_stNodeToBeExplored;
                (*p_xNumberOfSelectedNodes)++;
                COL_g_xSelectedDepth = COL_g_xDepth;
            }
        }
    }

    COL_g_xDepth--;
}

void COL_fn_vExploreOctreeWithBox(struct COL_tdstOctree_* p_stOctree, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, struct COL_tdstOctreeNode_** d_pstSelectedNode, short* p_xNumberOfSelectedNodes)
{
    *p_xNumberOfSelectedNodes = 0;
    COL_g_xSelectedDepth = 0;
    COL_g_xDepth = 0;
    if (p_stOctree != NULL)
        COL_fn_vExploreRecursiveOctreeWithBox(p_stOctree->p_stOctreeRoot, p_stMinPoint, p_stMaxPoint, d_pstSelectedNode, p_xNumberOfSelectedNodes);
}

void COL_fn_vViewAndAddSelectedNode(struct COL_tdstOctreeNode_* p_stNodeToBeExplored,
                                    MTH_tdxReal         xT,
                                    struct COL_tdstOctreeNode_* *d_pstSelectedNode,
                                    MTH_tdxReal         *d_xSelectedT,
                                    ACP_tdxIndex        *p_xNumberOfSelectedNodes)
{
    ACP_tdxIndex xNodeIndex;

    xNodeIndex = *p_xNumberOfSelectedNodes;
    while ((0 < xNodeIndex) && (xT < d_xSelectedT[xNodeIndex-1]))
    {
        if (xNodeIndex < COL_C_xMaxSelectedNodes)
        {

            d_pstSelectedNode[xNodeIndex] = d_pstSelectedNode[xNodeIndex-1];
            d_xSelectedT[xNodeIndex] = d_xSelectedT[xNodeIndex-1];
        }
        xNodeIndex--;
    }

    if (xNodeIndex < COL_C_xMaxSelectedNodes)
    {

        d_pstSelectedNode[xNodeIndex] = p_stNodeToBeExplored;
        d_xSelectedT[xNodeIndex] = xT;
        if (*p_xNumberOfSelectedNodes < COL_C_xMaxSelectedNodes)
        {
            (*p_xNumberOfSelectedNodes)++;
        }
    }
}

void COL_fn_vExploreRecursiveOctreeWithSegment(struct COL_tdstOctreeNode_* p_stNodeToBeExplored,
                                               struct MTH3D_tdstVector_   *p_stVertexA,
                                               struct MTH3D_tdstVector_   *p_stVectAB,
                                               struct COL_tdstOctreeNode_* *d_pstSelectedNode,
                                               MTH_tdxReal        *d_xSelectedT,
                                               ACP_tdxIndex       *p_xNumberOfSelectedNodes)
{
    MTH_tdxReal xT;

    COL_g_xDepth++;

    if (INT_fn_bDetectIntersectSegmentWithBox(p_stVertexA, p_stVectAB,
                                              &(p_stNodeToBeExplored->stMinPart),
                                              &(p_stNodeToBeExplored->stMaxPart), &xT))
    {

        if (p_stNodeToBeExplored->p_pstChildList != NULL)
        {

            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMinYMinZMin], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMinYMinZMax], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMinYMaxZMin], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMinYMaxZMax], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMaxYMinZMin], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMaxYMinZMax], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMaxYMaxZMin], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
            COL_fn_vExploreRecursiveOctreeWithSegment(p_stNodeToBeExplored->p_pstChildList[COL_C_xXMaxYMaxZMax], p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
        }
        else
        {
            if (p_stNodeToBeExplored->d_xFaceIndexList != NULL)
            {

                COL_fn_vViewAndAddSelectedNode(p_stNodeToBeExplored, xT, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
                COL_g_xSelectedDepth = COL_g_xDepth;
            }
        }
    }
    COL_g_xDepth--;
}

void COL_fn_vExploreOctreeWithSegment(struct COL_tdstOctree_* p_stOctree, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstOctreeNode_** d_pstSelectedNode, float* d_xSelectedT, short* p_xNumberOfSelectedNodes)
{
    *p_xNumberOfSelectedNodes = 0;
    COL_g_xSelectedDepth = 0;
    COL_g_xDepth = 0;
    if (p_stOctree != NULL)
        COL_fn_vExploreRecursiveOctreeWithSegment(p_stOctree->p_stOctreeRoot, p_stVertexA, p_stVectAB, d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
}

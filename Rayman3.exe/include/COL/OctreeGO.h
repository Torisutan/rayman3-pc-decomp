#ifndef __COL_OCTREEGO_H__
#define __COL_OCTREEGO_H__

#include "MTH/MTH3d.h"

struct MTH3D_tdstVector_;

struct COL_tdstOctreeNode_ {
    struct MTH3D_tdstVector_ stMinPart;
    struct MTH3D_tdstVector_ stMaxPart;
    struct COL_tdstOctreeNode_** p_pstChildList;
    short* d_xFaceIndexList;
};

struct COL_tdstOctree_ {
    struct COL_tdstOctreeNode_* p_stOctreeRoot;
    short xNbFaces;
    unsigned short* d_xElementBasesTable;
    struct MTH3D_tdstVector_ stMinBoundingBox;
    struct MTH3D_tdstVector_ stMaxBoundingBox;
};

extern int* COL_g_d_lTaggedFacesTable;
extern int COL_g_lFacesTagCounter;
extern short COL_g_xDepth;
extern short COL_g_xSelectedDepth;
extern int COL_g_lFacesInList;
extern int COL_g_lMemory;
extern short COL_g_xFinalNodeCounter;
extern short COL_g_xNodeCounter;

void COL_fn_vExploreOctreeWithBox(struct COL_tdstOctree_* p_stOctree, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, struct COL_tdstOctreeNode_** d_pstSelectedNode, short* p_xNumberOfSelectedNodes);
void COL_fn_vExploreOctreeWithSegment(struct COL_tdstOctree_* p_stOctree, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstOctreeNode_** d_pstSelectedNode, float* d_xSelectedT, short* p_xNumberOfSelectedNodes);
void COL_fn_vExploreRecursiveOctreeWithBox(struct COL_tdstOctreeNode_* p_stNodeToBeExplored, struct MTH3D_tdstVector_* p_stMinSituation, struct MTH3D_tdstVector_* p_stMaxSituation, struct COL_tdstOctreeNode_** d_pstSelectedNode, short* p_xNumberOfSelectedNodes);
void COL_fn_vExploreRecursiveOctreeWithSegment(struct COL_tdstOctreeNode_* p_stNodeToBeExplored, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstOctreeNode_** d_pstSelectedNode, float* d_xSelectedT, short* p_xNumberOfSelectedNodes);

typedef unsigned char COL_tdxFaceIndex;
typedef unsigned short COL_tdxFaceIndexDouble;
#define COL_C_MaxIndex 0x0080
#define COL_C_OverflowIndex 0x8000
#define COL_C_xMaxSelectedNodes 100

#endif

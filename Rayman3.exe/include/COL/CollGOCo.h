#ifndef __COL_COLLGOCO_H__
#define __COL_COLLGOCO_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct COL_tdstCollideObject_;
struct COL_tdstElementAlignedBoxes_;
struct COL_tdstElementIndexedTriangles_;
struct COL_tdstElementSpheres_;
struct COL_tdstIndexedAlignedBox_;
struct COL_tdstIndexedSphere_;
struct COL_tdstOctreeNode_;
struct COL_tdstOctree_;
struct GMT_tdstGameMaterial_;
struct MTH3D_tdstVector_;

struct COL_tdstGVForCollision_ {
    struct MTH3D_tdstVector_* p_stVertex1;
    struct MTH3D_tdstVector_ stEdgeVector;
    struct MTH3D_tdstVector_* p_stVertex2;
    struct MTH3D_tdstVector_ stDinST0Point;
    float xDynamicRadius;
    struct MAT_tdstTransformation_* p_stStaticGeomObjMatrix;
    struct MTH3D_tdstVector_ stDinST1Point;
    struct MTH3D_tdstVector_ stDinST01Vector;
    struct GMT_tdstGameMaterial_* hDynamicMaterial;
    struct GMT_tdstGameMaterial_* hStaticMaterial;
    void* p_vParameter1;
    short sParameter2;
    struct COL_tdstCollideObject_* p_stStaticColObj;
    struct COL_tdstElementIndexedTriangles_* p_stStaticElementIndexedTriangles;
    unsigned int ulSelectedCollisionCases;
    short xStaticElementIndex;
    short xStaticIndexedTriangleIndex;
    struct COL_tdstIndexedSphere_* p_stDynamicIndexedSphere;
    struct COL_tdstOctree_* p_stOctree;
    unsigned char bStaticGeomObjHasNoTransformationMatrix;
    unsigned char bDynamicGeomObjHasZoomInsteadOfScale;
    struct COL_tdstCollideObject_* p_stDynamicColObj;
    struct MAT_tdstTransformation_* p_stT0DynamicGeomObjMatrix;
    struct MAT_tdstTransformation_* p_stT1DynamicGeomObjMatrix;
    struct MAT_tdstTransformation_ stInvMatrix;
    struct MAT_tdstTransformation_ stD2ST0TransformMatrix;
    struct MAT_tdstTransformation_ stD2ST1TransformMatrix;
    struct MAT_tdstTransformation_ stS2DT0TransformMatrix;
    struct MAT_tdstTransformation_ stS2DT1TransformMatrix;
    float xStaticScale;
    struct COL_tdstElementSpheres_* p_stDynamicElementSpheres;
    struct COL_tdstElementSpheres_* p_stStaticElementSpheres;
    int lBitsFieldOfIndexedSpheresInCollision;
    struct COL_tdstIndexedSphere_* p_stStaticIndexedSphere;
    struct MTH3D_tdstVector_ stSwapDinST0Point;
    struct MTH3D_tdstVector_* p_stDynamicCenter;
    struct MTH3D_tdstVector_* p_stStaticCenter;
    float xSwapRadius;
    unsigned char bUseEnlargeSphere;
    short xNumberOfSelectedNodes;
    struct COL_tdstOctreeNode_* aDEF_pstSelectedNode[100];
    float aDEF_xSelectedT[100];
    struct COL_tdstElementAlignedBoxes_* p_stDynamicElementAlignedBoxes;
    short xDynamicIndexedAlignedBoxIndex;
    struct COL_tdstIndexedAlignedBox_* p_stDynamicIndexedAlignedBox;
    struct MTH3D_tdstVector_* p_stDynamicMinPoint;
    struct MTH3D_tdstVector_* p_stDynamicMaxPoint;
    struct MTH3D_tdstVector_ stDinST0MaxPoint;
    struct MTH3D_tdstVector_ stDinST0MinPoint;
    struct MTH3D_tdstVector_ stDinST1MaxPoint;
    struct MTH3D_tdstVector_ stDinST1MinPoint;
    struct MTH3D_tdstVector_ a8_stDinST08VBox[8];
    struct MTH3D_tdstVector_ a8_stDinST18VBox[8];
    struct MTH3D_tdstVector_ a8_stDinST01Vect[8];
    short xStaticIndexedSphereIndex;
    struct COL_tdstElementAlignedBoxes_* p_stStaticElementAlignedBoxes;
    struct COL_tdstIndexedAlignedBox_* p_stStaticIndexedBox;
    struct MTH3D_tdstVector_* p_stStaticMinPoint;
    struct MTH3D_tdstVector_* p_stStaticMaxPoint;
    struct MTH3D_tdstVector_ StaticMinPoint;
    struct MTH3D_tdstVector_ StaticMaxPoint;
    struct MTH3D_tdstVector_ a8_stStatic8VBox[8];
};

extern struct COL_tdstGVForCollision_ COL_g_stGVForCol;
extern int COL_g_lMaxNumberOfCollisions;
extern int COL_g_lNbElementsInTable;
extern struct COL_tdstCollisionCase_* COL_g_stCollisionCaseReal;
extern int g_NbCollidedEdges;
extern struct {
    struct MTH3D_tdstVector_ A;
    struct MTH3D_tdstVector_ B;
    int Ind;
} g_aCollidedEdges[50];

int COL_fn_iNbCollidedEdges(void);
void COL_fn_vAddInStaticCollisionTable(float _xT, struct MTH3D_tdstVector_* _p_stTranslation, struct MTH3D_tdstVector_* _p_stHit, struct MTH3D_tdstVector_* _p_stNormal, struct GMT_tdstGameMaterial_* _hDynMat, struct GMT_tdstGameMaterial_* _hStatMat, ACP_tdxIndex _xDynamicGeomEntity, ACP_tdxIndex _xStaticGeomEntity, void* _p_vParameter1, short _sParameter2, struct MTH3D_tdstVector_* _p_stMovement, float _xSphereRadius, struct MTH3D_tdstVector_* _p_stEndPosition);
void COL_fn_vGetCollidedEgde(int Ind, struct MTH3D_tdstVector_* _pV1, struct MTH3D_tdstVector_* _pV2, int* i);
void COL_fn_vResetNbCollidedEdges(void);

#define COL_C_ulDynamicAllWithStaticAll 0x01FFFFFF
#define COL_C_ulDynamicEdgWithStaticEdg 0x00000100
#define COL_C_ulDynamicEdgWithStaticElt 0x00000600
#define COL_C_ulDynamicEltWithStaticEdg 0x00001800
#define COL_C_ulDynamicEltWithStaticElt 0x01FFE000
#define COL_C_ulDynamicEltWithStaticPts 0x000000F0
#define COL_C_ulDynamicSphWithStaticEdg 0x00000800
#define COL_C_ulDynamicSphWithStaticElt 0x001E0000
#define COL_C_ulDynamicSphWithStaticITr 0x00020000
#define COL_C_ulDynamicSphWithStaticSph 0x00080000
#define COL_C_xHighEdgeEntity   7
#define COL_C_xLowEdgeEntity    8
#define COL_C_xMaxNumberOfCollisions    75
#define COL_C_xNoEntity         99
#define COL_C_xSphereEntity     3
#define COL_C_xTriangleEntity   1

#endif

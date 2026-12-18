#ifndef __COL_CSSPHELT_H__
#define __COL_CSSPHELT_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct COL_tdstCollideObject_;
struct COL_tdstElementAlignedBoxes_;
struct COL_tdstElementIndexedTriangles_;
struct COL_tdstElementSpheres_;
struct COL_tdstIndexedAlignedBox_;
struct COL_tdstIndexedSphere_;
struct COL_tdstOctree_;
struct GMT_tdstGameMaterial_;
struct MAT_tdstTransformation_;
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
    int p_vParameter1;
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
    int aDEF_pstSelectedNode[100];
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

extern struct COL_tdstGVForCollision_* g_pstGV;
extern struct MTH3D_tdstVector_* COL_g_p_stEdgeNormalForNewComputations;

void MAT_fn_vApplyOnVertex(struct MTH3D_tdstVector_* VectDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* VectA);
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes(struct COL_tdstGVForCollision_* p_stGV, int* _aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
ACP_tdxBool COL_fn_bCollideStaticSphereWithStaticIndexedTriangle(struct COL_tdstGVForCollision_* p_stGV, short xIndex);
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vCollideStaticElementSpheresWithStaticElementIndexedTriangles(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vCollideStaticElementSpheresWithStaticElementSpheres(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vCollideStaticElementSpheresWithStaticElements(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vCollideStaticElementSpheresWithStaticOctree(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vCollideStaticSphereWithStaticAlignedBox(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vCollideStaticSphereWithStaticSphere(struct COL_tdstGVForCollision_* p_stGV);
void COL_fn_vEnlargeSphereIfNecessary(struct COL_tdstGVForCollision_* p_stGV);

#endif

#ifndef __COL_INTERSGO_H__
#define __COL_INTERSGO_H__

#include "acp_base.h"

struct COL_tdstCollideObject_;
struct GEO_tdstElementIndexedTriangles_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstDataOfElement_;
struct GLI_tdstMaterial_;
struct GMT_tdstGameMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct COL_tdstElementAlignedBoxes_ {
    struct COL_tdstIndexedAlignedBox_* d_stListOfAlignedBoxes;
    short xNbAlignedBoxes;
    short xIndexOfParallelBox;
};

struct COL_tdstElementIndexedTriangles_ {
    struct GMT_tdstGameMaterial_* hMaterial;
    struct COL_tdstTripledIndex_* d_stListOfFacesTripled;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    short xNbFaces;
    short xIndexOfParallelBox;
    struct GEO_tdstElementIndexedTriangles_* p_stGeometricElementForVisualisation;
    struct COL_tdstTripledIndex_* d_stListOfFacesEdges;
    struct MTH3D_tdstVector_* d_stListOfEdgesNormals;
    float* d_xListOfEdgesCoeff;
    short xNbEdges;
};

struct COL_tdstIndexedAlignedBox_ {
    short xMinPoint;
    short xMaxPoint;
    struct GMT_tdstGameMaterial_* hMaterial;
};

struct COL_tdstIndexedSphere_ {
    float xRadius;
    struct GMT_tdstGameMaterial_* hMaterial;
    short xCenterPoint;
};

struct COL_tdstTripledIndex_ {
    short a3_xIndex[3];
};

struct GEO_tdstIndexedAlignedBox_ {
    short xMinPoint;
    short xMaxPoint;
    struct GLI_tdstMaterial_* hVisualMaterial;
};

extern unsigned int g_xMask;
extern int* COL_g_d_lTaggedFacesTable;
extern int COL_g_lFacesTagCounter;

ACP_tdxBool INT_fn_bDetectIntersectGeomObjWithGeomObj(struct COL_tdstCollideObject_* p_stGeomObj1, struct MAT_tdstTransformation_* _p_stMatrix1, struct COL_tdstCollideObject_* p_stGeomObj2, struct MAT_tdstTransformation_* _p_stMatrix2, struct GMT_tdstGameMaterial_** _p_hMat1, struct GMT_tdstGameMaterial_** _p_hMat2);
unsigned char INT_fn_bDetectIntersectSegmentWithFaceOfCollideObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstCollideObject_* p_stGeomObj);
unsigned char INT_fn_bGetInclusionPointInCollideObject(struct MTH3D_tdstVector_* p_stPoint, struct COL_tdstCollideObject_* p_stGeomObj);
unsigned char INT_fn_bIntersectSegmentWithFaceOfCollideObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVertexB, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstCollideObject_* p_stGeomObj, short xNbMaxElements, short* p_xNbElements, struct GLI_tdstDataOfElement_* d_stDataOfElement);
ACP_tdxBool INT_fn_bIntersectSegmentWithFaceOfGeometricObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVertexB, struct MTH3D_tdstVector_* p_stVectAB, struct GEO_tdstGeometricObject_* p_stGeomObj, ACP_tdxIndex xNbMaxElements, short* p_xNbElements, struct GLI_tdstDataOfElement_* d_stDataOfElement);
void INT_fn_vViewAndAddFaceElementInList(ACP_tdxIndex xNbMaxElements, short* p_xNbElements, struct GLI_tdstDataOfElement_* d_stDataOfElement, struct MTH3D_tdstVector_* p_stVertexA, ACP_tdxBool bBack, struct MTH3D_tdstVector_* p_stHit, ACP_tdxIndex xElements, ACP_tdxIndex xDataElementIndex);

#endif

#ifndef __GEO_GEOOBJ_H__
#define __GEO_GEOOBJ_H__

#include "HDL.h"
#include "MTH/MTH3d.h"

struct GEO_tdstDoubledIndex_;
struct GEO_tdstEdge_;
struct GLI_tdstCamera_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GEO_tdstGeometricObject_ {
    struct MTH3D_tdstVector_* d_stListOfPoints;
    struct MTH3D_tdstVector_* d_stListOfPointsNormals;
    float** d_dfVertexTransparency;
    unsigned char ucUnknown0C;
    unsigned char ucUnknown0D;
    short* d_xListOfElementsTypes;
    void** d_stListOfElements;
    struct GEO_tdstEdge_* d_stListOfEdges;
    struct GEO_tdstParallelBox_* d_stListOfParallelBoxes;
    unsigned int ulType;
    short xNbPoints;
    short xNbElements;
    short xNbEdges;
    short xNbParallelBoxes;
    float xBoudingSphereRadius;
    struct MTH3D_tdstVector_ xBoudingSphereCenter;
    struct GEO_tdstDoubledIndex_* d_stListOfEdgesDI;
    short xNbEdgesDI;
    unsigned char ucUnknown42;
    unsigned char ucUnknown43;
    unsigned long ulUnknown44;
    int bUsedForShadowDrawing;
    int bUsedForShadowCreating;
    unsigned int bIsStatic;
    unsigned long ulUnknown54;
    unsigned long ulUnknown58;
};

struct GEO_tdstParallelBox_ {
    struct MTH3D_tdstVector_ stMinPoint;
    struct MTH3D_tdstVector_ stMaxPoint;
};

ACP_tdxBool GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj);
void GEO_vCreateTMPGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vTurnLookAt(struct GEO_tdstGeometricObject_* p_stObj, GLD_tdxHandleToViewportAttributes hVpt, struct GLI_tdstCamera_* _pstCameraFromPushBuffer, struct MAT_tdstTransformation_* p_stCurrentMatrix);
struct GEO_tdstParallelBox_* GEO_hGetParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xParallelBox);
void GEO_vCreateGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vCreateObjectListOfParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xNumberOfParallelBoxes);
void GEO_vEndModifyObject(ACP_tdxHandleOfObject hObject);
unsigned char GEO_vGetFaceSurfaceSpeed(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xFace, struct MTH3D_tdstVector_* p_vSpeed, int lMTIndex);
void GEO_vGetNormalOfGeometricObjectElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal);
void GEO_vGetPointOfObject(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_vInitGeometricObject(struct GEO_tdstGeometricObject_* p_stObjectToCreate, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vSetPointOfObject(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_xComputeIndexUsedByElements(struct GEO_tdstGeometricObject_* p_stObj);
ACP_tdxIndex GEO_xGetParallelBoxIndexOfElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xIndexElement);
void GEO_vComputeObjectParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xParallelBox);
void GEO_xComputeObjectNormals(struct GEO_tdstGeometricObject_* p_stObj);

#define C_lMaxVertexPerObject 5000
#define GEO_C_xNoParallelBox	((ACP_tdxIndex)-1)

#endif

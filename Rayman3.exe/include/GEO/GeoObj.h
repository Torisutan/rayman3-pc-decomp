#ifndef __GEO_GEOOBJ_H__
#define __GEO_GEOOBJ_H__

#include "acp_base.h"
#include "GEO/GEO_Ed/ElemEd.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct GEO_tdstColor_;
struct GEO_tdstEdge_;
struct GEO_tdstTripledIndex_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

struct ACP_tdst2DUVValues_ {
    float xU;
    float xV;
};

struct GEO_tdstDoubledIndex_ {
    short a2_xIndex[2];
};

struct GEO_tdstElementFaceMapDescriptors_ {
    short xNbFaces;
    struct GEO_tdstFaceMapTriangle_* d_stListOfFacesQuadrupled;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementIndexedTriangles_ {
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xNbFaces;
    short xNbElementUV;
    short xNbUVStages;
    struct GEO_tdstTripledIndex_* d_stListOfFacesTripled;
    struct GEO_tdstTripledIndex_* d_stListOfFacesTripledIndexUV;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    struct GEO_tdstTripledIndex_* d_stListOfFacesEdges;
    struct GEO_tdstTripledIndex_* d_stListOfFacesAdjacent;
    short* d_stListOfIndexUsedByThisElement;
    short xNumberOfIndexsUsed;
    short xIndexOfParallelBox;
    unsigned int glDisplayList;
    int p_xSpecialValue;
    unsigned char bVisibleInPortal;
    unsigned int pVertexArrays[4];
};

struct GEO_tdstElementTMeshes_ {
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xNbMeshAtoms;
    short xNbFaces;
    short xNbUV;
    int d_stListOfMeshAtoms;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    short xIndexOfParallelBox;
};

struct GEO_tdstFaceMapDescriptor_ {
    struct ACP_tdst2DUVValues_ stUVValues[3];
    struct GLI_tdstMaterial_* hVisualMaterial;
};

struct GEO_tdstFaceMapTriangle_ {
    struct GEO_tdstTripledIndex_ stFaceTripled;
    struct GEO_tdstFaceMapDescriptor_* hFaceMapDescriptor;
};

struct GEO_tdstGeometricObject_ {
    struct MTH3D_tdstVector_* d_stListOfPoints;
    struct MTH3D_tdstVector_* d_stListOfPointsNormals;
    int d_dfVertexTransparency;
    struct GEO_tdstColor_* d_stListOfPointsReceivedLightIntensity;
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
    struct MTH4D_tdstVector_ xBoudingSphereCenter;
    struct GEO_tdstDoubledIndex_* d_stListOfEdgesDI;
    short xNbEdgesDI;
    short xNbOctreeEdges;
    int bUsedForShadowDrawing;
    int bUsedForShadowCreating;
    int pSDC_Data;
    unsigned int bIsStatic;
    unsigned int glDisplayList;
    unsigned char bVTForSinus;
};

struct GEO_tdstParallelBox_ {
    struct MTH3D_tdstVector_ stMinPoint;
    struct MTH3D_tdstVector_ stMaxPoint;
};

void GLI_xGetMaterialTextureScrollingCoef(struct GLI_tdstMaterial_* hMaterial, int lUnused, int* p_bSwitch, float* p_fUSpeed, float* p_fVSpeed);
struct GEO_tdstParallelBox_* GEO_hGetParallelBox(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xParallelBox);
void GEO_vCreateElementIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short* p_hElement, ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, short xNbUVStages);
void GEO_vCreateGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vCreateObjectListOfParallelBox(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xNumberOfParallelBoxes);
void GEO_vEndModifyObject(struct GEO_tdstGeometricObject_* hObject);
unsigned char GEO_vGetFaceSurfaceSpeed(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xElement, ACP_tdxIndex xFace, struct MTH3D_tdstVector_* p_vSpeed, int lMTIndex);
void GEO_vGetNormalOfGeometricObjectElement(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal);
void GEO_vGetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_vInitGeometricObject(struct GEO_tdstGeometricObject_* p_stObjectToCreate, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vSetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_xComputeIndexUsedByElements(struct GEO_tdstGeometricObject_* p_stObj);
ACP_tdxIndex GEO_xGetParallelBoxIndexOfElement(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xIndexElement);
void GEO_xComputeObjectNormals(struct GEO_tdstGeometricObject_* p_stObj);

#endif

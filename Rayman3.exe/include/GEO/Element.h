#ifndef __GEO_ELEMENT_H__
#define __GEO_ELEMENT_H__

#include "GEO/Fmd.h"
#include "HDL.h"
#include "MTH/MTH2d.h"
#include "MTH/MTH3d.h"

struct ACP_tdst2DUVValues_;
struct GEO_tdstColor_;
struct GEO_tdstFaceMapDescriptor_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstSprite_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

struct GEO_tdstDoubledIndex_ {
    short a2_xIndex[2];
};

struct GEO_tdstElementAlignedBoxes_ {
    struct GEO_tdstIndexedAlignedBox_* d_stListOfAlignedBoxes;
    short xNbAlignedBoxes;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementCones_ {
    struct GEO_tdstIndexedCone_* d_stListOfCones;
    short xNbCones;
    short xIndexOfParallelBox;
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
    int p_xSpecialValue;
    unsigned char bVisibleInPortal;
    unsigned char ucUnknown31;
    short xUnknown32;
    unsigned long a2_ulUnknown34[2];
    short xUnknown3C;
    short xUnknown3E;
    unsigned long a2_ulUnknown40[2];
    unsigned long ulUnknown48;
    long lUnknown4C;
};

struct GEO_tdstElementLines_ {
    float xThickness;
    struct GEO_tdstDoubledIndex_* d_stListOfLineIndex;
    struct GLI_tdstMaterial_** d_hListOfLinesVisualMaterial;
    struct GEO_tdstColor_* d_stListOfLinesReceivedLightIntensity;
    short xNbLines;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementPoints_ {
    float xFatness;
    int d_xListOfPointIndex;
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xNbPoints;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementSpheres_ {
    struct GEO_tdstIndexedSphere_* d_stListOfSpheres;
    short xNbSpheres;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementSprite_ {
    struct GEO_tdstIndexedSprite_* d_stListOfSprites;
    short xNbSprites;
    short xIndexOfParallelBox;
    char cFastDraw;
    int p_stOwnerObject;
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

struct GEO_tdstTripledIndex_ {
    short a3_xIndex[3];
};

struct GEO_tdstFaceMapTriangle_ {
    struct GEO_tdstTripledIndex_ stFaceTripled;
    struct GEO_tdstFaceMapDescriptor_* hFaceMapDescriptor;
};

struct GEO_tdstIndexedAlignedBox_ {
    short xMinPoint;
    short xMaxPoint;
    struct GLI_tdstMaterial_* hVisualMaterial;
};

struct GEO_tdstIndexedCone_ {
    short xTopPoint;
    short xBasePoint;
    float xBaseRadius;
    struct GLI_tdstMaterial_* hVisualMaterial;
};

struct GEO_tdstIndexedSphere_ {
    float xRadius;
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xCenterPoint;
};

struct GEO_tdstIndexedSprite_ {
    struct GEO_tdstSprite_* hSprite;
    struct MTH2D_tdstVector_ stSize;
    struct MTH3D_tdstVector_ stAxe;
    struct ACP_tdst2DUVValues_ stUVpos;
    struct ACP_tdst2DUVValues_ stUVsize;
    short xCenterPoint;
};

extern unsigned char g_ucGEOModuleId;

struct GEO_tdstElementIndexedTriangles_* GEO_p_stAllocElementIndexedTriangles(ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, short xNbUVStages);
void GEO_vCreateElementCones(ACP_tdxHandleOfObject hObject, short* p_hElement, ACP_tdxIndex xNbCones);
void GEO_vCreateElementSpheres(ACP_tdxHandleOfObject hObject, short* p_hElement, ACP_tdxIndex xNbSpheres);
void GEO_vSetCenterPointOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, ACP_tdxIndex xIndexOfPoint);
void GEO_vSetPointsOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, ACP_tdxIndex xTopPoint, ACP_tdxIndex xBasePoint);
void GEO_vSetRadiusOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, float xRadius);
void GEO_vSetRadiusOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, float xRadius);
void GEO_vSetVisualMaterialOfIndexedCone(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfCone, struct GLI_tdstMaterial_* hVisualMaterial);
void GEO_vSetVisualMaterialOfIndexedSphere(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfSphere, struct GLI_tdstMaterial_* hVisualMaterial);
int GEO_lGetIndexedTriangleNbFaces(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement);
void GEO_vGetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3);
void GEO_vSetIndexedUVOfFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xUV1, ACP_tdxIndex xUV2, ACP_tdxIndex xUV3);
void GEO_vSetUVOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfUV, struct ACP_tdst2DUVValues_* p_stUV);
void GEO_vSetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xPoint1, ACP_tdxIndex xPoint2, ACP_tdxIndex xPoint3);
void GEO_vCreateElementIndexedTriangles(ACP_tdxHandleOfObject hObject, short* p_hElement, ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, short xNbUVStages);

#define GEO_C_xElementAlignedBoxes        8
#define GEO_C_xElementCones								9
#define GEO_C_xElementFaceMapDescriptors  2
#define GEO_C_xElementIndexedTriangles		1
#define GEO_C_xElementLines								6
#define GEO_C_xElementNULL								0
#define GEO_C_xElementPoints							5
#define GEO_C_xElementSpheres             7
#define GEO_C_xElementSprites							3
#define GEO_C_xElementTMeshes							4

#endif

#ifndef __GEO_GEO_ED_GEOOBJED_H__
#define __GEO_GEO_ED_GEOOBJED_H__

#include "acp_base.h"
#include "HDL.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct GEO_tdstColor_;
struct GEO_tdstParallelBox_;
struct GLI_tdstCamera_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GEO_tdstDoubledIndex_ {
    short a2_xIndex[2];
};

struct GEO_tdstEdge_ {
    short xPoints[2];
    struct MTH3D_tdstVector_ st_VectorPoints[2];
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

ACP_tdxBool GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj);
void GEO_fn_vComputeBoundingSphereOfTwoSpheres(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, float* _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, float _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter, float _xSecondSphereRadius);
struct GEO_tdstGeometricObject_* GEO_hAllocTMPGeometricObject(short xNbPoints, short xNbElements);
void GEO_vCreateTMPGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vCreateTMPGeometricObjectWithEdges(struct GEO_tdstGeometricObject_** p_hObject, short xNbPoints, short xNbElements, short xNbEdges);
void GEO_vTurnLookAt(struct GEO_tdstGeometricObject_* p_stObj, GLD_tdxHandleToViewportAttributes hVpt, struct GLI_tdstCamera_* _pstCameraFromPushBuffer, struct MAT_tdstTransformation_* p_stCurrentMatrix);

#endif

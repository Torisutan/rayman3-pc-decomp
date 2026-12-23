#ifndef __GEO_ELEMENT_H__
#define __GEO_ELEMENT_H__

#include "acp_base.h"
#include "HDL.h"

struct GEO_tdstElementIndexedTriangles_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstMaterial_;

struct GEO_tdstElementCones_ {
    struct GEO_tdstIndexedCone_* d_stListOfCones;
    short xNbCones;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementSpheres_ {
    struct GEO_tdstIndexedSphere_* d_stListOfSpheres;
    short xNbSpheres;
    short xIndexOfParallelBox;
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
float GEO_xGetZFar(void);

#define GEO_C_xElementAlignedBoxes        8
#define GEO_C_xElementCones								9
#define GEO_C_xElementIndexedTriangles		1
#define GEO_C_xElementNULL								0
#define GEO_C_xElementSpheres             7

#endif

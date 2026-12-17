#ifndef __GEO_ELEMENT_H__
#define __GEO_ELEMENT_H__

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

struct GEO_tdstElementIndexedTriangles_* GEO_p_stAllocElementIndexedTriangles(short xNbFaces, short xNbElementUV, short xNbUVStages);
void GEO_vCreateElementCones(struct GEO_tdstGeometricObject_* hObject, short* p_hElement, short xNbCones);
void GEO_vCreateElementSpheres(struct GEO_tdstGeometricObject_* hObject, short* p_hElement, short xNbSpheres);
void GEO_vSetCenterPointOfIndexedSphere(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfSphere, short xIndexOfPoint);
void GEO_vSetPointsOfIndexedCone(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfCone, short xTopPoint, short xBasePoint);
void GEO_vSetRadiusOfIndexedCone(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfCone, float xRadius);
void GEO_vSetRadiusOfIndexedSphere(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfSphere, float xRadius);
void GEO_vSetVisualMaterialOfIndexedCone(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfCone, struct GLI_tdstMaterial_* hVisualMaterial);
void GEO_vSetVisualMaterialOfIndexedSphere(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfSphere, struct GLI_tdstMaterial_* hVisualMaterial);
float GEO_xGetZFar(void);

#endif

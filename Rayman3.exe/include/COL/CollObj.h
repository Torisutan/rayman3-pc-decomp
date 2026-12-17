#ifndef __COL_COLLOBJ_H__
#define __COL_COLLOBJ_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct COL_tdstIndexedSphere_;
struct COL_tdstOctree_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstVector_;

struct COL_tdstCollideObject_ {
    short xNbPoints;
    short xNbElements;
    short xNbParallelBoxes;
    struct MTH3D_tdstVector_* d_stListOfPoints;
    short* d_xListOfElementsTypes;
    void** d_stListOfElements;
    struct COL_tdstOctree_* p_stOctree;
    struct COL_tdstParallelBox_* d_stListOfParallelBoxes;
    float xBoudingSphereRadius;
    struct MTH4D_tdstVector_ xBoudingSphereCenter;
};

struct COL_tdstElementSpheres_ {
    struct COL_tdstIndexedSphere_* d_stListOfSpheres;
    short xNbSpheres;
    short xIndexOfParallelBox;
};

struct COL_tdstParallelBox_ {
    struct MTH3D_tdstVector_ stMinPoint;
    struct MTH3D_tdstVector_ stMaxPoint;
};

struct COL_tdstCollideObject_* COL_fn_hTransformTableOfObjectInOneObjectForGAM(struct COL_tdstCollideObject_* _hGeoObj, struct COL_tdstCollideObject_** a_hTableOfGeoObj, short xNbOfObjects);
struct MTH3D_tdstVector_* COL_fn_pGetMaxPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox);
struct MTH3D_tdstVector_* COL_fn_pGetMinPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox);
void COL_fn_vAddObjectToSphere(struct COL_tdstCollideObject_* _hGeometricObject, struct MTH4D_tdstVector_* _p_stSphereCenter, float* _p_xSphereRadius);
void COL_fn_vComputeBoundingSphereOfOneSphereAndOnePoint(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, float* _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, float _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter);
void COL_fn_vComputeBoundingSphereOfTwoSpheres(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, float* _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, float _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter, float _xSecondSphereRadius);
void COL_fn_vGetInfoFromGeometricSphere(struct MTH3D_tdstVector_* _p_stSphereCenter, float* _p_xSphereRadius, struct COL_tdstCollideObject_* _hBoundingVolume);
void COL_fn_vUpdateMinMaxBoxWithPoint(struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, struct MTH3D_tdstVector_* p_stPoint);
void COL_vComputeObjectParallelBox(struct COL_tdstCollideObject_* hObject, short xParallelBox);
void COL_vCreateCollideObject(struct COL_tdstCollideObject_** p_hObject, short xNbPoints, short xNbElements);
void COL_vCreateObjectListOfParallelBox(struct COL_tdstCollideObject_* hObject, short xNumberOfParallelBoxes);
void COL_vEndModifyObject(struct COL_tdstCollideObject_* hObject);
void COL_vGetNormalOfGeometricObjectElement(struct COL_tdstCollideObject_* hObject, short xElementIndex, short xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal);
void COL_vGetPointOfObject(struct COL_tdstCollideObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint);
void COL_vSetPointOfObject(struct COL_tdstCollideObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint);
short COL_xGetCollideObjectNumberOfElementsMax(struct COL_tdstCollideObject_* hObject);
short COL_xGetCollideObjectNumberOfPoints(struct COL_tdstCollideObject_* hObject);
short COL_xGetElementType(struct COL_tdstCollideObject_* hObject, short xElement);
short COL_xGetParallelBoxIndexOfElement(struct COL_tdstCollideObject_* hObject, short xIndexElement);

#endif

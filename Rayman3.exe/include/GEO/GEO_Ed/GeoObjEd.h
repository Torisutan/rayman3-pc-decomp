#ifndef __GEO_GEO_ED_GEOOBJED_H__
#define __GEO_GEO_ED_GEOOBJED_H__

#include "MTH/MTH3d.h"
#include "acp_base.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GEO_tdstEdge_ {
    short xPoints[2];
    struct MTH3D_tdstVector_ st_VectorPoints[2];
};

ACP_tdxBool GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj);
void GEO_fn_vComputeBoundingSphereOfTwoSpheres(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, float* _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, float _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter, float _xSecondSphereRadius);
struct GEO_tdstGeometricObject_* GEO_hAllocTMPGeometricObject(short xNbPoints, short xNbElements);
void GEO_vCreateTMPGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vCreateTMPGeometricObjectWithEdges(struct GEO_tdstGeometricObject_** p_hObject, short xNbPoints, short xNbElements, short xNbEdges);
void GEO_vTurnLookAt(struct GEO_tdstGeometricObject_* p_stObj, struct GLD_tdstViewportAttributes_* hVpt, struct GLI_tdstCamera_* _pstCameraFromPushBuffer, struct MAT_tdstTransformation_* p_stCurrentMatrix);

#endif

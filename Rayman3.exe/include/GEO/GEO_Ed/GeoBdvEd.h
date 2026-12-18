#ifndef __GEO_GEO_ED_GEOBDVED_H__
#define __GEO_GEO_ED_GEOBDVED_H__

#include "acp_base.h"

struct GEO_tdstGeometricObject_;
struct MTH3D_tdstVector_;

#define MTH_SQR2_TO(_result, _x, _y) \
    _result = _x * _x + _y * _y;

void GEO_fn_vAddObjectToSphere(struct GEO_tdstGeometricObject_* _hGeometricObject, struct MTH3D_tdstVector_* _p_stSphereCenter, float* _p_xSphereRadius);
void GEO_fn_vComputeBoundingSphereOfOneSphereAndOnePoint(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, float* _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, float _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter);
void GEO_vSetFaceOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xPoint1, ACP_tdxIndex xPoint2, ACP_tdxIndex xPoint3);

#endif

#ifndef __SPO_HIEPICK_H__
#define __SPO_HIEPICK_H__

#include "PIC/Pick_st.h"
#include "acp_base.h"

struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct GMT_tdstCollideMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct HIE_tdstPickInfo_ {
    struct HIE_tdstSuperObject_* hSprObject;
    struct GEO_tdstGeometricObject_* hGeoObject;
    struct COL_tdstCollideObject_* hCollideObject;
    struct PIC_tdstPickedObject_ stPickedObject;
};

ACP_tdxBool HIE_bDetectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj);
ACP_tdxBool HIE_bIntersectSegmentWithFirstSuperObject(struct MTH3D_tdstVector_* _p_stVertexA, struct MTH3D_tdstVector_* _p_stVectAB, struct HIE_tdstSuperObject_* hSprObj, struct MTH3D_tdstVector_* _p_stHit, struct MTH3D_tdstVector_* _p_stNormal, struct HIE_tdstSuperObject_** _p_hSprObjHit, struct GMT_tdstCollideMaterial_** _p_hColMat);
char HIE_cDetectObjectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj, char cTypeOfSearch, int* a_lHandleOnResult, short* p_NbOfObjectsFound);

#define HIE_C_DepthPickingObjects 3

#endif

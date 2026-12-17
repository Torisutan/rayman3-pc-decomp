#ifndef __PO_SPECIF_PHOBJS_H__
#define __PO_SPECIF_PHOBJS_H__

#include "COL.h"

struct COL_tdstBoundingSphere_;
struct COL_tdstCollideObject_;
struct GEO_tdstVisualSet_;
struct MTH3D_tdstVector_;
struct tdstPhysicalCollSet_;

enum PIC_tdeModePicking_ {
    PIC_C_ModePickingFace = 0,
    PIC_C_ModePickingEdge = 1,
    PIC_C_ModePickingPoint = 2,
};

struct PIC_tdstPickedObject_ {
    enum PIC_tdeModePicking_ xModePicking;
    short xNbElements;
    struct GLI_tdstDataOfElement_ aDEF_stDataOfElement[3];
};

struct PO_tdstPhysicalObject_ {
    struct GEO_tdstVisualSet_* _hVisualSet;
    struct tdstPhysicalCollSet_* _hCollideSet;
    struct COL_tdstBoundingSphere_* _hVisualBoundingVolume;
    struct COL_tdstBoundingSphere_* _hCollideBoundingVolume;
};

int PIC_bIntersectSegmentWithCollideObject(struct MTH3D_tdstVector_* p_stCameraPos, struct MTH3D_tdstVector_* p_stVertex12, struct COL_tdstCollideObject_* p_stObject, struct PIC_tdstPickedObject_* p_stPickedObject);
struct tdstPhysicalCollSet_* PO_fn_hGetCollideSet(struct PO_tdstPhysicalObject_* _hPhysicalObject);

#endif

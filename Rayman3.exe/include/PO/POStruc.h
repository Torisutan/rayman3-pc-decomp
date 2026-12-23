#ifndef __PO_POSTRUC_H__
#define __PO_POSTRUC_H__

struct COL_tdstBoundingSphere_;
struct GEO_tdstVisualSet_;
struct tdstPhysicalCollSet_;

struct PO_tdstPhysicalObject_ {
    struct GEO_tdstVisualSet_* _hVisualSet;
    struct tdstPhysicalCollSet_* _hCollideSet;
    struct COL_tdstBoundingSphere_* _hVisualBoundingVolume;
    struct COL_tdstBoundingSphere_* _hCollideBoundingVolume;
};

#endif

#ifndef __PO_SPECIF_PHOBJS_H__
#define __PO_SPECIF_PHOBJS_H__

struct COL_tdstCollideObject_;
struct MTH3D_tdstVector_;
struct PIC_tdstPickedObject_;

int PIC_bIntersectSegmentWithCollideObject(struct MTH3D_tdstVector_* p_stCameraPos, struct MTH3D_tdstVector_* p_stVertex12, struct COL_tdstCollideObject_* p_stObject, struct PIC_tdstPickedObject_* p_stPickedObject);

#endif

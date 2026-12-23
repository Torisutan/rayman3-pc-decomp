#ifndef __PO_POPROTO_H__
#define __PO_POPROTO_H__

struct GEO_tdstVisualSet_;
struct PO_tdstPhysicalObject_;
struct tdstPhysicalCollSet_;

struct tdstPhysicalCollSet_* PO_fn_hGetCollideSet(struct PO_tdstPhysicalObject_* _hPhysicalObject);
struct GEO_tdstVisualSet_* PO_fn_hGetVisualSet(struct PO_tdstPhysicalObject_* _hPhysicalObject);

#endif

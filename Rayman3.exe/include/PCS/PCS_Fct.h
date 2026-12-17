#ifndef __PCS_PCS_FCT_H__
#define __PCS_PCS_FCT_H__

struct COL_tdstCollideObject_;
struct tdstPhysicalCollSet_;

struct COL_tdstCollideObject_* PCS_fn_hGetGeoObjOfPhysicalCollSet(unsigned char ucZoneType, struct tdstPhysicalCollSet_* _hPhyCollSet);

#endif

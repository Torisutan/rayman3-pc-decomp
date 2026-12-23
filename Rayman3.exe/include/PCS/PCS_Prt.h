#ifndef __PCS_PCS_PRT_H__
#define __PCS_PCS_PRT_H__

struct COL_tdstCollideObject_;
struct tdstPhysicalCollSet_;

struct COL_tdstCollideObject_* PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPCS);
struct COL_tdstCollideObject_* PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet);
struct COL_tdstCollideObject_* PCS_fn_hGetZddGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet);

#endif

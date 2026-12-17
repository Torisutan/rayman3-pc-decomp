#ifndef __MOR_SPECIF_DUPOBJMP_H__
#define __MOR_SPECIF_DUPOBJMP_H__

struct GEO_tdstGeometricObject_;
struct PO_tdstPhysicalObject_;

void GLI_DRV_vFreeVertexBuffersForElementsInObject(struct GEO_tdstGeometricObject_* pObj, int lFlag);
void MOR_fn_vDeleteGeometricObject(struct GEO_tdstGeometricObject_** p_hObj);
void MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_* _pPhysicalObject);

#endif

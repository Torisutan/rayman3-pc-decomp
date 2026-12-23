#ifndef __SCT_SECTMIR_H__
#define __SCT_SECTMIR_H__

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;

struct SECT_tdstListOfSOSectorsInGraphicInteraction_ {
    short wLevelOfDetail;
    char cDisplayMode;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hNextBrotherSLk;
};

void SCT_fn_vDoPreClippingForPortal(struct HIE_tdstSuperObject_* _hSector);
void SCT_fn_vFindAllMirrorsInVisibleSector(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, struct HIE_tdstSuperObject_** p_hHandleOfMirror, struct GEO_tdstGeometricObject_** p_hHandleOfGometricMirror, struct HIE_tdstSuperObject_** p_hSectorOfMirror, short* p_shNbOfMirrors);
void SCT_fn_vInitMaterialForGoThrough(void);
void SCT_fn_vInitMirrorFlagForAllSectors(struct HIE_tdstSuperObject_* _hStaticRoot);
void SCT_fn_vPreClippingForOnePortal(struct HIE_tdstSuperObject_* _hIPOMirror);
int fn_iZCompare(void* arg1, void* arg2);

#endif

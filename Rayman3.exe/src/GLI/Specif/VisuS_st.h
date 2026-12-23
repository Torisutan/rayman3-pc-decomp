#ifndef __GLI_SPECIF_VISUS_ST_H__
#define __GLI_SPECIF_VISUS_ST_H__

struct GEO_tdstGeometricObject_;
struct MOR_stMorphObject_;

struct GEO_tdstVisualSet_ {
    float xLastDistance;
    short xNbLodDefinitions;
    short xType;
    int d_xThresholdsTable;
    union GEO_tduVSObject_* d_p_stLodDefinitions;
    int d_hRLI;
    int lNumberOfRLI;
};

union GEO_tduVSObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct MOR_stMorphObject_* p_stMorphObject;
};

#endif

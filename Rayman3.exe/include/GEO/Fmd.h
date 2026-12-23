#ifndef __GEO_FMD_H__
#define __GEO_FMD_H__

struct GLI_tdstMaterial_;

struct ACP_tdst2DUVValues_ {
    float xU;
    float xV;
};

struct GEO_tdstFaceMapDescriptor_ {
    struct ACP_tdst2DUVValues_ stUVValues[3];
    struct GLI_tdstMaterial_* hVisualMaterial;
};

#endif

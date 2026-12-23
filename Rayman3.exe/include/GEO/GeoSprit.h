#ifndef __GEO_GEOSPRIT_H__
#define __GEO_GEOSPRIT_H__

struct GLI_tdstMaterial_;
struct MTH2D_tdstVector_;

struct GEO_tdstSprite_ {
    short xNbSprites;
    int d_xSpriteDrawMode;
    int d_xThresholds;
    struct MTH2D_tdstVector_* d_xSizeOfSprite;
    struct MTH2D_tdstVector_* d_xDisplacementOfSprite;
    struct GLI_tdstMaterial_** d_hVisualMaterial;
};

#endif

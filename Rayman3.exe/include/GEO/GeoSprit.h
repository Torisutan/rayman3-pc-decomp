#ifndef __GEO_GEOSPRIT_H__
#define __GEO_GEOSPRIT_H__

struct GLI_tdstMaterial_;
struct MTH2D_tdstVector_;

struct GEO_tdstSprite_ {
    short xNbSprites;
    short* d_xSpriteDrawMode;
    float* d_xThresholds;
    struct MTH2D_tdstVector_* d_xSizeOfSprite;
    struct MTH2D_tdstVector_* d_xDisplacementOfSprite;
    struct GLI_tdstMaterial_** d_hVisualMaterial;
};

#define GEO_C_lSpriteDrawDisable       4
#define GEO_C_lSpriteDrawMode2DRotativ 2
#define GEO_C_lSpriteDrawMode2DScaled  1

#endif

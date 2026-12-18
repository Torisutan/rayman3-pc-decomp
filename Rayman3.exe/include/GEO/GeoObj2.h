#ifndef __GEO_GEOOBJ2_H__
#define __GEO_GEOOBJ2_H__

#include "acp_base.h"
#include "MTH/MTH3d.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH2d.h"

struct GEO_tdstColor_;
struct GEO_tdstDoubledIndex_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstIndexedAlignedBox_;
struct GLI_tdstMaterial_;
struct MTH2D_tdstVector_;

struct GEO_tdstElementAlignedBoxes_ {
    struct GEO_tdstIndexedAlignedBox_* d_stListOfAlignedBoxes;
    short xNbAlignedBoxes;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementLines_ {
    float xThickness;
    struct GEO_tdstDoubledIndex_* d_stListOfLineIndex;
    struct GLI_tdstMaterial_** d_hListOfLinesVisualMaterial;
    struct GEO_tdstColor_* d_stListOfLinesReceivedLightIntensity;
    short xNbLines;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementPoints_ {
    float xFatness;
    int d_xListOfPointIndex;
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xNbPoints;
    short xIndexOfParallelBox;
};

struct GEO_tdstElementSprite_ {
    struct GEO_tdstIndexedSprite_* d_stListOfSprites;
    short xNbSprites;
    short xIndexOfParallelBox;
    char cFastDraw;
    int p_stOwnerObject;
};

struct GEO_tdstIndexedSprite_ {
    struct GEO_tdstSprite_* hSprite;
    struct MTH2D_tdstVector_ stSize;
    struct MTH3D_tdstVector_ stAxe;
    struct ACP_tdst2DUVValues_ stUVpos;
    struct ACP_tdst2DUVValues_ stUVsize;
    short xCenterPoint;
};

struct GEO_tdstSprite_ {
    short xNbSprites;
    int d_xSpriteDrawMode;
    int d_xThresholds;
    struct MTH2D_tdstVector_* d_xSizeOfSprite;
    struct MTH2D_tdstVector_* d_xDisplacementOfSprite;
    struct GLI_tdstMaterial_** d_hVisualMaterial;
};

void GEO_vComputeObjectParallelBox(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xParallelBox);

#endif

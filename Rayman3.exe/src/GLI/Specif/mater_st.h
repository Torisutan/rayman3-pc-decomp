#ifndef __GLI_SPECIF_MATER_ST_H__
#define __GLI_SPECIF_MATER_ST_H__

#include "GEO/color.h"

struct GLI_tdstTexture_;

struct GLI_tdstAnimatedTextureNode_ {
    struct GLI_tdstTexture_* p_stTexture;
    float xDisplayTime;
    struct GLI_tdstAnimatedTextureNode_* p_stNextDisplayNode;
};

struct GLI_tdstMultiMaterial_ {
    struct GLI_tdstTexture_* pst_Texture;
    unsigned char c_Operator;
    unsigned char c_ColorOperator;
    unsigned char c_UVSource;
    unsigned char c_Flags;
    unsigned long ulTextureProperties;
    float a2_fStaticTrans[2];
    float a2_fSpeedTrans[2];
    float a2_fSpeedRot[2];
    float a2_fSpeedRot2[2];
    float a2_fDynamicTrans[2];
    float a2_fDynamicRot[2];
    float fScaleU;
    float fScaleV;
    unsigned long ulSetMaterialFunction;
};

struct GLI_tdstMaterial_ {
    unsigned long ulMaterialType;
    struct GEO_tdstColor_ stAmbient;
    struct GEO_tdstColor_ stDiffuse;
    struct GEO_tdstColor_ stSpecular;
    struct GEO_tdstColor_ stColor;
    unsigned long dwActualRefreshNumber;
    struct GLI_tdstAnimatedTextureNode_* p_stFistAnimatedTExtureNode;
    struct GLI_tdstAnimatedTextureNode_* p_stActualAnimatedTExtureNode;
    unsigned short uwNumberOfDisplayNode;
    float xActualDisplayTimeSinceStartOfLastTexture;
    unsigned short uwUnknown_58;
    unsigned short uwFlags;
    unsigned long ulCoefChangeCounter;
    unsigned long ulMultiTextureType;
    unsigned long ulNbTextureStages;
    struct GLI_tdstMultiMaterial_ a_stMultiMaterial[4];
};

#endif

#ifndef __GLI_SPECIF_CACHE_H__
#define __GLI_SPECIF_CACHE_H__

struct GLI_tdstTexture_ {
    int bIsAvailable;
    int lTextureQuality;
    int p_vBitMap;
    int p_vColorTable;
    int p_stSpecParam;
    int lTextureCaps;
    unsigned short lHeight;
    unsigned short lWidth;
    unsigned short lRealHeight;
    unsigned short lRealWidth;
    float fAddU;
    float fAddV;
    int lIncrementIsEnable;
    unsigned int lChromakeyColorRGBA;
    unsigned int ulBlendColorRGBA;
    int lNumberOfLod;
    unsigned int lCompressionCounter;
    unsigned int lTypeOfCompression;
    unsigned int lTypeOfMipMapping;
    struct GLI_tdstTexture_* p_TextureOfSubstitution;
    unsigned char ucBilinearMode;
    unsigned char ucCylingMode;
    char a255_cFileName[128];
};

#endif

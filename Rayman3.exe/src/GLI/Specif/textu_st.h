#ifndef __GLI_SPECIF_TEXTU_ST_H__
#define __GLI_SPECIF_TEXTU_ST_H__

struct GLI_tdstTexture_ {
    int bIsAvailable;
    unsigned char ucIsLoaded;
    unsigned char ucUnknown5;
    unsigned char ucUnknown6;
    void* p_vBitMap;
    void* p_vColorTable;
    void* p_stSpecParam;
    unsigned long ulTextureCaps;
    unsigned short uwHeight;
    unsigned short uwWidth;
    unsigned short uwRealHeight;
    unsigned short uwRealWidth;
    float xAddU;
    float xAddV;
    int lIncrementIsEnable;
    unsigned long ulChromakeyColorRGBA;
    unsigned long ulBlendColorRGBA;
    long lNumberOfLod;
    unsigned long ulCompressionCounter;
    unsigned long ulTypeOfCompression;
    unsigned long ulTypeOfMipMapping;
    struct GLI_tdstTexture_* p_TextureOfSubstitution;
    unsigned char ucBilinearMode;
    unsigned char ucCyclingMode;
    char szFileName[128];
};

#endif

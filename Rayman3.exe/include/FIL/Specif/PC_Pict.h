#ifndef _PC_PICT_H_
#define _PC_PICT_H_

struct FIL_tdstGF_
{
    unsigned char *p_ucBitMap;
    unsigned char ucNumberOfLod;
    unsigned char ucBytesPerPixel;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned long ulFormat;
};

struct FIL_tdstPictureFile_
{
    unsigned char bInMemory;
    char *p_cData;
    char *p_cStart;
};

struct FIL_tdstGFHeader_
{
    unsigned long ulFormat;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned char ucBytesPerPixel;
    unsigned char ucNumberOfLod;
    unsigned char ucRepeatByte;
    unsigned char *p_ucBitMap;
};

#pragma pack(push, 1)
struct FIL_tdstBMPFileHeader_
{
    unsigned short uwType;
    unsigned long ulSize;
    unsigned long ulReserved;
    unsigned long ulOffBits;
};

struct FIL_tdstBMPInfoHeader_
{
    unsigned long ulSize;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned short uwPlanes;
    unsigned short uwBitCount;
    unsigned long ulCompression;
    unsigned long ulSizeImage;
    unsigned long ulXPelsPerMeter;
    unsigned long ulYPelsPerMeter;
    unsigned long ulClrUsed;
    unsigned long ulClrImportant;
};

struct FIL_tdstTGAHeader_
{
    unsigned char ucImageIdLength;
    unsigned char ucColorMapType;
    unsigned char ucImageType;
    unsigned short uwColorMapOrigin;
    unsigned short uwColorMapLength;
    unsigned char ucColorMapEntrySize;
    unsigned short uwXOrigin;
    unsigned short uwYOrigin;
    unsigned short uwWidth;
    unsigned short uwHeight;
    unsigned char ucBitsPerPixel;
    unsigned char ucDescriptor;
};

struct FIL_tdstBMPHeader_
{
    struct FIL_tdstBMPFileHeader_ stFileHeader;
    struct FIL_tdstBMPInfoHeader_ stInfoHeader;
};
#pragma pack(pop)

struct FIL_tdstBMP_
{
    struct FIL_tdstBMPHeader_ stHeader;
    unsigned char *p_ucBitMap;
};

struct FIL_tdstTGA_
{
    struct FIL_tdstTGAHeader_ stHeader;
    unsigned char *p_ucImageId;
    unsigned char *p_ucColorMap;
    unsigned char *p_ucBitMap;
};

#endif

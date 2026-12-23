#include <string.h>
#include <stdio.h>
#include "FIL.h"

#define s_fread       fread
#include "ERM.h"
#include "FMN.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/png.h"

struct FIL_tdstPNG_
{
    png_byte a8_ucSignature[8];
    png_structp hPng;
    png_infop hInfo;
    png_uint_32 ulWidth;
    png_uint_32 ulHeight;
    unsigned long ulBytesPerPixel;
    unsigned long ulBytesPerLine;
    int iBitDepth;
    int iColorType;
    double dGamma;
    png_bytepp d_p_ucLine;
    png_bytep p_ucBitMap;
};
void FUN_0055b0a0(struct FIL_tdstGF_ *p_stGF);

void FUN_0055e1c0(struct FIL_tdstPictureFile_ *p_stFile, char *p_szName, char *p_szMode, unsigned char bInMemory);
void FUN_0055e200(struct FIL_tdstPictureFile_ *p_stFile);
unsigned long FUN_0055e220(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile);

void FUN_0055af40(struct FIL_tdstGF_ *p_stGF);
unsigned long FUN_0055aec0(struct FIL_tdstGF_ *p_stGF);
unsigned char DAT_00755ee4;
extern struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile;
void FUN_0055c2b0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

struct FIL_tdstFileInConcatFile_
{
    unsigned char bUseConcatFile;
    unsigned char bUnknown_01;
    unsigned char bUnknown_02;
    FILE *p_stFile;

    unsigned long ulFileLength;
    unsigned long ulUnknown_0C;
    unsigned long ulUnknown_10;
    unsigned long ulFileActualSeek;
    unsigned long ulFileEndSeek;
    unsigned long ulFileXorCode;
    unsigned long ulFileCheckSum;

    unsigned long ulCacheSeek;
    unsigned long ulCacheSize;
    unsigned long ulCacheCheckSum;
    unsigned char *p_ucCache;
};

struct FIL_tdstConcatFileElement_
{
    char *p_szFileName;
    long lPathNumber;
    long lOffset;
    unsigned long ulFileLength;
    unsigned long ulXorCode;
    unsigned long ulCheckSum;
};
struct FIL_tdstConcatFile_
{
    FILE *p_stFile;

    unsigned long ulNumberOfPath;
    unsigned long ulNumberOfFile;
    unsigned char bUseXorCode;
    unsigned char bUseCheckSum;

    unsigned char ucPathXorCode;
    unsigned char ucPathCheckSum;
    char **d_szPathList;

    struct FIL_tdstConcatFileElement_ *d_stConcatFileElement;
};

void FUN_0055bda0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c070(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c990(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
struct FIL_tdstFileInConcatFile_ *__cdecl FIL_fn_hOpenFileInConcatFile( struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFilename);
void __cdecl FIL_fn_vCloseFileInConcatFile(struct FIL_tdstFileInConcatFile_ **hHandleToFile);
long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber, struct FIL_tdstFileInConcatFile_ *hHandleToFile);

void FUN_0055bd70(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FUN_0055bda0(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0055af40(p_stGF);
}

void FUN_0055bda0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstGFHeader_ stHeader;
    unsigned long ulSize, ulPaletteSize, ulComponent, i, j;
    unsigned char ucByte, ucValue, ucCount;
    char szPath[260];

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FUN_0055e1c0(&stFile, szPath, "rb", 0);
    }
    else
        FUN_0055e1c0(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        FUN_0055e220(&stHeader, 15, 1, &stFile);
        if (stHeader.ulFormat != 1555 && stHeader.ulFormat != 565 && stHeader.ulFormat != 4444 && stHeader.ulFormat != 88
            && stHeader.ulFormat != 888 && stHeader.ulFormat != 8888 && stHeader.ulFormat != 1888)
        {
            FUN_0055e200(&stFile);
            return;
        }
        p_stGF->ucNumberOfLod = stHeader.ucNumberOfLod;
        p_stGF->ucBytesPerPixel = stHeader.ucBytesPerPixel;
        p_stGF->ulWidth = stHeader.ulWidth;
        p_stGF->ulHeight = stHeader.ulHeight;
        p_stGF->ulFormat = stHeader.ulFormat;

        ulSize = FUN_0055aec0(p_stGF);
        ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? 0x400 : 0;
        stHeader.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize, 1);
        p_stGF->p_ucBitMap = stHeader.p_ucBitMap;
        if (p_stGF->ucBytesPerPixel == 1)
        {
            FUN_0055e220(stHeader.p_ucBitMap, 1, ulPaletteSize, &stFile);
            stHeader.p_ucBitMap += ulPaletteSize;
        }

        for (ulComponent = 0; ulComponent < stHeader.ucBytesPerPixel; ulComponent++)
        {
            i = 0;
            while (i < ulSize)
            {
                FUN_0055e220(&ucByte, 1, 1, &stFile);
                if (ucByte == stHeader.ucRepeatByte)
                {
                    FUN_0055e220(&ucValue, 1, 1, &stFile);
                    FUN_0055e220(&ucCount, 1, 1, &stFile);
                    for (j = 0; j < ucCount; j++)
                        stHeader.p_ucBitMap[(i + j) * p_stGF->ucBytesPerPixel + ulComponent] = ucValue;
                    i += ucCount;
                }
                else
                {
                    stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + ulComponent] = ucByte;
                    i++;
                }
            }
        }
        if (p_stGF->ucBytesPerPixel == 1)
            stHeader.p_ucBitMap -= ulPaletteSize;
        FUN_0055e200(&stFile);
    }
}

void FUN_0055c020(void)
{
    GLI_fn_vCloseBigFileTextures();
    GLI_fn_vOpenBigFileTextures(FUN_00445ef0());
}

void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FUN_0055c070(hConcatFile, p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0055af40(p_stGF);
}

void FUN_0055c070(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstFileInConcatFile_ *hFile;
    struct FIL_tdstGFHeader_ stHeader;
    unsigned long ulSize, ulPaletteSize, ulComponent, i, j;
    unsigned char ucByte, ucValue, ucCount;

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    hFile = FIL_fn_hOpenFileInConcatFile(hConcatFile, p_szPath, p_szFileName);
    if (hFile != NULL)
    {
        FIL_fn_lReadFileInConcatFile(&stHeader, 15, 1, hFile);
        p_stGF->ucNumberOfLod = stHeader.ucNumberOfLod;
        p_stGF->ucBytesPerPixel = stHeader.ucBytesPerPixel;
        p_stGF->ulWidth = stHeader.ulWidth;
        p_stGF->ulHeight = stHeader.ulHeight;
        p_stGF->ulFormat = stHeader.ulFormat;

        ulSize = FUN_0055aec0(p_stGF);
        ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? 0x400 : 0;
        stHeader.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize, 1);
        p_stGF->p_ucBitMap = stHeader.p_ucBitMap;
        if (p_stGF->ucBytesPerPixel == 1)
        {
            FIL_fn_lReadFileInConcatFile(stHeader.p_ucBitMap, 1, ulPaletteSize, hFile);
            stHeader.p_ucBitMap += ulPaletteSize;
        }

        for (ulComponent = 0; ulComponent < stHeader.ucBytesPerPixel; ulComponent++)
        {
            i = 0;
            while (i < ulSize)
            {
                FIL_fn_lReadFileInConcatFile(&ucByte, 1, 1, hFile);
                if (ucByte == stHeader.ucRepeatByte)
                {
                    FIL_fn_lReadFileInConcatFile(&ucValue, 1, 1, hFile);
                    FIL_fn_lReadFileInConcatFile(&ucCount, 1, 1, hFile);
                    for (j = 0; j < ucCount; j++)
                        stHeader.p_ucBitMap[(i + j) * p_stGF->ucBytesPerPixel + ulComponent] = ucValue;
                    i += ucCount;
                }
                else
                {
                    stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + ulComponent] = ucByte;
                    i++;
                }
            }
        }
        if (p_stGF->ucBytesPerPixel == 1)
            stHeader.p_ucBitMap -= ulPaletteSize;
        FIL_fn_vCloseFileInConcatFile(&hFile);
    }
    else if (!DAT_00755ee4)
    {
        DAT_00755ee4 = 1;
        FUN_0055c020();
        FUN_0055c070(GLI_g_hConcatTexturesFile, p_szPath, p_szFileName, p_stGF);
    }
    DAT_00755ee4 = 0;
}

void FUN_0055c280(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FUN_0055c2b0(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0055af40(p_stGF);
}

void FUN_0055c850(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FILE *pFile;
    long x, y;
    unsigned long ulSize;
    struct FIL_tdstBMP_ stBMP;

    ulSize = p_stGF->ucBytesPerPixel * p_stGF->ulWidth * p_stGF->ulHeight;

    stBMP.stHeader.stFileHeader.uwType = 0x4d42;
    stBMP.stHeader.stFileHeader.ulSize = ulSize + sizeof(struct FIL_tdstBMPHeader_);
    stBMP.stHeader.stFileHeader.ulReserved = 0;
    stBMP.stHeader.stFileHeader.ulOffBits = sizeof(struct FIL_tdstBMPHeader_);

    stBMP.stHeader.stInfoHeader.ulSize = sizeof(struct FIL_tdstBMPInfoHeader_);
    stBMP.stHeader.stInfoHeader.ulWidth = p_stGF->ulWidth;
    stBMP.stHeader.stInfoHeader.ulHeight = p_stGF->ulHeight;
    stBMP.stHeader.stInfoHeader.uwPlanes = 1;
    stBMP.stHeader.stInfoHeader.uwBitCount = (unsigned short)(p_stGF->ucBytesPerPixel * 8);
    stBMP.stHeader.stInfoHeader.ulCompression = 0;
    stBMP.stHeader.stInfoHeader.ulSizeImage = ulSize;
    stBMP.stHeader.stInfoHeader.ulXPelsPerMeter = 0;
    stBMP.stHeader.stInfoHeader.ulYPelsPerMeter = 0;
    stBMP.stHeader.stInfoHeader.ulClrUsed = 0;
    stBMP.stHeader.stInfoHeader.ulClrImportant = 0;
    stBMP.p_ucBitMap = p_stGF->p_ucBitMap;

    FIL_fn_bValidatePath("", p_szFileName);
    pFile = fopen(p_szFileName, "wb");
    if (pFile != NULL)
    {
        fwrite(&stBMP.stHeader.stFileHeader, sizeof(struct FIL_tdstBMPFileHeader_), 1, pFile);
        fwrite(&stBMP.stHeader.stInfoHeader, sizeof(struct FIL_tdstBMPInfoHeader_), 1, pFile);
        for (y = p_stGF->ulHeight - 1; y >= 0; y--)
            for (x = 0; x < (long)p_stGF->ulWidth; x++)
                fwrite(&stBMP.p_ucBitMap[(y * p_stGF->ulWidth + x) * p_stGF->ucBytesPerPixel], 1, p_stGF->ucBytesPerPixel, pFile);
        fclose(pFile);
    }
}

void FUN_0055c960(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FUN_0055c990(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0055af40(p_stGF);
}

void FUN_0055c990(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstBMP_ stBMP;
    char szPath[260];
    unsigned long ulPaletteSize;

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FUN_0055e1c0(&stFile, szPath, "rb", 0);
    }
    else
        FUN_0055e1c0(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        FUN_0055e220(&stBMP.stHeader.stFileHeader, sizeof(struct FIL_tdstBMPFileHeader_), 1, &stFile);
        FUN_0055e220(&stBMP.stHeader.stInfoHeader, sizeof(struct FIL_tdstBMPInfoHeader_), 1, &stFile);
        if (stBMP.stHeader.stFileHeader.uwType == 0x4d42 && stBMP.stHeader.stInfoHeader.uwPlanes == 1
            && (stBMP.stHeader.stInfoHeader.uwBitCount == 24 || stBMP.stHeader.stInfoHeader.uwBitCount == 8)
            && stBMP.stHeader.stInfoHeader.ulCompression == 0)
        {
            p_stGF->ucBytesPerPixel = (unsigned char)(stBMP.stHeader.stInfoHeader.uwBitCount / 8);
            p_stGF->ulWidth = stBMP.stHeader.stInfoHeader.ulWidth;
            p_stGF->ulHeight = stBMP.stHeader.stInfoHeader.ulHeight;
            if (stBMP.stHeader.stInfoHeader.uwBitCount == 8)
            {
                p_stGF->ulFormat = 8;
                ulPaletteSize = 0x400;
            }
            else
            {
                if (stBMP.stHeader.stInfoHeader.uwBitCount == 24)
                    p_stGF->ulFormat = 888;
                ulPaletteSize = 0;
            }
            stBMP.p_ucBitMap = HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->ulHeight * p_stGF->ulWidth + ulPaletteSize, 1);
            p_stGF->p_ucBitMap = stBMP.p_ucBitMap;
            FUN_0055e220(stBMP.p_ucBitMap, 1, p_stGF->ucBytesPerPixel * p_stGF->ulWidth * p_stGF->ulHeight + ulPaletteSize, &stFile);
            FUN_0055e200(&stFile);
        }
        else
            FUN_0055e200(&stFile);
    }
}

void FUN_0055cb30(png_structp hPng, png_bytep p_ucData, png_size_t ulLength)
{
    FUN_0055e220(p_ucData, 1, ulLength, (struct FIL_tdstPictureFile_ *)png_get_io_ptr(hPng));
}

void FUN_0055cb50(png_structp hPng, png_bytep p_ucData, png_size_t ulLength)
{
    fwrite(p_ucData, 1, ulLength, (FILE *)png_get_io_ptr(hPng));
}

void FUN_0055cb70(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FILE *pFile;
    unsigned long i;
    struct FIL_tdstPNG_ stPNG;

    FIL_fn_bValidatePath("", p_szFileName);
    pFile = fopen(p_szFileName, "wb");
    if (pFile != NULL)
    {
        FUN_0055b0a0(p_stGF);
        stPNG.hPng = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
        png_set_write_fn(stPNG.hPng, pFile, FUN_0055cb50, NULL);
        stPNG.hInfo = png_create_info_struct(stPNG.hPng);
        if (p_stGF->ucBytesPerPixel == 3)
            png_set_IHDR(stPNG.hPng, stPNG.hInfo, p_stGF->ulWidth, p_stGF->ulHeight, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
        else if (p_stGF->ucBytesPerPixel == 4)
            png_set_IHDR(stPNG.hPng, stPNG.hInfo, p_stGF->ulWidth, p_stGF->ulHeight, 8, PNG_COLOR_TYPE_RGB_ALPHA, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
        png_write_info(stPNG.hPng, stPNG.hInfo);
        stPNG.p_ucBitMap = p_stGF->p_ucBitMap;
        stPNG.ulBytesPerLine = png_get_rowbytes(stPNG.hPng, stPNG.hInfo);
        stPNG.d_p_ucLine = (png_bytepp)HMU_fn_p_vMalloc(p_stGF->ulHeight * sizeof(png_bytep), 1);
        for (i = 0; i < p_stGF->ulHeight; i++)
            stPNG.d_p_ucLine[i] = stPNG.p_ucBitMap + i * stPNG.ulBytesPerLine;
        png_write_image(stPNG.hPng, stPNG.d_p_ucLine);
        png_write_end(stPNG.hPng, stPNG.hInfo);
        fclose(pFile);
        HMU_fn_vFree(&stPNG.d_p_ucLine, 1);
        png_destroy_write_struct(&stPNG.hPng, &stPNG.hInfo);
        FUN_0055b0a0(p_stGF);
    }
}

void FUN_0055ccc0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstPNG_ stPNG;
    char szPath[260];
    unsigned long i;

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FUN_0055e1c0(&stFile, szPath, "rb", 0);
    }
    else
        FUN_0055e1c0(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        stPNG.hPng = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
        png_set_read_fn(stPNG.hPng, &stFile, FUN_0055cb30);
        stPNG.hInfo = png_create_info_struct(stPNG.hPng);
        FUN_0055e220(stPNG.a8_ucSignature, 8, 1, &stFile);
        if (png_check_sig(stPNG.a8_ucSignature, 8))
        {
            png_set_sig_bytes(stPNG.hPng, 8);
            png_read_info(stPNG.hPng, stPNG.hInfo);
            png_get_IHDR(stPNG.hPng, stPNG.hInfo, &stPNG.ulWidth, &stPNG.ulHeight, &stPNG.iBitDepth, &stPNG.iColorType, NULL, NULL, NULL);
            if (stPNG.iBitDepth == 16)
                png_set_strip_16(stPNG.hPng);
            if (stPNG.iColorType == PNG_COLOR_TYPE_PALETTE || stPNG.iBitDepth < 8 || png_get_valid(stPNG.hPng, stPNG.hInfo, PNG_INFO_tRNS))
                png_set_expand(stPNG.hPng);
            if (png_get_gAMA(stPNG.hPng, stPNG.hInfo, &stPNG.dGamma))
                png_set_gamma(stPNG.hPng, 2.2, stPNG.dGamma);
            png_read_update_info(stPNG.hPng, stPNG.hInfo);
            png_get_IHDR(stPNG.hPng, stPNG.hInfo, &stPNG.ulWidth, &stPNG.ulHeight, &stPNG.iBitDepth, &stPNG.iColorType, NULL, NULL, NULL);
            stPNG.ulBytesPerLine = png_get_rowbytes(stPNG.hPng, stPNG.hInfo);
            stPNG.ulBytesPerPixel = png_get_channels(stPNG.hPng, stPNG.hInfo);
            stPNG.p_ucBitMap = (png_bytep)HMU_fn_p_vMalloc(stPNG.ulBytesPerLine * stPNG.ulHeight, 1);
            stPNG.d_p_ucLine = (png_bytepp)HMU_fn_p_vMalloc(stPNG.ulHeight * sizeof(png_bytep), 1);
            for (i = 0; i < stPNG.ulHeight; i++)
                stPNG.d_p_ucLine[i] = stPNG.p_ucBitMap + i * stPNG.ulBytesPerLine;
            png_read_image(stPNG.hPng, stPNG.d_p_ucLine);
            png_read_end(stPNG.hPng, NULL);
            HMU_fn_vFree(&stPNG.d_p_ucLine, 1);
            p_stGF->p_ucBitMap = stPNG.p_ucBitMap;
            p_stGF->ucBytesPerPixel = (unsigned char)stPNG.ulBytesPerPixel;
            p_stGF->ulWidth = stPNG.ulWidth;
            p_stGF->ulHeight = stPNG.ulHeight;
            if (stPNG.ulBytesPerPixel == 3)
                p_stGF->ulFormat = 888;
            else if (stPNG.ulBytesPerPixel == 4)
                p_stGF->ulFormat = 8888;
            FUN_0055b0a0(p_stGF);
        }
        png_destroy_read_struct(&stPNG.hPng, &stPNG.hInfo, NULL);
        FUN_0055e200(&stFile);
    }
}

void __cdecl fn_vDestroyConcatFileHandle(struct FIL_tdstConcatFile_* hConcatFile)
{
    unsigned long i;

    if (hConcatFile->d_szPathList != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfPath; ++i) {
            HMU_fn_vFree((void **)&hConcatFile->d_szPathList[i], 1);
        }
        HMU_fn_vFree((void **)&hConcatFile->d_szPathList, 1);
    }

    if (hConcatFile->d_stConcatFileElement != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfFile; ++i) {
            HMU_fn_vFree((void **)&hConcatFile->d_stConcatFileElement[i].p_szFileName, 1);
        }
        HMU_fn_vFree((void **)&hConcatFile->d_stConcatFileElement, 1);
    }

    HMU_fn_vFree((void **)&hConcatFile, 1);
}

void __cdecl FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,
                                                  struct FIL_tdstConcatFile_* hConcatFile,
                                                  unsigned long ulIndex)
{
    struct FIL_tdstConcatFile_ *pConcatFile = (struct FIL_tdstConcatFile_ *)hConcatFile;
    struct FIL_tdstConcatFileElement_ *pEntry = &pConcatFile->d_stConcatFileElement[ulIndex];

    if (pEntry->lPathNumber == -1L) {
        strcpy(szCompleteFilename, pEntry->p_szFileName);
    } else {
        sprintf(szCompleteFilename, "%s\\%s",
                pConcatFile->d_szPathList[pEntry->lPathNumber],
                pEntry->p_szFileName);
    }
}

FILE * __cdecl fn_p_stExtendedFopenForCNTinAVI(char *szSectionAtPath, long *p_lOffset)
{
    char *pcAt;
    char *pcDot;
    FILE *pFile;
    long  lOffset;

    char szSection[260];
    char szFilePath[260];
    char szExtension[8];

    *p_lOffset = 0;

    pcAt = strrchr(szSectionAtPath, '@');
    if (pcAt != NULL) {

        strcpy(szFilePath, pcAt + 1);
        strcpy(szSection, szSectionAtPath);
        szSection[pcAt - szSectionAtPath] = '\0';

        pcDot = strrchr(szSection, '.');
        if (pcDot != NULL) {

            memset(szExtension, 0, 5);
            strncpy(szExtension, pcDot, 4);
            *pcDot = '\0';
        } else {

            memcpy(szExtension, ".CNT", 5);
        }
    } else {

        strcpy(szFilePath, szSectionAtPath);
        szSection[0] = '\0';
        memcpy(szExtension, ".CNT", 5);
    }

    _strupr(szSection);
    _strupr(szExtension);

    pFile = s_fopen(szFilePath, "rb");
    if (pFile != NULL) {
        lOffset = fn_lCheckForFileinAVI(pFile, szSection, szExtension);
        *p_lOffset = lOffset;
        if (lOffset == -1) {

            *p_lOffset = 0;
            rewind(pFile);
        }
    }
    return pFile;
}

struct FIL_tdstConcatFile_* __cdecl FIL_fn_vOpenConcatFile(char *p_szFilename)
{
    FILE               *pFile;
    long                lSectionBase;
    unsigned long       ulNumberOfPath;
    unsigned long       ulNumberOfFile;
    struct FIL_tdstConcatFile_* hConcatFile;
    unsigned char       ucComputedCheckSum;
    unsigned long       i, j;
    unsigned long       ulNameLen;
    char                szNameBuf[260];

    hConcatFile = NULL;
    lSectionBase = 0;
    pFile = fn_p_stExtendedFopenForCNTinAVI(p_szFilename, &lSectionBase);
    if (pFile != NULL)
    {
        s_fread(&ulNumberOfPath, 4, 1, pFile);
        s_fread(&ulNumberOfFile, 4, 1, pFile);
        hConcatFile = FIL_fn_hCreateConcatFileHandle(ulNumberOfPath, ulNumberOfFile);
        s_fread(&hConcatFile->bUseXorCode,   1, 1, pFile);
        s_fread(&hConcatFile->bUseCheckSum,  1, 1, pFile);
        hConcatFile->p_stFile = pFile;
        s_fread(&hConcatFile->ucPathXorCode, 1, 1, pFile);

        ucComputedCheckSum = 0;
        for (i = 0; i < hConcatFile->ulNumberOfPath; i++)
        {
            s_fread(&ulNameLen, 4, 1, pFile);
            s_fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode || hConcatFile->bUseCheckSum)
            {
                for (j = 0; j < ulNameLen; j++)
                {
                    if (hConcatFile->bUseXorCode)
                        szNameBuf[j] ^= hConcatFile->ucPathXorCode;
                    if (hConcatFile->bUseCheckSum)
                        ucComputedCheckSum += szNameBuf[j];
                }
            }
            FIL_fn_bSetConcatPathElement(hConcatFile, i, szNameBuf);
        }

        s_fread(&hConcatFile->ucPathCheckSum, 1, 1, pFile);

        if (hConcatFile->ucPathCheckSum != ucComputedCheckSum)
        {
            Erm_fn_ClearLastError(0);
            Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 4,
                                    (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, p_szFilename);
        }

        for (i = 0; i < hConcatFile->ulNumberOfFile; i++)
        {
            s_fread(&hConcatFile->d_stConcatFileElement[i].lPathNumber, 4, 1, pFile);
            s_fread(&ulNameLen, 4, 1, pFile);
            s_fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode)
            {
                for (j = 0; j < ulNameLen; j++)
                    szNameBuf[j] ^= hConcatFile->ucPathXorCode;
            }
            FIL_fn_bSetConcatFileElement(hConcatFile, i, szNameBuf);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulXorCode,    4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulCheckSum,   4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].lOffset,      4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulFileLength, 4, 1, pFile);
            hConcatFile->d_stConcatFileElement[i].lOffset += lSectionBase;
        }
    }
    return hConcatFile;
}

void __cdecl FIL_fn_vCloseConcatFile(struct FIL_tdstConcatFile_* *hConcatFile)
{
    if (*hConcatFile != NULL) {
        fclose(((struct FIL_tdstConcatFile_ *)*hConcatFile)->p_stFile);
        fn_vDestroyConcatFileHandle(*hConcatFile);
        *hConcatFile = NULL;
    }
}

struct FIL_tdstFileInConcatFile_ *__cdecl FIL_fn_hOpenFileInConcatFile(
    struct FIL_tdstConcatFile_ *hConcatFile,
    char *p_szPath,
    char *p_szFilename)
{
    unsigned char bFound;
    char *pcBasename;
    char *pcSlash;
    struct FIL_tdstFileInConcatFile_ *pHandle;
    unsigned long uLen;
    FILE *pFile;
    unsigned long ulIdx;
    char szCompleteName[260];

    pHandle = NULL;
    bFound  = 0;
    while ((pcSlash = strchr(p_szFilename, '/')) != NULL)
        *pcSlash = '\\';
    pcBasename = strrchr(p_szFilename, '\\');
    if (pcBasename == NULL)
        pcBasename = p_szFilename;
    else
        pcBasename++;
    if (hConcatFile != NULL)
    {
        for (ulIdx = 0; (ulIdx < hConcatFile->ulNumberOfFile) && !bFound; ulIdx++)
        {
            if (_stricmp(pcBasename, hConcatFile->d_stConcatFileElement[ulIdx].p_szFileName) == 0)
            {
                FIL_fn_vBuildConcatCompleteFileName(szCompleteName, hConcatFile, ulIdx);
                if (_stricmp(p_szFilename, szCompleteName) == 0)
                {
                    bFound  = 1;
                    pHandle = (struct FIL_tdstFileInConcatFile_ *)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileInConcatFile_), 1);
                    pHandle->bUseConcatFile   = 1;
                    pHandle->bUnknown_01      = 1;
                    pHandle->bUnknown_02      = 1;
                    pHandle->p_stFile         = hConcatFile->p_stFile;
                    pHandle->ulFileLength     = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    pHandle->ulUnknown_0C     = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulUnknown_10     = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileActualSeek = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileEndSeek    = hConcatFile->d_stConcatFileElement[ulIdx].lOffset + hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    if (hConcatFile->bUseXorCode == 0 && hConcatFile->bUseCheckSum == 0)
                    {
                        pHandle->ulFileXorCode  = 0;
                        pHandle->ulFileCheckSum = 0;
                    }
                    else
                    {
                        pHandle->ulFileXorCode  = hConcatFile->d_stConcatFileElement[ulIdx].ulXorCode;
                        pHandle->ulFileCheckSum = hConcatFile->d_stConcatFileElement[ulIdx].ulCheckSum;
                    }
                    pHandle->ulCacheCheckSum = 0;
                    if (hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength > 0x40000)
                    {
                        pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(0x40000, 1);
                        pHandle->ulCacheSize = 0x40000;
                    }
                    else
                    {
                        pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength, 1);
                        pHandle->ulCacheSize = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    }
                    pHandle->ulCacheSeek = pHandle->ulCacheSize;
                }
            }
        }
    }
    if (!bFound) {
        sprintf(szCompleteName, "%s\\%s", p_szPath, p_szFilename);
        uLen  = FIL_fn_ulGetFileSize(szCompleteName);
        pFile = fopen(szCompleteName, "rb");
        if (pFile != NULL) {
            pHandle = (struct FIL_tdstFileInConcatFile_ *)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileInConcatFile_), 1);
            pHandle->bUseConcatFile   = 0;
            pHandle->bUnknown_01      = 1;
            pHandle->bUnknown_02      = 1;
            pHandle->p_stFile         = pFile;
            pHandle->ulUnknown_0C     = 0;
            pHandle->ulUnknown_10     = 0;
            pHandle->ulFileActualSeek = 0;
            pHandle->ulFileEndSeek    = uLen;
            pHandle->ulFileXorCode    = 0;
            pHandle->ulFileCheckSum   = 0;
            pHandle->ulCacheCheckSum  = 0;
            if (uLen > 0x40000)
            {
                pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(0x40000, 1);
                pHandle->ulCacheSize = 0x40000;
            }
            else
            {
                pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(uLen, 1);
                pHandle->ulCacheSize = uLen;
            }
            pHandle->ulCacheSeek = pHandle->ulCacheSize;
        }
    }

    return pHandle;
}

unsigned long __cdecl FIL_vFillCacheFromFile(struct FIL_tdstFileInConcatFile_ *hHandleToFile)
{
    unsigned long ulBytesRead;
    unsigned long ulIdx;
    unsigned long ulOffset = 0;

    if ((hHandleToFile->ulFileActualSeek - hHandleToFile->ulUnknown_0C) & 3)
    {
        ulOffset = (hHandleToFile->ulFileActualSeek - hHandleToFile->ulUnknown_0C) & 3;
        hHandleToFile->ulFileActualSeek -= ulOffset;
    }

    fseek(hHandleToFile->p_stFile, hHandleToFile->ulFileActualSeek, SEEK_SET);

    if (hHandleToFile->ulCacheSize + hHandleToFile->ulFileActualSeek > hHandleToFile->ulFileEndSeek)
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek, hHandleToFile->p_stFile);
    else
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulCacheSize, hHandleToFile->p_stFile);
    hHandleToFile->ulFileActualSeek += ulBytesRead;
    hHandleToFile->ulCacheSeek = ulOffset;
    hHandleToFile->ulCacheSize = ulBytesRead;
    hHandleToFile->bUnknown_02 = 0;

    if (hHandleToFile->ulFileXorCode || hHandleToFile->ulFileCheckSum)
    {
        for (ulIdx = 0; ulIdx < (ulBytesRead >> 2); ulIdx++)
        {
            if (hHandleToFile->ulFileXorCode)
                ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx] ^= hHandleToFile->ulFileXorCode;
            if (hHandleToFile->ulFileCheckSum)
                hHandleToFile->ulCacheCheckSum += ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx];
        }
    }
    return ulBytesRead;
}

void __cdecl FIL_fn_vCloseFileInConcatFile(struct FIL_tdstFileInConcatFile_ **hHandleToFile)
{

    if ((*hHandleToFile)->bUnknown_01 &&
        ((*hHandleToFile)->ulFileEndSeek == (*hHandleToFile)->ulFileActualSeek) &&
        ((*hHandleToFile)->ulFileCheckSum != 0) &&
        ((*hHandleToFile)->ulCacheCheckSum != (*hHandleToFile)->ulFileCheckSum)) {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 5,
                                (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }

    if ((*hHandleToFile)->bUseConcatFile == 0) {
        fclose((*hHandleToFile)->p_stFile);
    }

    if ((*hHandleToFile)->p_ucCache != NULL)
        HMU_fn_vFree(&(*hHandleToFile)->p_ucCache, 1);
    HMU_fn_vFree(hHandleToFile, 1);
    *hHandleToFile = NULL;
}

long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber,
                                          struct FIL_tdstFileInConcatFile_ *hHandleToFile)
{
    unsigned long ulBytesAsked;
    unsigned long ulBytesNeeded;
    long          lItemsRead;
    unsigned char *pOut;

    lItemsRead = 0;
    if (hHandleToFile != NULL)
    {
        ulBytesAsked = lSize * lNumber;
        if ((long)ulBytesAsked > 0)
        {
            ulBytesNeeded = (ulBytesAsked <= hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek - hHandleToFile->ulCacheSeek + hHandleToFile->ulCacheSize)
                            ? ulBytesAsked
                            : hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek - hHandleToFile->ulCacheSeek + hHandleToFile->ulCacheSize;
            lItemsRead = (long)ulBytesNeeded / lSize;
            pOut = (unsigned char *)p_vBuffer;
            while (ulBytesNeeded)
            {
                if (!hHandleToFile->bUnknown_02 && ulBytesNeeded + hHandleToFile->ulCacheSeek <= hHandleToFile->ulCacheSize)
                {
                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, ulBytesNeeded);
                    hHandleToFile->ulCacheSeek += ulBytesNeeded;
                    hHandleToFile->ulUnknown_10 += ulBytesNeeded;
                    pOut += ulBytesNeeded;
                    ulBytesNeeded = 0;
                }
                else if (!hHandleToFile->bUnknown_02 && hHandleToFile->ulCacheSeek < hHandleToFile->ulCacheSize)
                {
                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek);
                    ulBytesNeeded -= hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    pOut += hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    hHandleToFile->ulCacheSeek = hHandleToFile->ulCacheSize;
                    hHandleToFile->ulUnknown_10 += ulBytesNeeded;
                }
                else
                    FIL_vFillCacheFromFile(hHandleToFile);
            }
        }
    }
    return lItemsRead;
}

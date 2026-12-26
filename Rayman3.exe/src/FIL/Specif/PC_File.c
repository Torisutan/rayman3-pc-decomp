#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include "FIL/Specif/PC_Pict.h"
#include "acp_base.h"

struct FIL_tdstPixel_
{
    long lType;
    union { unsigned long ulValue; float fValue; } a4_uComponent[4];
};

void __cdecl FIL_PC_fn_vSearchOneDirectory(struct FIL_tdstFileNameList_* hFileNameList, char *szPattern, unsigned long ulAttrib);

#define _S_IREAD        0000400

void __cdecl FIL_fn_vDestroyOnElementInFileNameList(struct FIL_tdstFileNameListElement_* hFileNameListElement);

struct FIL_tdstFileNameList_* FIL_fn_hSearchFile(char *_szFileName, unsigned long ulAttrib)
{
    struct FIL_tdstFileNameList_* hFileNameList;

    hFileNameList = (struct FIL_tdstFileNameList_*)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameList_), 1);
    LST2_M_DynamicInitAnchor(&hFileNameList->hFileNameListAnchor);

    FIL_PC_fn_vSearchOneDirectory(hFileNameList, _szFileName, ulAttrib);
    return hFileNameList;
}

void FIL_fn_vDestroySearchedFile(struct FIL_tdstFileNameList_* _hFileNameList)
{
    struct FIL_tdstFileNameListElement_ *hElement, *hNextElement;
    long i;

    LST2_M_DynamicForEachMovingElementOf(&_hFileNameList->hFileNameListAnchor, hElement, hNextElement, i)
    {
        FIL_fn_vDestroyOnElementInFileNameList(hElement);
    }
    HMU_fn_vFree(&_hFileNameList, 1);
}

void __cdecl FIL_fn_vDestroyOnElementInFileNameList(struct FIL_tdstFileNameListElement_* hFileNameListElement)
{
    LST2_M_DynamicIsolate(hFileNameListElement);

    HMU_fn_vFree((void **)&hFileNameListElement->szFileName, 1);
    HMU_fn_vFree((void **)&hFileNameListElement, 1);
}

unsigned char __cdecl FIL_fn_bIsFileExist(char *_szFileName)
{
    FILE *p_stFile;
    unsigned char bExists;

    bExists = 0;
    p_stFile = fopen(_szFileName, "rb");
    if (p_stFile != NULL) {
        fclose(p_stFile);
        bExists = 1;
    }
    return bExists;
}

unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName)
{
    char *pcPath;
    char *pcVar;
    char cSavedChar2;
    char cSavedChar3;
    unsigned char bResult = 1;
    char szFullPath[260];
    char szSavedCwd[260];

    while (strchr(_p_szStartPath, '/') != NULL)
        *strchr(_p_szStartPath, '/') = '\\';
    while (strchr(_p_szFileName, '/') != NULL)
        *strchr(_p_szFileName, '/') = '\\';

    if ((_p_szStartPath[strlen(_p_szStartPath) - 1] == '\\') || (_p_szStartPath[0] == '\0'))
        sprintf(szFullPath, "%s%s", _p_szStartPath, _p_szFileName);
    else
        sprintf(szFullPath, "%s\\%s", _p_szStartPath, _p_szFileName);

    pcPath = strrchr(szFullPath, '\\');
    if (pcPath != NULL)
    {
        *pcPath = '\0';
        if (_access(szFullPath, 0) == -1)
        {
            *pcPath = '\\';
            pcPath = szFullPath;
            _getcwd(szSavedCwd, sizeof(szSavedCwd));

            if ((pcPath[0] != '\0') && (pcPath[1] == ':'))
            {
                cSavedChar2 = pcPath[2];
                pcPath[2] = '\\';
                cSavedChar3 = pcPath[3];
                pcPath[3] = '\0';
                if (_chdir(pcPath) == -1)
                    bResult = 0;
                pcPath[2] = cSavedChar2;
                pcPath[3] = cSavedChar3;
            }

            while (bResult && (pcVar = strchr(pcPath, '\\')) != NULL)
            {
                *pcVar = '\0';
                if (*pcPath != '\0')
                {
                    if (_chdir(pcPath) == -1)
                    {
                        _mkdir(pcPath);
                        if (_chdir(pcPath) == -1)
                            bResult = 0;
                    }
                    pcPath += strlen(pcPath) + 1;
                    *pcVar = '\\';
                }
                else
                    _chdir("\\");
            }

            if (_chdir(szSavedCwd) == -1)
                bResult = 0;
        }
        return bResult;
    }
    return TRUE;
}

unsigned long __cdecl FIL_fn_ulGetFileSize(char *szFileName)
{
    int iHandle;
    long lLength = 0;

    iHandle = _open(szFileName, _O_BINARY, _S_IREAD);
    if (iHandle != -1) {
        lLength = _filelength(iHandle);
        _close(iHandle);
    }

    return (unsigned long)lLength;
}

unsigned long FUN_0055aec0(struct FIL_tdstGF_ *p_stGF)
{
    unsigned long ulSize;
    unsigned long ulWidth = p_stGF->ulWidth;
    unsigned long ulHeight = p_stGF->ulHeight;
    unsigned long i;

    ulSize = ulWidth * ulHeight;
    if (ulWidth != 1)
        ulWidth /= 2;
    if (ulHeight != 1)
        ulHeight /= 2;
    for (i = 1; i < p_stGF->ucNumberOfLod; i++)
    {
        ulSize += ulWidth * ulHeight;
        if (ulWidth != 1)
            ulWidth /= 2;
        if (ulHeight != 1)
            ulHeight /= 2;
    }
    return ulSize;
}

void FUN_0055af10(struct FIL_tdstGF_ *p_stGF)
{
    if (p_stGF->p_ucBitMap != NULL)
        HMU_fn_vFree(&p_stGF->p_ucBitMap, 1);
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ulFormat = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulWidth = 0;
}

void FUN_0055af40(struct FIL_tdstGF_ *p_stGF)
{
    unsigned long ulWidth = p_stGF->ulWidth;
    unsigned long ulHeight = p_stGF->ulHeight;
    unsigned char *p_ucLine;
    unsigned char *p_ucBitMap;
    unsigned long ulLod, ulNumberOfLod, y;

    p_ucLine = (unsigned char *)HMU_fn_p_vMalloc(ulWidth * p_stGF->ucBytesPerPixel, 1);
    p_ucBitMap = p_stGF->p_ucBitMap;
    if (p_stGF->ucBytesPerPixel == 1)
        p_ucBitMap += 0x400;
    ulNumberOfLod = p_stGF->ucNumberOfLod ? p_stGF->ucNumberOfLod : 1;

    for (ulLod = 0; ulLod < ulNumberOfLod; ulLod++)
    {
        for (y = 0; y < ulHeight / 2; y++)
        {
            memcpy(p_ucLine, p_ucBitMap + y * p_stGF->ucBytesPerPixel * ulWidth, ulWidth * p_stGF->ucBytesPerPixel);
            memcpy(p_ucBitMap + y * p_stGF->ucBytesPerPixel * ulWidth, p_ucBitMap + (ulHeight - 1 - y) * p_stGF->ucBytesPerPixel * ulWidth, ulWidth * p_stGF->ucBytesPerPixel);
            memcpy(p_ucBitMap + (ulHeight - 1 - y) * p_stGF->ucBytesPerPixel * ulWidth, p_ucLine, ulWidth * p_stGF->ucBytesPerPixel);
        }
        p_ucBitMap += ulWidth * ulHeight * p_stGF->ucBytesPerPixel;
        if (ulWidth != 1)
            ulWidth /= 2;
        if (ulHeight != 1)
            ulHeight /= 2;
    }
    HMU_fn_vFree(&p_ucLine, 1);
}

void FUN_0055b0a0(struct FIL_tdstGF_ *p_stGF)
{
    unsigned long i;
    unsigned char ucTemp;

    if (p_stGF->ucBytesPerPixel == 3)
    {
        for (i = 0; i < p_stGF->ulWidth * p_stGF->ulHeight; i++)
        {
            ucTemp = p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel];
            p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel] = p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel + 2];
            p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel + 2] = ucTemp;
        }
    }
}

void FUN_0055b0f0(struct FIL_tdstPixel_ *p_stColor, struct FIL_tdstPixel_ *p_stAdd)
{
    if (p_stColor->lType != p_stAdd->lType)
        return;
    switch (p_stColor->lType)
    {
    case 0:
        p_stColor->a4_uComponent[2].ulValue += p_stAdd->a4_uComponent[2].ulValue;
        p_stColor->a4_uComponent[1].ulValue += p_stAdd->a4_uComponent[1].ulValue;
        p_stColor->a4_uComponent[0].ulValue += p_stAdd->a4_uComponent[0].ulValue;
        p_stColor->a4_uComponent[3].ulValue += p_stAdd->a4_uComponent[3].ulValue;
        break;
    case 1:
        p_stColor->a4_uComponent[0].fValue += p_stAdd->a4_uComponent[0].fValue;
        p_stColor->a4_uComponent[1].fValue += p_stAdd->a4_uComponent[1].fValue;
        p_stColor->a4_uComponent[2].fValue += p_stAdd->a4_uComponent[2].fValue;
        p_stColor->a4_uComponent[3].fValue += p_stAdd->a4_uComponent[3].fValue;
        break;
    }
}

void FUN_0055b160(struct FIL_tdstPixel_ *p_stColor, float fDivisor)
{
    switch (p_stColor->lType)
    {
    case 0:
        p_stColor->a4_uComponent[2].ulValue /= fDivisor;
        p_stColor->a4_uComponent[1].ulValue /= fDivisor;
        p_stColor->a4_uComponent[0].ulValue /= fDivisor;
        p_stColor->a4_uComponent[3].ulValue /= fDivisor;
        break;
    case 1:
        p_stColor->a4_uComponent[0].fValue /= fDivisor;
        p_stColor->a4_uComponent[1].fValue /= fDivisor;
        p_stColor->a4_uComponent[2].fValue /= fDivisor;
        p_stColor->a4_uComponent[3].fValue /= fDivisor;
        break;
    }
}

void FUN_0055b220(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat)
{
    unsigned long ulWidth, ulHeight;
    unsigned char *p_ucDst, *p_ucSrc, *p_ucEnd;
    unsigned long *p_ulDst, *p_ulSrc, *p_ulEnd, ulAlpha;
    unsigned short *p_uwDst, *p_uwSrc, *p_uwEnd;
    struct FIL_tdstPixel_ stColor1, stColor2;

    ulWidth = p_stSource->ulWidth >> 1;
    ulHeight = p_stSource->ulHeight;
    if (p_stSource->ulWidth <= 1)
    {
        p_stDest->ucBytesPerPixel = p_stSource->ucBytesPerPixel;
        p_stDest->ulFormat = p_stSource->ulFormat;
        p_stDest->ulHeight = p_stSource->ulHeight;
        p_stDest->ulWidth = p_stSource->ulWidth;
        p_stDest->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDest->ucBytesPerPixel * p_stDest->ulHeight * p_stDest->ulWidth, 1);
        memcpy(p_stDest->p_ucBitMap, p_stSource->p_ucBitMap, p_stSource->ucBytesPerPixel * p_stSource->ulHeight * p_stSource->ulWidth);
        return;
    }
    p_stDest->ucBytesPerPixel = p_stSource->ucBytesPerPixel;
    p_stDest->ulFormat = p_stSource->ulFormat;
    p_stDest->ulHeight = p_stSource->ulHeight;
    p_stDest->ulWidth = p_stSource->ulWidth >> 1;
    p_stDest->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDest->ucBytesPerPixel * p_stDest->ulHeight * p_stDest->ulWidth, 1);
    p_ulSrc = (unsigned long *)p_stSource->p_ucBitMap;
    p_ulDst = (unsigned long *)p_stDest->p_ucBitMap;
    p_ulEnd = p_ulDst + ulWidth * ulHeight;
    p_uwSrc = (unsigned short *)p_ulSrc;
    p_uwDst = (unsigned short *)p_ulDst;
    p_uwEnd = p_uwDst + ulWidth * ulHeight;
    p_ucSrc = (unsigned char *)p_ulSrc;
    p_ucDst = (unsigned char *)p_ulDst;
    p_ucEnd = p_ucDst + p_stSource->ucBytesPerPixel * ulHeight * ulWidth;
    if (p_stSource->ulFormat == 888)
    {
        while (p_ucDst < p_ucEnd)
        {
            stColor1.lType = 0;
            stColor1.a4_uComponent[2].ulValue = p_ucSrc[0];
            stColor1.a4_uComponent[1].ulValue = p_ucSrc[1];
            stColor1.a4_uComponent[0].ulValue = p_ucSrc[2];
            stColor1.a4_uComponent[3].ulValue = 0;
            stColor2.lType = 0;
            stColor2.a4_uComponent[2].ulValue = p_ucSrc[3];
            stColor2.a4_uComponent[1].ulValue = p_ucSrc[4];
            stColor2.a4_uComponent[0].ulValue = p_ucSrc[5];
            stColor2.a4_uComponent[3].ulValue = 0;
            FUN_0055b0f0(&stColor1, &stColor2);
            FUN_0055b160(&stColor1, 2.0f);
            p_ucDst[0] = (unsigned char)stColor1.a4_uComponent[2].ulValue;
            p_ucDst[1] = (unsigned char)stColor1.a4_uComponent[1].ulValue;
            p_ucDst[2] = (unsigned char)stColor1.a4_uComponent[0].ulValue;
            p_ucDst += 3;
            p_ucSrc += 6;
        }
    }
    else if (p_stSource->ulFormat == 8888)
    {
        while (p_ulDst < p_ulEnd)
        {
            if (ulFormat == 1555)
            {
                ulAlpha = ((p_ulSrc[0] & 0xFF000000) == 0xFF000000 && (p_ulSrc[1] & 0xFF000000) == 0xFF000000) ? 0xFF000000 : 0;
                *p_ulDst = (((p_ulSrc[1] >> 1) & 0x7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F)) | ulAlpha;
            }
            else
                *p_ulDst = ((p_ulSrc[1] >> 1) & 0x7F7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F7F);
            p_ulDst++;
            p_ulSrc += 2;
        }
    }
    else if (p_stSource->ulFormat == 565)
    {
        while (p_uwDst < p_uwEnd)
        {
            *p_uwDst = ((p_uwSrc[1] >> 1) & 0x7BEF) + ((p_uwSrc[0] >> 1) & 0x7BEF);
            p_uwDst++;
            p_uwSrc += 2;
        }
    }
    else if (p_stSource->ulFormat == 4444)
    {
        while (p_uwDst < p_uwEnd)
        {
            *p_uwDst = ((p_uwSrc[1] >> 1) & 0x7777) + ((p_uwSrc[0] >> 1) & 0x7777);
            p_uwDst++;
            p_uwSrc += 2;
        }
    }
    else if (p_stSource->ulFormat == 1555)
    {
        while (p_uwDst < p_uwEnd)
        {
            *p_uwDst = (((p_uwSrc[1] >> 1) & 0x3DEF) + ((p_uwSrc[0] >> 1) & 0x3DEF)) | (p_uwSrc[0] & p_uwSrc[1] & 0x8000);
            p_uwDst++;
            p_uwSrc += 2;
        }
    }
}

void FUN_0055b510(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat)
{
    unsigned long ulWidth, ulHeight;
    long x, y;
    unsigned char *p_ucDst, *p_ucSrc;
    unsigned long *p_ulDst, *p_ulSrc, ulAlpha;
    unsigned short *p_uwDst, *p_uwSrc;
    struct FIL_tdstPixel_ stColor1, stColor2;

    ulWidth = p_stSource->ulWidth;
    ulHeight = p_stSource->ulHeight >> 1;
    if (p_stSource->ulHeight <= 1)
    {
        p_stDest->ucBytesPerPixel = p_stSource->ucBytesPerPixel;
        p_stDest->ulFormat = p_stSource->ulFormat;
        p_stDest->ulHeight = p_stSource->ulHeight;
        p_stDest->ulWidth = p_stSource->ulWidth;
        p_stDest->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDest->ucBytesPerPixel * p_stDest->ulHeight * p_stDest->ulWidth, 1);
        memcpy(p_stDest->p_ucBitMap, p_stSource->p_ucBitMap, p_stSource->ucBytesPerPixel * p_stSource->ulHeight * p_stSource->ulWidth);
        return;
    }
    p_stDest->ucBytesPerPixel = p_stSource->ucBytesPerPixel;
    p_stDest->ulFormat = p_stSource->ulFormat;
    p_stDest->ulHeight = p_stSource->ulHeight >> 1;
    p_stDest->ulWidth = p_stSource->ulWidth;
    p_stDest->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDest->ucBytesPerPixel * p_stDest->ulHeight * p_stDest->ulWidth, 1);
    p_ulSrc = (unsigned long *)p_stSource->p_ucBitMap;
    p_ulDst = (unsigned long *)p_stDest->p_ucBitMap;
    p_uwSrc = (unsigned short *)p_ulSrc;
    p_uwDst = (unsigned short *)p_ulDst;
    p_ucSrc = (unsigned char *)p_ulSrc;
    p_ucDst = (unsigned char *)p_ulDst;
    if (p_stSource->ulFormat == 888)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                stColor1.lType = 0;
                stColor1.a4_uComponent[2].ulValue = p_ucSrc[0];
                stColor1.a4_uComponent[1].ulValue = p_ucSrc[1];
                stColor1.a4_uComponent[0].ulValue = p_ucSrc[2];
                stColor1.a4_uComponent[3].ulValue = 0;
                stColor2.lType = 0;
                stColor2.a4_uComponent[2].ulValue = p_ucSrc[p_stSource->ulWidth * 3];
                stColor2.a4_uComponent[1].ulValue = p_ucSrc[p_stSource->ulWidth * 3 + 1];
                stColor2.a4_uComponent[0].ulValue = p_ucSrc[p_stSource->ulWidth * 3 + 2];
                stColor2.a4_uComponent[3].ulValue = 0;
                FUN_0055b0f0(&stColor1, &stColor2);
                FUN_0055b160(&stColor1, 2.0f);
                p_ucDst[0] = (unsigned char)stColor1.a4_uComponent[2].ulValue;
                p_ucDst[1] = (unsigned char)stColor1.a4_uComponent[1].ulValue;
                p_ucDst[2] = (unsigned char)stColor1.a4_uComponent[0].ulValue;
                p_ucDst += 3;
                p_ucSrc += 3;
            }
            p_ucSrc += p_stSource->ulWidth * 3;
        }
    }
    if (p_stSource->ulFormat == 8888)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                if (ulFormat == 1555)
                {
                    ulAlpha = ((p_ulSrc[0] & 0xFF000000) == 0xFF000000 && (p_ulSrc[p_stSource->ulWidth] & 0xFF000000) == 0xFF000000) ? 0xFF000000 : 0;
                    *p_ulDst = (((p_ulSrc[p_stSource->ulWidth] >> 1) & 0x7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F)) | ulAlpha;
                }
                else
                    *p_ulDst = ((p_ulSrc[p_stSource->ulWidth] >> 1) & 0x7F7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F7F);
                p_ulDst++;
                p_ulSrc++;
            }
            p_ulSrc += p_stSource->ulWidth;
        }
    }
    else if (p_stSource->ulFormat == 565)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                *p_uwDst = ((p_uwSrc[p_stSource->ulWidth] >> 1) & 0x7BEF) + ((p_uwSrc[0] >> 1) & 0x7BEF);
                p_uwDst++;
                p_uwSrc++;
            }
            p_uwSrc += p_stSource->ulWidth;
        }
    }
    else if (p_stSource->ulFormat == 4444)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                *p_uwDst = ((p_uwSrc[p_stSource->ulWidth] >> 1) & 0x7777) + ((p_uwSrc[0] >> 1) & 0x7777);
                p_uwDst++;
                p_uwSrc++;
            }
            p_uwSrc += p_stSource->ulWidth;
        }
    }
    else if (p_stSource->ulFormat == 1555)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                *p_uwDst = (((p_uwSrc[p_stSource->ulWidth] >> 1) & 0x3DEF) + ((p_uwSrc[0] >> 1) & 0x3DEF)) | (p_uwSrc[0] & p_uwSrc[p_stSource->ulWidth] & 0x8000);
                p_uwDst++;
                p_uwSrc++;
            }
            p_uwSrc += p_stSource->ulWidth;
        }
    }
}

void FUN_0055b8c0(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat)
{
    struct FIL_tdstGF_ stTemp;

    FUN_0055b220(&stTemp, p_stSource, ulFormat);
    FUN_0055b510(p_stDest, &stTemp, ulFormat);
    FUN_0055af10(&stTemp);
}

#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include "FIL/Specif/PC_Pict.h"

struct FIL_tdstPixel_
{
    long lType;
    union { unsigned long ulValue; float fValue; } a4_uComponent[4];
};

#define FIL_PATH_BUFFER(i) (FIL_g_aaszPathRegistry[i])
#define FIL_PATH_BUFFER_SIZE  0x104
#define FIL_PC_M_ulGetTempPath(ulSize, szOut) GetTempPathA((ulSize), (szOut))
#define FIL_PATH_BUFFER_COUNT 11
char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];

void __cdecl FIL_PC_fn_vSearchOneDirectory(struct FIL_tdstFileNameList_* hFileNameList, char *szPattern, unsigned long ulAttrib);

#define _S_IREAD        0000400

void __cdecl FIL_fn_vDestroyOnElementInFileNameList(struct FIL_tdstFileNameListElement_* hFileNameListElement);

char *__cdecl fn_szGetEngineDLLPath(void)
{
    return FIL_PATH_BUFFER(1);
}

char *FUN_0055a930(void)
{
    static char szDefaultSaveDir[260];
    static char szSaveDir[260];
    char szIniFile[260];

    if (szDefaultSaveDir[0] == 0)
        strcpy(szDefaultSaveDir, "SaveGame");
    GetWindowsDirectory(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileString("Rayman Arena", "SaveDir", szDefaultSaveDir, szSaveDir, sizeof(szSaveDir), szIniFile);
    return szSaveDir;
}

void fn_vComputeTempDataPath(void)
{
    char  *szTemp = FIL_PATH_BUFFER(10);
    size_t ulLen;

    FIL_PC_M_ulGetTempPath(FIL_PATH_BUFFER_SIZE, szTemp);

    if (szTemp[strlen(szTemp) - 1] == '\\' || szTemp[strlen(szTemp) - 1] == '/')
        szTemp[strlen(szTemp) - 1] = '\0';
}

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

void FUN_0055b8c0(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat)
{
    struct FIL_tdstGF_ stTemp;

    FUN_0055b220(&stTemp, p_stSource, ulFormat);
    FUN_0055b510(p_stDest, &stTemp, ulFormat);
    FUN_0055af10(&stTemp);
}

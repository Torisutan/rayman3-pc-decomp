#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include "FIL.h"
#include "HMU.h"
#include "LST.h"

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
    GetPrivateProfileString("RaymanM", "SaveDir", szDefaultSaveDir, szSaveDir, sizeof(szSaveDir), szIniFile);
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

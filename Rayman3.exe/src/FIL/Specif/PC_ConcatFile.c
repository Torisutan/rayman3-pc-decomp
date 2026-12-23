#include <stdio.h>
#include "FIL.h"

#define s_fread       fread
#include "ERM.h"
#include "FMN.h"

void __cdecl fn_vDestroyConcatFileHandle(struct FIL_tdstConcatFile_* hConcatFile);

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

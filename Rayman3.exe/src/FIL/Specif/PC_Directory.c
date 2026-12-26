#include <stdio.h>
#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include <io.h>
#include "SVG.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_Directory.h"

#define FIL_g_szSearchPathPrefix ("")

void __cdecl FIL_PC_fn_vAddMatchToFileNameList(struct FIL_tdstFileNameList_* hFileNameList,
                                                char *szBase,
                                                struct _finddata_t *p_stFindData,
                                                unsigned long ulAttribMask)
{
    struct FIL_tdstFileNameListElement_* p_stElem;

    if ((p_stFindData->attrib & ulAttribMask) && strcmp(p_stFindData->name, ".") && strcmp(p_stFindData->name, ".."))
    {
        p_stElem = (struct FIL_tdstFileNameListElement_*)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameListElement_), 1);
        LST2_M_DynamicInitElement(p_stElem);
        if (*szBase != '\0')
        {
            p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(szBase) + strlen(p_stFindData->name) + 2, 1);
            sprintf(p_stElem->szFileName, "%s\\%s", szBase, p_stFindData->name);
        }
        else
        {
            p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(p_stFindData->name) + 1, 1);
            sprintf(p_stElem->szFileName, "%s", p_stFindData->name);
        }
        LST2_M_DynamicAddTail(&hFileNameList->hFileNameListAnchor, p_stElem);
    }
}

void __cdecl FIL_fn_vSearchInFile(struct FIL_tdstFileNameList_* hFileNameList,
                                            char *szPattern,
                                            unsigned long ulAttrib)
{
    long               _FindHandle;
    struct _finddata_t finddata;

    _FindHandle = _findfirst(szPattern, &finddata);
    if (_FindHandle != -1) {
        FIL_PC_fn_vAddMatchToFileNameList(hFileNameList, FIL_g_szSearchPathPrefix,
                                    &finddata, ulAttrib);
        while (_findnext(_FindHandle, &finddata) != -1) {
            FIL_PC_fn_vAddMatchToFileNameList(hFileNameList, FIL_g_szSearchPathPrefix,
                                        &finddata, ulAttrib);
        }
        _findclose(_FindHandle);
    }
}

void FUN_0055e1c0(struct FIL_tdstPictureFile_ *p_stFile, char *p_szName, char *p_szMode, unsigned char bInMemory)
{
    if (!bInMemory)
    {
        p_stFile->bInMemory = 0;
        p_stFile->p_cData = (char *)fopen(p_szName, p_szMode);
        p_stFile->p_cStart = NULL;
    }
    else
    {
        p_stFile->bInMemory = 1;
        p_stFile->p_cData = p_szName;
        p_stFile->p_cStart = p_szName;
    }
}

void FUN_0055e200(struct FIL_tdstPictureFile_ *p_stFile)
{
    if (!p_stFile->bInMemory)
        fclose((FILE *)p_stFile->p_cData);
}

unsigned long FUN_0055e220(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile)
{
    if (!p_stFile->bInMemory)
        return fread(p_vBuffer, ulSize, ulNumber, (FILE *)p_stFile->p_cData);
    memcpy(p_vBuffer, p_stFile->p_cData, ulSize * ulNumber);
    p_stFile->p_cData += ulSize * ulNumber;
    return ulSize * ulNumber;
}

unsigned long FUN_0055e270(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile)
{
    if (!p_stFile->bInMemory)
        return fwrite(p_vBuffer, ulSize, ulNumber, (FILE *)p_stFile->p_cData);
    memcpy(p_stFile->p_cData, p_vBuffer, ulSize * ulNumber);
    p_stFile->p_cData += ulSize * ulNumber;
    return ulSize * ulNumber;
}

void FUN_0055e2c0(struct FIL_tdstPictureFile_ *p_stFile, long lOffset)
{
    if (!p_stFile->bInMemory)
        fseek((FILE *)p_stFile->p_cData, lOffset, SEEK_SET);
    else
        p_stFile->p_cData = p_stFile->p_cStart + lOffset;
}

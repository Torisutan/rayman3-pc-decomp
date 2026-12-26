#include <windows.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "TMP.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"

#define C_SnapShotPath "SnapShot\\"
#define C_MaxSnapShot 100

long DAT_005bf0d0 = -1;
long DAT_005bf0d4 = -1;
char DAT_005bf0d8[] = C_SnapShotPath "*.Bmp";
unsigned long DAT_005e6a04;

extern int DAT_007a77d8;
extern char DAT_005bf694[];

unsigned char FIL_fn_bIsFileExist(char *p_szFileName);
void FUN_00445630(char *szSection, char *szKey, long lSize, char *szValue);
BOOL FUN_004914b0(short hDevice, short hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBitMap);
void FUN_0055b900(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c850(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055cb70(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055cfd0(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

void FUN_00464a20(void)
{
    char szFormat[4];
    struct FIL_tdstGF_ stGF;
    char szFileName[260];
    unsigned char bFree;

    stGF.ulWidth = g_stEngineStructure.a_stViewportAttr[4].dwWidth;
    stGF.ulHeight = g_stEngineStructure.a_stViewportAttr[4].dwHeight;
    stGF.ucNumberOfLod = 0;
    stGF.ucBytesPerPixel = 3;
    stGF.ulFormat = 888;
    stGF.p_ucBitMap = HMU_fn_p_vMalloc(stGF.ulWidth * stGF.ulHeight * 3, 1);
    FUN_004914b0(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[4], stGF.ulWidth, stGF.ulHeight, stGF.p_ucBitMap);

    bFree = 0;
    while (!bFree && DAT_005e6a04 < 10000)
    {
        bFree = 1;
        sprintf(szFileName, "SnapShot\\Snap%04d.bmp", DAT_005e6a04);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        sprintf(szFileName, "SnapShot\\Snap%04d.jpg", DAT_005e6a04);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        sprintf(szFileName, "SnapShot\\Snap%04d.png", DAT_005e6a04);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        sprintf(szFileName, "SnapShot\\Snap%04d.gf", DAT_005e6a04);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        DAT_005e6a04++;
    }
    DAT_005e6a04--;

    strcpy(szFormat, "Bmp");
    FUN_00445630("Rayman3", "SnapShotFormat", sizeof(szFormat), szFormat);
    sprintf(szFileName, "SnapShot\\Snap%04d.%s", DAT_005e6a04, szFormat);
    if (!_stricmp(szFormat, "Bmp"))
        FUN_0055c850(szFileName, &stGF);
    else if (!_stricmp(szFormat, "Jpg"))
        FUN_0055cfd0(szFileName, &stGF);
    else if (!_stricmp(szFormat, "Png"))
        FUN_0055cb70(szFileName, &stGF);
    else if (!_stricmp(szFormat, "Gf"))
        FUN_0055b900(szFileName, &stGF);
    TMP_M_Free(stGF.p_ucBitMap);
}

int FUN_00464c40(char *p_szLevelName, char *p_szSnapShotName)
{
    char szFileName[24];
    char *p_szNumber;
    unsigned long i;

    i = 0;
    sprintf(szFileName, "%s%s%02d.bmp", C_SnapShotPath, p_szLevelName, i);
    p_szNumber = szFileName + strlen(p_szLevelName) + strlen(C_SnapShotPath);
    while (FIL_fn_bIsFileExist(szFileName) && i < C_MaxSnapShot)
    {
        i++;
        sprintf(p_szNumber, "%02d.bmp", i);
    }
    if (i < C_MaxSnapShot)
    {
        strncpy(p_szSnapShotName, szFileName + strlen(C_SnapShotPath), strlen(p_szLevelName) + 2);
        return 1;
    }
    return 0;
}

long FUN_00464ce0(void)
{
    struct _finddata_t stFindData;
    struct tdstUnknownFileEntry_ *p_stEntry;
    long hFind;
    long i;

    i = -1;
    DAT_007a77d8 = 1;
    DAT_005bf0d4 = -1;
    strcpy(DAT_005bf0d8 + strlen(C_SnapShotPath "Snap%04d."), DAT_005bf694);
    hFind = _findfirst(DAT_005bf0d8, &stFindData);
    if (hFind != -1)
    {
        i = 0;
        p_stEntry = g_aFileEntryArray;
        while (1)
        {
            strncpy(p_stEntry->DateTime, stFindData.name, 25);
            DAT_005bf0d4++;
            if (_findnext(hFind, &stFindData))
                break;
            i++;
            if (DAT_005bf0d0 == C_MaxSnapShot)
            {
                i = 0;
                p_stEntry = g_aFileEntryArray;
            }
            else
                p_stEntry++;
        }
        DAT_005bf0d4 = (DAT_005bf0d4 > C_MaxSnapShot) ? C_MaxSnapShot - 1 : i;
    }
    if (DAT_005bf0d0 == -1)
        DAT_005bf0d0 = i;
    return i;
}

long FUN_00464db0(char *p_szFileName, int bSame)
{
    if (DAT_005bf0d0 != -1)
    {
        if (!bSame)
        {
            DAT_005bf0d0--;
            if (DAT_005bf0d0 == -1)
                DAT_005bf0d0 = DAT_005bf0d4;
        }
        strcpy(p_szFileName, C_SnapShotPath);
        strcat(p_szFileName, g_aFileEntryArray[DAT_005bf0d0].DateTime);
        return DAT_005bf0d0;
    }
    return -1;
}

long FUN_00464e40(char *p_szFileName, int bSame)
{
    long lCurrent;

    if (DAT_005bf0d0 != -1)
    {
        if (!bSame)
        {
            DAT_005bf0d0++;
            if (DAT_005bf0d0 > DAT_005bf0d4)
                DAT_005bf0d0 = 0;
        }
        lCurrent = DAT_005bf0d0;
        strcpy(p_szFileName, C_SnapShotPath);
        strcat(p_szFileName, g_aFileEntryArray[DAT_005bf0d0].DateTime);
        return lCurrent;
    }
    return -1;
}

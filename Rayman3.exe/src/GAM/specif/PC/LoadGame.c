#include "GAM.h"

#include "SVG.h"
#include "DPT.h"

extern char *DAT_005bdb38[];
extern char *DAT_005bdb70[];
extern char *DAT_005bdbd0[];
extern unsigned char DAT_005bdc9c;
extern long DAT_005bdca0;
extern long DAT_005bdca4;
extern char DAT_007d9e70[];

#pragma optimize("", on)

char *FUN_004464b0(void);

void GAM_fn_vTreatExeParameters(void)
{
    g_cIsLevelOk = 0;
    if (strstr(GAM_PC_fn_szGetCmdLine(), "-level:"))
    {
        char szLevelName[40] = " ";

        sscanf(strstr(GAM_PC_fn_szGetCmdLine(), "-level:") + strlen("-level:"), "%s", szLevelName);
        fn_vSetFirstLevelName(szLevelName);
        g_cIsLevelOk = 1;
    }
    if (!FUN_00485bd0())
    {
        Erm_fn_iMessageBox("Graphics Dll not found, run install", "Setup problem", MB_TOPMOST | MB_ICONHAND);
        exit(-1);
    }
    FUN_00444d80();
}

void FUN_00445630(char *szSection, char *szKey, long lSize, char *szValue)
{
    char szIniFile[260];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA(szSection, szKey, szValue, szValue, lSize, szIniFile);
}

void FUN_004456c0(char *szSection, char *szKey, char *szValue)
{
    char szIniFile[260];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    WritePrivateProfileStringA(szSection, szKey, szValue, szIniFile);
}

int FUN_00445740(char *szLevelName)
{
    char *szCDLevelName;
    int i;

    i = 0;
    while (DAT_005bdb38[i])
    {
        szCDLevelName = DAT_005bdb38[i++];
        if (strcmp(_strlwr(szCDLevelName), _strlwr(szLevelName)) == 0)
            return 0;
    }
    i = 0;
    while (DAT_005bdb70[i])
    {
        szCDLevelName = DAT_005bdb70[i++];
        if (strcmp(_strlwr(szCDLevelName), _strlwr(szLevelName)) == 0)
            return 1;
    }
    i = 0;
    while (DAT_005bdbd0[i])
    {
        szCDLevelName = DAT_005bdbd0[i++];
        if (strcmp(_strlwr(szCDLevelName), _strlwr(szLevelName)) == 0)
            return 2;
    }
    return 3;
}

int FUN_00445880(void)
{
    if (strlen(g_stEngineStructure.szNextLevelName))
        return FUN_00445740(g_stEngineStructure.szNextLevelName);
    if (strlen(g_stEngineStructure.szLevelName))
        return FUN_00445740(g_stEngineStructure.szLevelName);
    return 0;
}

char *FUN_00445db0(void)
{
    static char szTexturesFile[256];
    char szIniFile[260];
    char szSection[256];
    char szQuality[256];
    char *szVolumeName;

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szSection, "Rayman3");
    GetPrivateProfileStringA(szSection, "TexturesQuality", "", szQuality, 255, szIniFile);
    if (strlen(szQuality))
        atoi(szQuality);
    DAT_005bdc9c = 32;
    switch (FUN_00445880())
    {
    case 0:
        szVolumeName = FUN_004464b0();
        if (strcmp(szVolumeName, "R3_CD2") == 0)
        {
            if (DAT_005bdc9c == 16)
                sprintf(szTexturesFile, "Tex16_1.cnt");
            else
                sprintf(szTexturesFile, "Tex32_1.cnt");
        }
        else
        {
            if (DAT_005bdc9c == 16)
                sprintf(szTexturesFile, "Tex16_2.cnt");
            else
                sprintf(szTexturesFile, "Tex32_2.cnt");
        }
        break;
    case 1:
        if (DAT_005bdc9c == 16)
            sprintf(szTexturesFile, "Tex16_1.cnt");
        else
            sprintf(szTexturesFile, "Tex32_1.cnt");
        break;
    case 2:
        if (DAT_005bdc9c == 16)
            sprintf(szTexturesFile, "Tex16_2.cnt");
        else
            sprintf(szTexturesFile, "Tex32_2.cnt");
        break;
    }
    return szTexturesFile;
}

char *FUN_00445ef0(void)
{
    static char szTexturesPath[256];

    sprintf(szTexturesPath, "%sbin\\%s", g_stDataPath.szGameData, FUN_00445db0());
    return szTexturesPath;
}

char *FUN_00445f20(void)
{
    static char szVignettesFile[256];
    char szIniFile[260];
    char szSection[256];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szSection, "Rayman3");
    GetPrivateProfileStringA(szSection, "VignettesFile", "", szVignettesFile, 255, szIniFile);
    return szVignettesFile;
}

long FUN_00445fc0(void)
{
    char szIniFile[260];

    if (DAT_005bdca0 == -1)
    {
        GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
        strcat(szIniFile, "/UbiSoft/Ubi.ini");
        DAT_005bdca0 = GetPrivateProfileIntA("Rayman3", "ModemQuality", 1, szIniFile);
    }
    return DAT_005bdca0;
}

long FUN_00446040(void)
{
    char szIniFile[260];

    if (DAT_005bdca4 == -2)
    {
        GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
        strcat(szIniFile, "/UbiSoft/Ubi.ini");
        DAT_005bdca4 = GetPrivateProfileIntA("Rayman3", "UDPPort", -1, szIniFile);
    }
    return DAT_005bdca4;
}

#pragma optimize("", off)
char *FUN_004464b0(void)
{
    static char szVolumeName[128];

    strcpy(szVolumeName, "");
    GetVolumeInformationA(DAT_007d9e70, szVolumeName, 128, NULL, NULL, NULL, NULL, 0);
    return szVolumeName;
}

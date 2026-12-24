#include "GAM.h"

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

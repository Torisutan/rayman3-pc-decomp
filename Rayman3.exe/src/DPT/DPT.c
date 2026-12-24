#include <windows.h>
#include <string.h>
#include "DPT.h"

void fn_vSetEngineDLLPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szEngineDLL, _p_szPath);
}

char* fn_szGetEngineDLLPath(void)
{
    return g_stDataPath.szEngineDLL;
}

void fn_vSetGameDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szGameData, _p_szPath);
    strupr(g_stDataPath.szGameData);
}

char* fn_szGetGameDataPath(void)
{
    return g_stDataPath.szGameData;
}

void fn_vSetSaveGameDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szSaveGame, _p_szPath);
}

char* FUN_0055a930(void)
{
    static char szSaveDir[260];
    char szIniFile[260];

    if (g_stDataPath.szSaveGame[0] == 0)
        strcpy(g_stDataPath.szSaveGame, "SaveGame");
    GetWindowsDirectory(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileString("Rayman Arena", "SaveDir", g_stDataPath.szSaveGame, szSaveDir, sizeof(szSaveDir), szIniFile);
    return szSaveDir;
}

void FUN_0055a9e0(char* _p_szPath)
{
    strcpy(g_stDataPath.szVideo, _p_szPath);
}

char* FUN_0055aa00(void)
{
    return g_stDataPath.szVideo;
}

void fn_vSetWorldDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szWorld, _p_szPath);
}

void fn_vSetLevelsDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szLevels, _p_szPath);
}

char* fn_szGetLevelsDataPath(void)
{
    return g_stDataPath.szLevels;
}

void fn_vSetSoundDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szSound, _p_szPath);
}

void fn_vSetVignettesDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szVignettes, _p_szPath);
}

char* fn_szGetVignettesDataPath(void)
{
    return g_stDataPath.szVignettes;
}

void fn_vSetOptionsDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szOptions, _p_szPath);
}

void fn_vComputeTempDataPath(void)
{
    GetTempPath(sizeof(g_stDataPath.szTemp), g_stDataPath.szTemp);

    if (g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] == '\\' || g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] == '/')
        g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] = '\0';
}

#include "GAM.h"

#include "SVG.h"
#include "DPT.h"

#include "INO.h"
#include "GLI/Specif/PC_Device.h"

extern long DAT_005d29bc;
extern long DAT_005d29c0;
void FUN_00401100();
void GLI_PC_fn_vParseTexturesMemIni(char *p_szTexturesMem);

#pragma optimize("", on)

char *FUN_004464b0(void);

char *DAT_005bdb38[] =
{
    "MenuMap", "toudi_00", "snipe_00", "raz_map", "crush", "sentinel", "ballmap", "commando",
    "ship_map", "BonusTXT", "menumap", "ten_map", NULL
};
char *DAT_005bdb70[] =
{
    "intro_10", "intro_15", "intro_17", "intro_20", "menu_00", "sk8_00", "wood_11", "wood_10",
    "wood_19", "wood_50", "menu_10", "sk8_10", "swamp_60", "swamp_82", "swamp_81", "swamp_83",
    "swamp_50", "swamp_51", "moor_00", "moor_30", "moor_60", "moor_19", "menu_20", NULL
};
char *DAT_005bdbd0[] =
{
    "sk8_20", "knaar_10", "knaar_20", "knaar_30", "knaar_45", "knaar_60", "knaar_69", "knaar_70",
    "menu_30", "flash_20", "flash_30", "flash_10", "sea_10", "mount_50", "mount_4x", "fact_40",
    "fact_50", "fact_55", "fact_34", "fact_22", "tower_10", "tower_20", "tower_30", "tower_40",
    "lept_15", "staff", "endgame", NULL
};
char *DAT_005bdc40[] =
{
    "ubi.bik", "trailer.bik", NULL
};
char *DAT_005bdc4c[] =
{
    "intro.bik", "menu10.bik", "swamp51.bik", "balloon.bik", "bulb.bik", "harry.bik", "james.bik",
    "toilet.bik", NULL
};
char *DAT_005bdc70[] =
{
    "fact22.bik", "kna60.bik", "menu20.bik", "menu30.bik", "mount4x.bik", "outro.bik",
    "brkplier.bik", "crzplier.bik", "hammer.bik", "satyr.bik", NULL
};
unsigned char DAT_005bdc9c = 32;
long DAT_005bdca0 = -1;
long DAT_005bdca4 = -2;
long DAT_007d9cc4;
unsigned char DAT_007d9df0;
char DAT_007d9e70[4];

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

void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue)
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

int FUN_004458d0(char *szVideoName)
{
    char *szCDVideoName;
    int i;

    if (DAT_007d9cc4)
        return 0;
    i = 0;
    while (DAT_005bdc40[i])
    {
        szCDVideoName = DAT_005bdc40[i++];
        if (strcmp(_strlwr(szCDVideoName), _strlwr(szVideoName)) == 0)
            return 0;
    }
    i = 0;
    while (DAT_005bdc4c[i])
    {
        szCDVideoName = DAT_005bdc4c[i++];
        if (strcmp(_strlwr(szCDVideoName), _strlwr(szVideoName)) == 0)
            return 1;
    }
    i = 0;
    while (DAT_005bdc70[i])
    {
        szCDVideoName = DAT_005bdc70[i++];
        if (strcmp(_strlwr(szCDVideoName), _strlwr(szVideoName)) == 0)
            return 2;
    }
    return 3;
}

void FUN_00445a10(char *szVideoName)
{
    char szIniFile[260];
    char szLanguage[256];
    char szTitle[256];
    char szMessage[256];
    char *szVolumeName;

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA("Rayman3", "Language", "English", szLanguage, 255, szIniFile);
    switch (FUN_004458d0(szVideoName))
    {
    case 1:
        szVolumeName = FUN_004464b0();
        if (_stricmp(szLanguage, "French") == 0)
        {
            sprintf(szMessage, "Veuillez insérer le CD 2 dans votre lecteur CD-ROM.");
            sprintf(szTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Spanish") == 0)
        {
            sprintf(szMessage, "Introduce el CD 2 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szTitle, "CD de %s no válido", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Italian") == 0)
        {
            sprintf(szMessage, "Inserisci il CD 2 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "German") == 0)
        {
            sprintf(szMessage, "Bitte legen Sie CD 2 von Rayman 3 in Ihr CD-ROM Laufwerk ein.");
            sprintf(szTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szMessage, "Please insert the CD 2 in the CD-ROM drive.");
            sprintf(szTitle, "%s CD not found", "Rayman III");
        }
        while (_stricmp(szVolumeName, "R3_CD2") != 0)
        {
            if (Erm_fn_iMessageBox(szMessage, szTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = FUN_004464b0();
        }
        break;
    case 2:
        szVolumeName = FUN_004464b0();
        if (_stricmp(szLanguage, "French") == 0)
        {
            sprintf(szMessage, "Veuillez insérer le CD 3 dans votre lecteur CD-ROM.");
            sprintf(szTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Spanish") == 0)
        {
            sprintf(szMessage, "Introduce el CD 3 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szTitle, "CD de %s no válido", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Italian") == 0)
        {
            sprintf(szMessage, "Inserisci il CD 3 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "German") == 0)
        {
            sprintf(szMessage, "Bitte legen Sie CD 3 von Rayman 3 in Ihr CD-ROM Laufwerk ein.");
            sprintf(szTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szMessage, "Please insert the CD 3 in the CD-ROM drive.");
            sprintf(szTitle, "%s CD not found", "Rayman III");
        }
        while (_stricmp(szVolumeName, "R3_CD3") != 0)
        {
            if (Erm_fn_iMessageBox(szMessage, szTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = FUN_004464b0();
        }
        break;
    }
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

void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szSection[256];
    char szIniFile[260];
    char szValue[256];
    long lDynamicShadows;

    strcpy(szSection, "Rayman3");
    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA(szSection, "GLI_Mode", "1 - 640 x 480 x 16", szValue, 255, szIniFile);
    FUN_004704e0(szValue);
    FUN_00470650(GetPrivateProfileIntA(szSection, "Adapter", 0, szIniFile));
    GetPrivateProfileStringA(szSection, "Identifier", "", szValue, 255, szIniFile);
    FUN_00470570(szValue);
    FUN_00470660(GetPrivateProfileIntA(szSection, "TexturesCompressed", 0, szIniFile));
    FUN_00470630(GetPrivateProfileIntA(szSection, "TnL", 0, szIniFile));
    FUN_00470640(GetPrivateProfileIntA(szSection, "TriLinear", 0, szIniFile));
    lDynamicShadows = GetPrivateProfileIntA(szSection, "DynamicShadows", 0, szIniFile);
    FUN_00401100(lDynamicShadows, GetPrivateProfileIntA(szSection, "StaticShadows", 0, szIniFile));
    FUN_00401100(GetPrivateProfileIntA(szSection, "Outline", 0, szIniFile));
    GetPrivateProfileStringA(szSection, "TexturesMem", "Agp", szValue, 255, szIniFile);
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    GetPrivateProfileStringA(szSection, "SoundOnHD", "0", szValue, 260, szIniFile);
    sscanf(szValue, "%d", &DAT_005d29bc);
    GetPrivateProfileStringA(szSection, "Complete", "1", szValue, 260, szIniFile);
    sscanf(szValue, "%d", &DAT_005d29c0);
    DAT_007d9df0 = 0;
    DAT_005c67c8 = GetPrivateProfileIntA(szSection, "Camera_HorizontalAxis", 2, szIniFile);
    DAT_005c67cc = GetPrivateProfileIntA(szSection, "Camera_VerticalAxis", 5, szIniFile);
    GetPrivateProfileStringA(szSection, "StartDirectory", "Gamedata", szValue, 260, szIniFile);
    fn_vSetGameDataPath(szValue);
    GetPrivateProfileStringA(szSection, "SingleProcessor", "No", szValue, 260, szIniFile);
    if (_stricmp(szValue, "Yes") == 0)
        SetProcessAffinityMask(GetCurrentProcess(), 1);
    FUN_00445fc0();
    FUN_00446040();
}

#pragma optimize("", off)
char *FUN_004464b0(void)
{
    static char szVolumeName[128];

    strcpy(szVolumeName, "");
    GetVolumeInformationA(DAT_007d9e70, szVolumeName, 128, NULL, NULL, NULL, NULL, 0);
    return szVolumeName;
}

extern char g_szCDRomPath[];
extern char DAT_007d9e70[];
#pragma optimize("", off)
void FUN_004464f0(void)
{
    DWORD dwDrives;
    char szLanguage[256];
    char szIniFile[260];
    char szWindowTitle[260];
    BOOL bFound;
    char szErrorText[260];
    int i;

    dwDrives = GetLogicalDrives();
    strcpy(DAT_007d9e70, "A:\\");
    bFound = FALSE;
    g_szCDRomPath[0] = 0;
    while (!bFound)
    {
        for (i = 0; i < 32; i++)
        {
            if (dwDrives & (1 << i))
            {
                DAT_007d9e70[0] = (char)(i + 'A');
                if (GetDriveTypeA(DAT_007d9e70) == DRIVE_CDROM)
                {
                    char *szVolumeName = FUN_004464b0();

                    if (!stricmp(szVolumeName, "R3_CD2") || !stricmp(szVolumeName, "R3_CD3"))
                    {
                        sprintf(g_szCDRomPath, "%c:%s", i + 'A', "\\program files\\Ubi Soft\\Rayman3");
                        bFound = TRUE;
                        break;
                    }
                }
            }
        }
        if (bFound)
            break;
        GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
        strcat(szIniFile, "/UbiSoft/Ubi.ini");
        GetPrivateProfileStringA("Rayman3", "Language", "English", szLanguage, 255, szIniFile);
        if (!stricmp(szLanguage, "French"))
        {
            sprintf(szErrorText, "Veuillez insérer le CD 2 ou le CD 3 dans votre lecteur CD-ROM.");
            sprintf(szWindowTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            sprintf(szErrorText, "Introduce el CD 2 o CD 3 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szWindowTitle, "CD de %s no válido", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            sprintf(szErrorText, "Inserisci il CD 2 o CD 3 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szWindowTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "German"))
        {
            sprintf(szErrorText, "Bitte legen Sie CD 2 oder CD 3 von Rayman 3 in Ihr CD-ROM Laufwerk ein..");
            sprintf(szWindowTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szErrorText, "Please insert the CD 2 or the CD 3 in the CD-ROM drive.");
            sprintf(szWindowTitle, "%s CD not found", "Rayman III");
        }
        if (Erm_fn_iMessageBox(szErrorText, szWindowTitle, MB_RETRYCANCEL) == IDCANCEL)
            exit(-1);
    }
}
#pragma optimize("", on)

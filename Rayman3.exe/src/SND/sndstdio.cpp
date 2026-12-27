#include <stdio.h>
#include <string.h>
#include "SND/sndtype.h"

extern "C"
{
extern int  DAT_005be748;
extern char g_szCDRomPath[];
extern char DAT_005d28b8[];
unsigned char FUN_004475a0(void);
void FUN_00447860(void);
void FUN_00447890(void);

FILE *FUN_00424aa0(const char *czName, const char *czMode)
{
    char  a260_cName[260];
    char  a256_cName[256];
    char *szName = a260_cName;
    FILE *p_File;

    if (!DAT_005be748 && FUN_004475a0())
        FUN_00447860();
    p_File = fopen(czName, czMode);
    if (!p_File)
    {
        strcpy(a260_cName, czName);
        _strlwr(a260_cName);
        if (DAT_005d28b8[0] && strstr(a260_cName, DAT_005d28b8) == a260_cName)
            szName = a260_cName + strlen(DAT_005d28b8) + 1;
        p_File = fopen(szName, czMode);
        if (!p_File && g_szCDRomPath[0])
        {
            strcpy(a256_cName, szName);
            sprintf(szName, "%s\\%s", g_szCDRomPath, a256_cName);
            p_File = fopen(szName, czMode);
            strcpy(szName, a256_cName);
        }
    }
    if (!DAT_005be748 && FUN_004475a0())
        FUN_00447890();
    return p_File;
}

int FUN_00424bd0(FILE *p_File)
{
    return fclose(p_File);
}

int FUN_00424be0(FILE *p_File, const fpos_t *p_stPos)
{
    return fsetpos(p_File, p_stPos);
}

int FUN_00424bf0(FILE *p_File, long lOffset, int iFrom)
{
    fseek(p_File, lOffset, iFrom);
    return ftell(p_File);
}

int FUN_00424c10(FILE *p_File)
{
    return ftell(p_File);
}

unsigned int FUN_00424c20(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fread(pv_Data, uiSize, uiCount, p_File);
}

int FUN_00424c30(FILE *p_File)
{
    return feof(p_File);
}

SndBool SND_CALL SND_fn_bLoadDataInMemAndSwap(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset, SndBool bSwap)
{
    return 0;
}

SndBool SND_CALL SND_fn_bLoadDataInMem(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset)
{
    return 0;
}

SndBool SND_CALL SND_fn_bLoadBinaryBank(int _iBankNum)
{
    return 0;
}

SndBool SND_CALL SND_fn_bGetOneDataDirectory(int id, char *czDir, int iMaxChar)
{
    return 0;
}
}

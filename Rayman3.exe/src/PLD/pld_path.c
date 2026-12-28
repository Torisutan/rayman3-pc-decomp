#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "DPT.h"
#include "FMN.h"
#include "GAM.h"
#include "PLD.h"
#include "SVG.h"
#include "LDR/Specif/u_string.h"

char* (*a_p_fn_szNameFunction[217])(char*) =
{
    PLD_szFixName,
    PLD_szLevelName,
    PLD_szTransitionName, PLD_szTransitionName,
    PLD_szVertexBufferName,
    PLD_szFixKeyFramesName,
    PLD_szLvlKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName, PLD_szKeyFramesName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName, PLD_szAnimationName,
    PLD_szLanguageName, PLD_szLanguageName, PLD_szLanguageName, PLD_szLanguageName,
    PLD_szLanguageName, PLD_szLanguageName, PLD_szLanguageName, PLD_szLanguageName,
    PLD_szLanguageName, PLD_szLanguageName
};
unsigned char bUseMultiPath = 0;
char PLD_g_szAreaFileName[256];

char* PLD_szFixName(void)
{
    return strcpy(PLD_g_szAreaFileName, "fix");
}

char* PLD_szLevelName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\%s", szName, szName);
    return PLD_g_szAreaFileName;
}

char* PLD_szTransitionName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\transit", szName);
    return PLD_g_szAreaFileName;
}

char* PLD_szVertexBufferName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\%s_vb", szName, szName);
    return PLD_g_szAreaFileName;
}

char* PLD_szAnimationName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "%s", szName);
    return PLD_g_szAreaFileName;
}

char* PLD_szFixKeyFramesName(void)
{
    return strcpy(PLD_g_szAreaFileName, "FixKf");
}

char* PLD_szLvlKeyFramesName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "%s/%sKf", szName, szName);
    return PLD_g_szAreaFileName;
}

char* PLD_szKeyFramesName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "%sKf", szName, szName);
    return PLD_g_szAreaFileName;
}

char* PLD_szLanguageName(char* szName)
{
    sprintf(PLD_g_szAreaFileName, "Texts/%s", szName);
    return PLD_g_szAreaFileName;
}

char *FUN_0049d570(long lType, char *szName)
{
    return a_p_fn_szNameFunction[lType](szName);
}

char* MNC_fn_pcGetCurrentDirectory(void)
{
    static char str[256];

    sprintf(str, "%s%s", bUseMultiPath ? g_stDataPath.szGameData : "GAMEDATA", "BIN");

    return str;
}

char* PLD_szPrependGamedataName(char* szName)
{
    char szTmpCopy[256];

    strcpy(szTmpCopy, szName);
    sprintf(PLD_g_szAreaFileName, "%s\\%s", MNC_fn_pcGetCurrentDirectory(), szTmpCopy);

    return PLD_g_szAreaFileName;
}

char *FUN_0049d620(char *szName)
{
    if (GAM_fn_vGetLoadingLevel(2))
        strcat(szName, "MP");
    return szName;
}

char *PLD_szLocationFromAreaId(long lType, char *szName)
{
    return PLD_szPrependGamedataName(FUN_0049d620(FUN_0049d570(lType, szName)));
}

#include <string.h>
#include "AI.h"
#include "DPT.h"
#include "FMN.h"
#include "IPT.h"
#include "LDR/Specif/u_string.h"

void fn_vSetGameDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szGameData, _p_szPath);
    strupr(g_stDataPath.szGameData);
}

struct tdstDataPath_* fn_szGetGameDataPath(void)
{
    return &g_stDataPath;
}

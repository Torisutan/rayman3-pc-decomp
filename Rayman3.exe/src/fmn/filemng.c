#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "FMN.h"
#include "IPT.h"
#include "PLD.h"
#include "LDR/Specif/u_string.h"

struct stSCEFile {
    int pcBuffer;
    int iPos;
    int iLen;
    int iIsUsed;
    char name[1024];
    int iLastUsed;
};

static int gs_lTotalSize;

static int gs_iUseCounter;

struct stSCEFile g_a_stSCEFile[64];

char* FMN_SCE_ConvertPath2DVD(char* buffer)
{
    GLI_PrintDebugString();
    sceCdDiskReady(0);
    FMN_SCE_ConvertPathDos2Unix(buffer);
}

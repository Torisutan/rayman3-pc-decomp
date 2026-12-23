#include "MTH.h"

unsigned long MTH_g_a1024_fInverse[1024];
unsigned char MTH_g_bTablesInitialised = 0;
double MTH_gs_dDecal;

void MTH_PC_vBuildInverseTable(void);

void MTH_PC_vBuildInverseTable(void)
{
    long  i;
    float xValue;
    float xInverse;

    for (i = 0; i < 1024; i++) {
        xValue = i / 1024.0f;
        xInverse = 1.0f / (xValue + 1.0f);
        MTH_g_a1024_fInverse[i] = *(unsigned long *)&xInverse & 0x7FFFFF;
    }
    MTH_g_a1024_fInverse[0] = 0x800000;
}

void MTH_fn_vInit(void)
{

    MTH_gs_dDecal = pow(2.0, 51.0) * 3.0;

    if (MTH_g_bTablesInitialised == 0) {
        MTH_PC_vBuildSquareRootTable();
        MTH_PC_vBuildInverseTable();
        MTH_PC_vBuildInvSquareRootTable();
        MTH_g_bTablesInitialised = 1;
    }
}

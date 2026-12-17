#include "AI.h"
#include "Ago.h"
#include "GAM.h"
#include "GEO.h"
#include "GLI.h"
#include "ISI.h"
#include "IPO.h"
#include "SPO.h"
#include "Tmr.h"

void SPO_ReinitSuperimposedArray(void)
{
    short xIndex;

    for (xIndex = 0; xIndex < g_xFixIndex; xIndex++)
        gd_hFixSPO[xIndex]->ulFlags &= ~0x21;
    g_xFixIndex = 0;
    g_ucContext = 0;
    g_xFixIndexSave = 0;
}

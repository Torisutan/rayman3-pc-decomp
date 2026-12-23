#include "AI.h"
#include "GEO.h"
#include "HDL.h"
#include "GLI.h"
#include "IPO.h"
#include "ISI.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"
#include "SPO.h"
#include "TMR.h"
#include "SPO/HieDrw.h"

void SPO_ReinitSuperimposedArray(void)
{
    short xIndex;

    for (xIndex = 0; xIndex < g_xFixIndex; xIndex++)
        gd_hFixSPO[xIndex]->ulFlags &= ~0x21;
    g_xFixIndex = 0;
    g_ucContext = 0;
    g_xFixIndexSave = 0;
}

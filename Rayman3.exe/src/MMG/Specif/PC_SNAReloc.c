#include "MMG.h"

extern struct SNA_PC_tdstGptTable_ *SNA_g_PTCRelocationTable;
extern struct SNA_PC_tdstRelocSlot_ *g_p_stAfterLastPtrRelocInfo;
extern struct SNA_PC_tdstRelocSlot_ *g_p_stNextPtrRelocInfo;

void SNA_fn_vCloseGlobalTextureFile(void)
{
    if (SNA_g_PTCRelocationTable == NULL)
        return;

    SNA_fn_pFreeRelocationTable(SNA_g_PTCRelocationTable);
    SNA_g_PTCRelocationTable = NULL;
    g_p_stAfterLastPtrRelocInfo = NULL;
    g_p_stNextPtrRelocInfo    = NULL;
}

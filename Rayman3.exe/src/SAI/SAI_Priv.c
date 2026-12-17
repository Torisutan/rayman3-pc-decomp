#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MMG.h"
#include "SAI.h"
#include "LDR/Specif/u_memory.h"

struct SAI_tdstListEntry_* fn_hSearchAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_vData, unsigned short eUserFlags)
{
    struct SAI_tdstListEntry_* hListEntry;

    hListEntry = p_stInternalStructure->p_stFirstEntry; while (hListEntry != NULL)
    {
        if ((void*)hListEntry->p_vDataPointer == p_vData && (hListEntry->eFlags & 0x3ff) == eUserFlags)
            return hListEntry;

        hListEntry = hListEntry->p_stNextEntry;
    }

    return NULL;
}

unsigned char SAI_fn_bInitAllTableWhen(struct SAI_tdstInternalStructure_* p_stInternalStructure, unsigned short eUserFlags)
{
    struct SAI_tdstListEntry_* hListEntry;

    hListEntry = p_stInternalStructure->p_stFirstEntry;
    while (hListEntry)
    {
        if ((eUserFlags & hListEntry->eFlags) == eUserFlags)
            SAI_fn_bRestoreAnElementFromList(hListEntry);
        hListEntry = hListEntry->p_stNextEntry;
    }

    return 1;
}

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
#include "SAI/Sai_str.h"
#include "SAI/SAI_Priv.h"

void SAI_fn_vFirstInit(void)
{
    if (g_ucSAIModuleId == 255)
        g_ucSAIModuleId = Erm_fn_ucInitErrMsg();
    SAI_g_stInternalStructure.p_stFirstEntry = NULL;
    SAI_g_stInternalStructure.p_stLastEntry = NULL;
}

void __cdecl SAI_fn_vIsolateAllListEntryByMemoryLevel(
    struct SAI_tdstInternalStructure_ *p_stInternalStructure, unsigned char ucMemoryLevel)
{
    struct SAI_tdstListEntry_ *p_stPreviousListEntry = NULL;
    struct SAI_tdstListEntry_ *p_stListEntry         = p_stInternalStructure->p_stFirstEntry;

    while (p_stListEntry)
    {
        if (p_stListEntry->ucMemoryLevel == ucMemoryLevel)
        {

            if (p_stPreviousListEntry)
                p_stPreviousListEntry->p_stNextEntry = p_stListEntry->p_stNextEntry;
            else
                p_stInternalStructure->p_stFirstEntry = p_stListEntry->p_stNextEntry;

            if (p_stListEntry->p_stNextEntry == NULL)
                p_stInternalStructure->p_stLastEntry = p_stPreviousListEntry;
        }
        else
            p_stPreviousListEntry = p_stListEntry;

        p_stListEntry = p_stListEntry->p_stNextEntry;
    }
}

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

unsigned char SAI_fn_bFreeAnElementFromList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned short eUserFlags)
{
    struct SAI_tdstListEntry_* p_stPreviousListEntry = NULL;
    struct SAI_tdstListEntry_* p_stListEntry = p_stInternalStructure->p_stFirstEntry;
    unsigned char bFound = 0;

    eUserFlags = SAI_fn_eVerifyFlags(eUserFlags);

    while (p_stListEntry != NULL)
    {
        if ((void*)p_stListEntry->p_vDataPointer == p_stData && (p_stListEntry->eFlags & 0x3ff) == eUserFlags)
        {
            bFound = 1;
            break;
        }
        p_stPreviousListEntry = p_stListEntry;
        p_stListEntry = p_stListEntry->p_stNextEntry;
    }

    if (bFound)
    {
        if (p_stPreviousListEntry) p_stPreviousListEntry->p_stNextEntry = p_stListEntry->p_stNextEntry;
        else p_stInternalStructure->p_stFirstEntry = p_stListEntry->p_stNextEntry;

        if (p_stListEntry->p_stNextEntry == NULL)
            p_stInternalStructure->p_stLastEntry = p_stPreviousListEntry;
    }

    return bFound;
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

unsigned char __cdecl SAI_fn_ucComputeBitPosition(unsigned char _ucMask)
{
    unsigned char ucPos = 0;

    for (ucPos = 0; ucPos < 8; ucPos++) {
        if (_ucMask & 1)
            return ucPos;
        _ucMask >>= 1;
    }

    return 10;
}

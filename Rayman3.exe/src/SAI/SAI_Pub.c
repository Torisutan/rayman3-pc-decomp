#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "SAI.h"

void* SAI_fn_p_vGetTableValuePointerOf(void* _p_vValue, unsigned short _eFlags)
{
    unsigned short eIntarnalFlags;
    struct SAI_tdstListEntry_* hListEntry;
    void* p_vReturn;

    p_vReturn = NULL;
    eIntarnalFlags = SAI_fn_eVerifyFlags(_eFlags);
    hListEntry = fn_hSearchAnElementInList(&SAI_g_stInternalStructure, _p_vValue, eIntarnalFlags);
    if (hListEntry)
    {
        switch (hListEntry->eFlags & 0xFC00)
        {
        case 0x8000:
        case 0x1000:
            p_vReturn = &hListEntry->uData.ucCharData;
            break;
        case 0x2000:
            p_vReturn = &hListEntry->uData.uwShortData;
            break;
        case 0x3000:
            p_vReturn = &hListEntry->uData.ulLongData;
            break;
        case 0x4000:
            p_vReturn = &hListEntry->uData.i64Long64Data;
            break;
        case 0x7000:
            p_vReturn = &hListEntry->uData.stPointerData;
            break;
        case 0x5000:
            p_vReturn = (void*)hListEntry->uData.stArrayData.p_ucPointer;
            break;
        default:
            p_vReturn = NULL;
            break;
        }
    }
    return p_vReturn;
}

unsigned short SAI_fn_eVerifyFlags(unsigned short eFlags)
{
    eFlags &= 0x3FF;

    if (((eFlags & 0x40) && (eFlags & 0x80)) || ((eFlags & 0x100) && (eFlags & 0x200)))
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(8, g_ucSAIModuleId, 0, 5, -1, 255, 255, NULL);
    }

    if ((eFlags & 0x40) || (eFlags & 0x80))
        eFlags |= 4;

    if ((eFlags & 0x100) || (eFlags & 0x200))
        eFlags |= 8;

    if ((eFlags & 0x80) || (eFlags & 0x200))
    {
        if (eFlags & 0x32)
            Erm_fn_v_UpdateLastError(8, g_ucSAIModuleId, 0, 9, -1, 255, 255, NULL);
    }

    return eFlags;
}

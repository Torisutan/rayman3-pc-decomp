#include <stddef.h>
#include "AI.h"
#include "IPT.h"
#include "SAI.h"
#include "SCT.h"

struct HIE_tdstSuperObject_* SECT_fn_hGetActiveSectorListHead(void)
{
    return (struct HIE_tdstSuperObject_ *)SECT_g_hActiveSectorList_Head;
}

struct HIE_tdstSuperObject_* SECT_fn_hGetActiveSectorListNext(struct HIE_tdstSuperObject_* _hCurrentSO)
{
    return _hCurrentSO->hLinkedObject.p_stSector->h_NextSectorInList;
}

unsigned char SAI_fn_bInsertBoolInTable(void* _p_vValue, unsigned char ucMask, unsigned short _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, ucMask, 0x8000, _eFlags);
}

#include <stddef.h>
#include "AI.h"
#include "SAI.h"
#include "SCT.h"
#include "SAI/Sai_str.h"

struct HIE_tdstSuperObject_* SECT_g_hActiveSectorList_Head = NULL;
struct HIE_tdstSuperObject_* SECT_g_hActiveSectorList_Tail = NULL;
unsigned short SECT_g_uwActiveSectorList_NumberOfElements = 0;

void SECT_fn_vActivateSector(struct HIE_tdstSuperObject_* _hSectorSO)
{
    struct SECT_tdstSector_* hSector;
    hSector = _hSectorSO->hLinkedObject.p_stSector;

    if (hSector->cCurrentActivity != 1)
    {
        hSector->cCurrentActivity = 1;
    }
}

void SECT_fn_vRemoveSectorFromList(struct HIE_tdstSuperObject_* _hSectorSO)
{
    struct SECT_tdstSector_* hSector;

    hSector = _hSectorSO->hLinkedObject.p_stSector;
    if (hSector->ucInList)
    {
        if (hSector->h_PreviousSectorInList)
            hSector->h_PreviousSectorInList->hLinkedObject.p_stSector->h_NextSectorInList = hSector->h_NextSectorInList;
        else
        {
            SECT_g_hActiveSectorList_Head = hSector->h_NextSectorInList;
            if (SECT_g_hActiveSectorList_Head)
                SECT_g_hActiveSectorList_Head->hLinkedObject.p_stSector->h_PreviousSectorInList = NULL;
        }
        if (hSector->h_NextSectorInList)
            hSector->h_NextSectorInList->hLinkedObject.p_stSector->h_PreviousSectorInList = hSector->h_PreviousSectorInList;
        else
        {
            SECT_g_hActiveSectorList_Tail = hSector->h_PreviousSectorInList;
            if (SECT_g_hActiveSectorList_Tail)
                SECT_g_hActiveSectorList_Tail->hLinkedObject.p_stSector->h_NextSectorInList = NULL;
        }
        hSector->h_NextSectorInList = NULL;
        hSector->h_PreviousSectorInList = NULL;
        hSector->ucInList = 0;
        SECT_g_uwActiveSectorList_NumberOfElements--;
    }
}

void SECT_fn_vDesactivateSector(struct HIE_tdstSuperObject_* _hSectorSO)
{
    struct SECT_tdstSector_* param0;
    param0 = _hSectorSO->hLinkedObject.p_stSector;

    if (param0->cCurrentActivity != 0)
    {
        param0->cCurrentActivity = 0;
    }
}

struct HIE_tdstSuperObject_* SECT_fn_hGetActiveSectorListHead(void)
{
    return (struct HIE_tdstSuperObject_ *)SECT_g_hActiveSectorList_Head;
}

struct HIE_tdstSuperObject_* SECT_fn_hGetActiveSectorListNext(struct HIE_tdstSuperObject_* _hCurrentSO)
{
    return _hCurrentSO->hLinkedObject.p_stSector->h_NextSectorInList;
}

void SECT_fnvInitGlobalsForActivity(void)
{
    SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = 0;
}

unsigned char SAI_fn_bInsertBoolInTable(void* _p_vValue, unsigned char ucMask, unsigned short _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, ucMask, 0x8000, _eFlags);
}

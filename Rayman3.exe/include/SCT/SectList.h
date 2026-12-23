#ifndef __SCT_SECTLIST_H__
#define __SCT_SECTLIST_H__

struct HIE_tdstSuperObject_;

extern struct HIE_tdstSuperObject_* SECT_g_hActiveSectorList_Head;
extern struct HIE_tdstSuperObject_* SECT_g_hActiveSectorList_Tail;

struct HIE_tdstSuperObject_* SECT_fn_hGetActiveSectorListHead(void);
struct HIE_tdstSuperObject_* SECT_fn_hGetActiveSectorListNext(struct HIE_tdstSuperObject_* _hCurrentSO);
void SECT_fn_vActivateSector(struct HIE_tdstSuperObject_* _hSectorSO);
void SECT_fn_vDesactivateSector(struct HIE_tdstSuperObject_* _hSectorSO);
void SECT_fn_vRemoveSectorFromList(struct HIE_tdstSuperObject_* _hSectorSO);
void SECT_fnvInitGlobalsForActivity(void);

#endif

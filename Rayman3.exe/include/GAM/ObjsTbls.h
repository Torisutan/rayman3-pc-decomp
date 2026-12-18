#ifndef __GAM_OBJSTBLS_H__
#define __GAM_OBJSTBLS_H__

#include "acp_base.h"

struct tdstObjectsTableElement_;

struct tdstObjectsTablesList_ {
    struct tdstObjectsTablesList_* hNextBrotherSLk;
    struct tdstObjectsTableElement_* d_stObjectsTable;
    struct tdstObjectsTableElement_* d_stInitObjectsTable;
    unsigned short wNumberOfElement;
    unsigned short wZDxUsed;
};

unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void);
ACP_tdxBool fn_bObjectTableHasZde(struct tdstObjectsTablesList_* _hObjectTableList);
struct tdstObjectsTableElement_* fn_d_hGetInitObjectsTable(struct tdstObjectsTablesList_* h_ObjectsTablesListElement);
unsigned short fn_uwGetObjectTableNumberOfelements(struct tdstObjectsTablesList_* _hTargetTable);
void fn_vCopyObjectFromObjectTabletoAnother(struct tdstObjectsTablesList_* _hTargetTable, struct tdstObjectsTablesList_* _hSourceTable, unsigned short _uwTargetObject, unsigned short _uwSourceObject);
void fn_vReInitObjectTable(struct tdstObjectsTablesList_* param0);

#endif

#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"

void fn_vCopyObjectFromObjectTabletoAnother(struct tdstObjectsTablesList_* _hTargetTable, struct tdstObjectsTablesList_* _hSourceTable, unsigned short _uwTargetObject, unsigned short _uwSourceObject)
{
    if (!_hTargetTable || !_hSourceTable) return;

    _hTargetTable->d_stObjectsTable[_uwTargetObject] = _hSourceTable->d_stObjectsTable[_uwSourceObject];
}

unsigned short fn_uwGetObjectTableNumberOfelements(struct tdstObjectsTablesList_* _hTargetTable)
{
    if (_hTargetTable != NULL)
        return _hTargetTable->wNumberOfElement;
    return 0;
}

void fn_vReInitObjectTable(struct tdstObjectsTablesList_* param0)
{
    memcpy(param0->d_stObjectsTable, param0->d_stInitObjectsTable, param0->wNumberOfElement * 20);
}

struct tdstObjectsTableElement_* fn_d_hGetInitObjectsTable(struct tdstObjectsTablesList_* h_ObjectsTablesListElement)
{
    return h_ObjectsTablesListElement->d_stInitObjectsTable;
}

ACP_tdxBool fn_bObjectTableHasZde(struct tdstObjectsTablesList_* _hObjectTableList)
{
    return (unsigned char)((_hObjectTableList->wZDxUsed & 2) != 0);
}

unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void)
{
    return g_stEngineStructure.ucNumberOfPlayersInMultiMode;
}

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
#include "SPO.h"

typedef struct tdst3dData_* MS_tdxHandleTo3dData;
static __inline
struct tdstObjectsTablesList_* fn_h3dDataGetCurrentObjectsTable(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_CurrentObjectsTable);
}

void __cdecl fn_vExchangeTwoObjectsInCurrentObjectsTable(struct HIE_tdstSuperObject_* p_stSuperObject,
                                                         unsigned short w_ObjectA, unsigned short w_ObjectB)
{
    struct tdstObjectsTableElement_ stObjectsTableElement;

    if (fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_stSuperObject, 3dData)) == NULL) return;

    memcpy(&stObjectsTableElement,
           &(fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_stSuperObject, 3dData))->d_stObjectsTable[w_ObjectB]),
           sizeof(struct tdstObjectsTableElement_));

    memcpy(&(fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_stSuperObject, 3dData))->d_stObjectsTable[w_ObjectB]),
           &(fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_stSuperObject, 3dData))->d_stObjectsTable[w_ObjectA]),
           sizeof(struct tdstObjectsTableElement_));

    memcpy(&(fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_stSuperObject, 3dData))->d_stObjectsTable[w_ObjectA]),
           &stObjectsTableElement,
           sizeof(struct tdstObjectsTableElement_));
}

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

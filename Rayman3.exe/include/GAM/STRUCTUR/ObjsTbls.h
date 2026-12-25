#ifndef __GAM_STRUCTUR_OBJSTBLS_H__
#define __GAM_STRUCTUR_OBJSTBLS_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;

struct tdstObjectsTableElement_ {
    struct MTH3D_tdstVector_* p_stCustomZoom;
    struct PO_tdstPhysicalObject_* h_Target;
    unsigned int uwChannelNumber;
    unsigned short wTypeOfTarget;
    unsigned char ucPhoneme;
    unsigned char ucIntensity;
    unsigned char ucExpression;
};

struct tdstObjectsTablesList_ {
    struct tdstObjectsTablesList_* hNextBrotherSLk;
    struct tdstObjectsTableElement_* d_stObjectsTable;
    struct tdstObjectsTableElement_* d_stInitObjectsTable;
    unsigned short wNumberOfElement;
    unsigned short wZDxUsed;
};

void fn_vExchangeTwoObjectsInCurrentObjectsTable(struct HIE_tdstSuperObject_* p_stSuperObject, unsigned short w_ObjectA, unsigned short w_ObjectB);
ACP_tdxBool fn_bObjectTableHasZde(struct tdstObjectsTablesList_* _hObjectTableList);
struct tdstObjectsTableElement_* fn_d_hGetInitObjectsTable(struct tdstObjectsTablesList_* h_ObjectsTablesListElement);
unsigned short fn_uwGetObjectTableNumberOfelements(struct tdstObjectsTablesList_* _hTargetTable);
void fn_vCopyObjectFromObjectTabletoAnother(struct tdstObjectsTablesList_* _hTargetTable, struct tdstObjectsTablesList_* _hSourceTable, unsigned short _uwTargetObject, unsigned short _uwSourceObject);
void fn_vReInitObjectTable(struct tdstObjectsTablesList_* param0);

#define C_wTdO_Mirror           4
#define C_wTdO_PhysicalObject   0

#endif

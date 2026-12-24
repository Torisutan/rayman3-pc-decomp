#include "AI.h"

#include "GAM.h"
#include "SPO.h"

typedef struct tdstCollSet_* MS_tdxHandleToCollSet;
union AI_tduBatchOrderData_
{
	struct
	{
		struct HIE_tdstSuperObject_ *hRefPerso;
		unsigned char ucRefChannel;
	} stPerso;
	struct
	{
		float xX;
		float xY;
		float xZ;
		float xW;
		float xV;
		float xU;
	} stOrientation;
};
struct AI_tdstBatchOrder_
{
	struct HIE_tdstSuperObject_ *hPersoToMove;
	union AI_tduBatchOrderData_ u;
	unsigned short uwChannel;
	unsigned char ucChannel;
	unsigned char ucPadding;
	unsigned char ucBatchOrderType;
};
extern struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20];
extern unsigned short AI_gs_uwNbrBatchOrder;
void AI_vProcessSetPersoAtModulePosition(struct AI_tdstBatchOrder_* p_stBatchOrder);
void AI_vProcessSetPersoOrientation(struct AI_tdstBatchOrder_* p_stBatchOrder);
void AI_vProcessSetPersoWithPerso(struct AI_tdstBatchOrder_* p_stBatchOrder);

struct tdstNodeInterpret_ *fn_p_stCollideReinitCommunicationProc(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso = p_SuperObjPerso;
	struct tdstCollSet_* hCollSet;
	short wIndex;
	struct MTH3D_tdstVector_ stVector;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hCollSet = M_GetMSHandle(hNewSuperObjPerso, CollSet);
	fn_vCollSetSetColliderType(hCollSet, 0);
	fn_vCollSetSetColliderPriority(hCollSet, 0);
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderActor(hCollSet, wIndex, NULL);
	for (wIndex = 0; wIndex < 2; wIndex++)
	{
		MTH3D_M_vNullVector(&stVector);
		fn_vCollSetSetColliderVector(hCollSet, wIndex, &stVector);
	}
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderReal(hCollSet, wIndex, 0.0f);
	return p_stTree;
}

void AI_vBatchProccessOrder(void)
{
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    unsigned short uwCpt;
    for (uwCpt = 0; uwCpt < AI_gs_uwNbrBatchOrder; uwCpt++)
    {
        p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[uwCpt];
        switch (p_stBatchOrder->ucBatchOrderType)
        {
        case 0:
            AI_vProcessSetPersoAtModulePosition(p_stBatchOrder);
            break;
        case 1:
            AI_vProcessSetPersoOrientation(p_stBatchOrder);
            break;
        case 2:
            AI_vProcessSetPersoWithPerso(p_stBatchOrder);
            break;
        }
    }
    AI_gs_uwNbrBatchOrder = 0;
}

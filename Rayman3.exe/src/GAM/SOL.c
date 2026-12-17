#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "SPO.h"

__inline void MAT_M_vCopyMatrix(struct MAT_tdstTransformation_* _hDst, struct MAT_tdstTransformation_* _hSrc)
{
    *_hDst = *_hSrc;
}

unsigned char GAM_fn_bIsMovedOne(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove)
{
    unsigned char i;
    for (i = 0; i < GAM_g_ucNbMovedOnes; i++) {
        if ((int)_hSpo == GAM_a_hSolTableOfMovedOnesInTrame[i]) {
            MTH3D_M_vCopyVector(_p_stMove, &GAM_a_stSolTableOfMoves[i]);
            return 1;
        }
    }
    return 0;
}

int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void** _p_a_TreatedObjects, void* hObject)
{
    int n_obj;
    int bAlreadyDone;
    bAlreadyDone = 0;
    for (n_obj = 0; !bAlreadyDone && n_obj < _iNbOfTreatedObjects; n_obj++) {
        if (hObject == _p_a_TreatedObjects[n_obj]) {
            bAlreadyDone = 1;
        }
    }
    return bAlreadyDone;
}

void fn_v_RotateOneSpoLinkedToOneSPO(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MAT_tdstTransformation_* p_Transformation)
{
    struct MAT_tdstTransformation_* pGlobal = _hLinkedSpo->hGlobalMatrix;
    MAT_fn_vCompose(pGlobal, p_Transformation, pGlobal);
    MAT_fn_vNormalize(pGlobal);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

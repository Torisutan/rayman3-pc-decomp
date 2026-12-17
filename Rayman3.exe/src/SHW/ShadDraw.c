#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "SCT.h"
#include "SPO.h"
#include "MEC.h"
#include "SHW.h"
#include "ago.h"

void SHW_fn_vGlobalInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

void SHW_fn_vInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

unsigned char SHW_bDidCharacterHaveAShadowLastFrame(struct HIE_tdstSuperObject_* _hHandleOfCharacter)
{
    int i;
    i = 0;
    while (i < g_xIndexOfShadow) {
        if ((struct HIE_tdstSuperObject_*)p_hHandleOfShadowedSuperObject[i] == _hHandleOfCharacter) {
            return 1;
        }
        i++;
    }
    return 0;
}

void SECT_fn_vGetMinPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMinPoint)
{
    *(unsigned int*)&_p_stMinPoint->xX = *(unsigned int*)&_hSector->stMinMaxPoints[0].xX;
    *(unsigned int*)&_p_stMinPoint->xY = *(unsigned int*)&_hSector->stMinMaxPoints[0].xY;
    *(unsigned int*)&_p_stMinPoint->xZ = *(unsigned int*)&_hSector->stMinMaxPoints[0].xZ;
}

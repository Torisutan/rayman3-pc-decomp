#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "GEO.h"
#include "IPT.h"
#include "SCT.h"
#include "SHW.h"
#include "SPO.h"
#include "ago.h"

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

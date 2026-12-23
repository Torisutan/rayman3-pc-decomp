#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "GAM/locale/fonfont.h"

static __inline unsigned char fn_uc3dDataGetFrameRate(struct tdst3dData_* h_3dData)
{
    return h_3dData->ucFrameRate;
}

static __inline struct tdstState_* fn_h3dDataGetCurrentState(struct tdst3dData_* h_3dData)
{
    return h_3dData->h_CurrentState;
}

void ANI_fn_vUnFreeze(struct HIE_tdstSuperObject_* hSuperObjPerso)
{
    struct tdst3dData_* h_Current3dData = hSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;

    if (!fn_uc3dDataGetFrameRate(h_Current3dData))
    {

        fn_v3dDataSetFrameRate(h_Current3dData, fn_scGetSpeedInState(fn_h3dDataGetCurrentState(h_Current3dData)));

        PLA_fn_vSetCurrFrame(hSuperObjPerso, (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) + 1);
    }
}

char* FON_fn_szGetTextPointerForHandle(int hString)
{
    char** pstText; int iIndex; if (hString == -1) return NULL; if (hString < 20000) return ((char**)FON_g_stGeneral.d_sLanguageArray[g_stEngineStructure.ucCurrentLanguage].d_pTextsArray)[hString]; pstText = (char**)FON_g_stGeneral.p_stCommonLanguage->d_pTextsArray; pstText = (char**)(pstText - 20000); return *(char**)((char*)pstText + (iIndex = hString * 4));
}

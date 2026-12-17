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

char* FON_fn_szGetTextPointerForHandle(int hString)
{
    char** pstText; int iIndex; if (hString == -1) return NULL; if (hString < 20000) return ((char**)FON_g_stGeneral.d_sLanguageArray[g_stEngineStructure.ucCurrentLanguage].d_pTextsArray)[hString]; pstText = (char**)FON_g_stGeneral.p_stCommonLanguage->d_pTextsArray; pstText = (char**)(pstText - 20000); return *(char**)((char*)pstText + (iIndex = hString * 4));
}

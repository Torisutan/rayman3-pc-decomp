#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "PLD.h"
#include "RND.h"

void FON_fn_vInitFonts(void)
{
    FON_g_stGeneral.uwNumberOfLanguages = 0;
    FON_g_stGeneral.d_sLanguageArray = NULL;
    FON_g_stGeneral.p_stCommonLanguage = NULL;
    FON_g_stGeneral.ulElapsedTime = 0;
    FON_g_stGeneral.hRandomHandle = RND_fn_hReserveANewHandleIndex();
}

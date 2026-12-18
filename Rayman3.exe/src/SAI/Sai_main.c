#include "AI.h"
#include "ERM.h"
#include "RND.h"
#include "SAI.h"

void RND_fn_vFirstInitRandom(void)
{
    if (g_ucRNDModuleId == 255)
        g_ucRNDModuleId = Erm_fn_ucInitErrMsg();
    RND_g_stRandomStructure.hLastUsedIndex = 0;
}

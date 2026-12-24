#include "GAM.h"

void FON_fn_vFirstInit(void)
{
    if (g_ucFONModuleId == 0xFF)
        g_ucFONModuleId = Erm_fn_ucInitErrMsg();
}

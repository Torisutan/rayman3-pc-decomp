#include "GAM.h"

unsigned char g_ucFONModuleId = C_ucModuleNotInitialized;

void FON_fn_vFirstInit(void)
{
    if (g_ucFONModuleId == 0xFF)
        g_ucFONModuleId = Erm_fn_ucInitErrMsg();
}

#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "IPT.h"
#include "MMG.h"

struct tdstLastErrorInfo_ {
    unsigned short uwLastErr;
    unsigned char ucLastFailedModuleId;
    unsigned int ulChannelId;
};

struct tdstLastErrorInfo_ g_stErmTheLastErrorInfo[3];

void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void))
{
    p_fn_ExitAppliCallBack = (int)_p_fn_ExitAppliCallBack;
}

void Erm_fn_ClearLastError(unsigned int ulChannelId)
{
    unsigned char ucI;
    unsigned char ucJ;

    for (ucI = 0; ucI < 3 && g_stErmTheLastErrorInfo[ucI].uwLastErr != 0 && g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId; ucI++)
        ;

    if (ucI < 3 && g_stErmTheLastErrorInfo[ucI].uwLastErr != 0)
    {
        g_stErmTheLastErrorInfo[ucI].uwLastErr = 0;
        g_stErmTheLastErrorInfo[ucI].ulChannelId = 0;
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error", "");
        ucJ = ucI + 1;
        if (ucJ < 3 && g_stErmTheLastErrorInfo[ucJ].uwLastErr != 0)
        {
            for (; ucJ < 3 && g_stErmTheLastErrorInfo[ucJ].uwLastErr != 0; ucJ++)
            {
                g_stErmTheLastErrorInfo[ucJ - 1] = g_stErmTheLastErrorInfo[ucJ];
                g_stErmTheLastErrorInfo[ucJ].uwLastErr = 0;
                g_stErmTheLastErrorInfo[ucJ].ulChannelId = 0;
            }
        }
    }
    else
    {
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error.\n But there is no error !", "");
    }
}

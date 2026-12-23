#include "IPT.h"
#include <stddef.h>

char *IPT_fn_p_szGetKeyPointerOfName(char *_szKeyName, struct IPT_tdstScriptValue_* _hScriptValue)
{
    char *szName = NULL;
    long i;

    for (i = 0; _hScriptValue[i].swKeyValue != -1 && strcmp(_szKeyName, _hScriptValue[i].zsKeyName); i++);
    if (_hScriptValue[i].swKeyValue != -1)
        szName = _hScriptValue[i].zsKeyName;
    return szName;
}

struct IPT_tdstEntryElement_* IPT_fn_hGetEntryActionHandle(char *_szKeyActionName)
{
    struct IPT_tdstEntryElement_* hEntryElement = NULL;
    unsigned long               i;

    for (i = 0; hEntryElement == NULL && i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
        if (IPT_g_hInputStructure.d_stEntryElementArray[i].p_szActionName != NULL
            && _stricmp(IPT_g_hInputStructure.d_stEntryElementArray[i].p_szActionName, _szKeyActionName) == 0)
            hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
    return hEntryElement;
}

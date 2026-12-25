
#define __ERROR_STRINGS__
#include <string.h>
#include "ERM.h"
#include "IPT.h"
#include "IPT/ErrIPT.h"
#include <stddef.h>

signed short IPT_fn_swConvertAZERTYtoQWERTY(signed short _swKeyValue)
{
    long i;

    for (i = 0; IPT_g_ConvertAZERTYtoQWERTY[i].swAZERTYKeyValue != -1 && IPT_g_ConvertAZERTYtoQWERTY[i].swAZERTYKeyValue != _swKeyValue; i++);
    if (IPT_g_ConvertAZERTYtoQWERTY[i].swAZERTYKeyValue != -1)
        return IPT_g_ConvertAZERTYtoQWERTY[i].swQWERTYKeyValue;
    return _swKeyValue;
}

signed short IPT_fn_swGetKeyValue(char *_szKeyName, struct IPT_tdstScriptValue_* _hScriptValue)
{
    long i;
    signed short swReturn = -1;

    for (i = 0; _hScriptValue[i].swKeyValue != -1 && strcmp(_szKeyName, _hScriptValue[i].zsKeyName); i++);
    if (_hScriptValue[i].swKeyValue == -1)
    {
#line 712 ".\\P5\\IPT_Scpt.c"
        M_IPTFatalError(E_uwIPT_UnknownKeyValue);
    }
    else
        swReturn = _hScriptValue[i].swKeyValue;
    return swReturn;
}

char *IPT_fn_szGetKeyName(signed short _swKeyValue, struct IPT_tdstScriptValue_* _hScriptValue)
{
    char *szName = NULL;
    long  i;

    for (i = 0; _hScriptValue[i].swKeyValue != -1 && _hScriptValue[i].swKeyValue != _swKeyValue; i++);
    if (_hScriptValue[i].swKeyValue == -1)
    {
#line 731 ".\\P5\\IPT_Scpt.c"
        M_IPTFatalError(E_uwIPT_UnknownKeyValue);
    }
    else
        szName = _hScriptValue[i].zsKeyName;
    return szName;
}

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

#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "IPT.h"
#include "acp_base.h"

struct anon_0 {
    unsigned char m_ucStatus;
    unsigned char a_ucKeys[2][256];
    short m_wCurrent;
};

struct stDevice {
    unsigned short m_uwType;
    short m_wPort;
    int m_p_stCaps;
    struct anon_0* m_p_stState;
    unsigned long m_ulLastTimeCount;
    short m_wHistoricSize;
    short m_wHistoricHead;
    short m_wRecordNumber;
    void* m_pvHistoric;
    short (*m_pfnRead)(struct stDevice*);
};

__inline unsigned char IPT_fn_bIsKeyWordValid(struct IPT_tdstKeyWordElement_* _hKeyWordElement)
{
    unsigned char ucReturn = 0;
    unsigned char (*p_fn_bFunction)(struct IPT_tdstKeyWordElement_*);

    if ((p_fn_bFunction = (unsigned char (*)(struct IPT_tdstKeyWordElement_*))IPT_p_fn_bIsKeyWordValid[(_hKeyWordElement->u_ElementUnion.swKeyWord) & 0x00ff]) != NULL)
        ucReturn = p_fn_bFunction(_hKeyWordElement);
    else
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(14, g_ucIPTModuleId, 0, 12, -1, 255, 255, NULL);
    }

    return ucReturn;
}

unsigned char IPT_fn_bIsJustValidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return (_hEntryElement && (_hEntryElement->lState == 1)) ? (unsigned char)1 : (unsigned char)0;

}

unsigned char IPT_fn_bIsValidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState > 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

unsigned char IPT_fn_bIsJustInvalidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState == -1)) ?
        (unsigned char)1 : (unsigned char)0;
}

unsigned char IPT_fn_bIsInvalidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement == NULL) || (_hEntryElement->lState < 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

float IPT_fn_xGetAnalogicValue(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->xAnalogicValue;
    return 0.0f;
}

ACP_tdxBool IPT_fn_bAKeyJustPressed(void)
{
    unsigned short uwKeyCode;
    struct IPT_tdstScriptValue_* p_hScriptKeyValue;
    struct IPT_tdstKeyAndPadDefine_* p_stKeyAndPadDefine;
    struct stDevice* hKeyboard;

    hKeyboard = IPT_g_hInputStructure.a_stDevice[1].hDeviceHandle;
    p_hScriptKeyValue = IPT_g_hScriptKeyValue;
    while (p_hScriptKeyValue->swKeyValue != -1)
    {
        uwKeyCode = p_hScriptKeyValue->swKeyValue;
        if (hKeyboard->m_p_stState->a_ucKeys[hKeyboard->m_p_stState->m_wCurrent][p_hScriptKeyValue->swKeyValue] && !hKeyboard->m_p_stState->a_ucKeys[1 - hKeyboard->m_p_stState->m_wCurrent][p_hScriptKeyValue->swKeyValue])
        {
            p_stKeyAndPadDefine = IPT_gd_hKeyAndPadDefine;
            while (p_stKeyAndPadDefine->uwBasedKey != 0xFFFF)
            {
                if (uwKeyCode == p_stKeyAndPadDefine->uwBasedKey)
                    return 1;
                p_stKeyAndPadDefine++;
            }
        }
        p_hScriptKeyValue++;
    }
    return 0;
}

ACP_tdxBool IPT_fn_bAButtonPadJustPressed(void)
{
    int j;
    int i;
    struct stDevice* hPad;

    if (IPT_g_hInputStructure.ucOnePadActivate == 2)
    {
        for (i = 2; i < IPT_E_NumberOfDeviceEvent; i++)
        {
            j = 12;
            hPad = IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle;
            do
            {
                if (((IPT_g_ulPadAndJoyButtonFlag[j - 12] & *(unsigned int*)((char*)hPad->m_p_stState + 4)) == IPT_g_ulPadAndJoyButtonFlag[j - 12]) &&
                    !((IPT_g_ulPadAndJoyButtonFlag[j - 12] & INO_PC_ulGetHistoricRecordFirstDword(hPad, 1)) == IPT_g_ulPadAndJoyButtonFlag[j - 12]))
                {
                    return 1;
                }
                j++;
            } while (j <= IPT_E_PadLastButton);
        }
    }
    return 0;
}

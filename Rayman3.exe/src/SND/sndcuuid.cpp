#include <windows.h>
#include <stdlib.h>
#include "SND/sndresdata.hpp"

using namespace usnd;

enum teCharType { E_None, E_Digit, E_UpperCase, E_LowerCase };

static const teCharType gs_d_eCharTypes[256] =
{
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_UpperCase, E_UpperCase, E_UpperCase, E_UpperCase, E_UpperCase, E_UpperCase, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_LowerCase, E_LowerCase, E_LowerCase, E_LowerCase, E_LowerCase, E_LowerCase
};

static unsigned int FUN_00410210(const char *cz_Hexa)
{
    unsigned int ui_Value = 0;

    for (;; cz_Hexa++)
    {
        switch (gs_d_eCharTypes[*cz_Hexa])
        {
        case E_None:
            return ui_Value;
        case E_Digit:
            ui_Value = (ui_Value << 4) + *cz_Hexa - '0';
            break;
        case E_UpperCase:
            ui_Value = (ui_Value << 4) + *cz_Hexa - 'A' + 10;
            break;
        case E_LowerCase:
            ui_Value = (ui_Value << 4) + *cz_Hexa - 'a' + 10;
            break;
        }
    }
}

bool usnd::CUUID::f_bSetIdFromString(const char *cz_Id)
{
    if (cz_Id[8] == '-' && cz_Id[13] == '-' && cz_Id[18] == 0)
    {
        m_uiHighWord = FUN_00410210(cz_Id);
        m_uiLowWord = (FUN_00410210(cz_Id + 9) << 16) + FUN_00410210(cz_Id + 14);
        return true;
    }
    return false;
}

CUUID usnd::CUUID::ms_NULL(0, 0);

void usnd::CUUID::f_vGenerate(void)
{
    static bool s_bFirst = true;
    unsigned int uiLow, uiHigh;
    FILETIME st_Time;

    __asm rdtsc
    __asm mov uiLow, eax
    m_uiLowWord = uiLow;
    if (s_bFirst)
    {
        __asm rdtsc
        __asm mov uiHigh, edx
        srand(uiHigh);
        s_bFirst = false;
    }

    unsigned int uiRand = rand();

    GetSystemTimeAsFileTime(&st_Time);
    m_uiHighWord = ((st_Time.dwLowDateTime >> 19) & 0x1F0) | (st_Time.dwHighDateTime << 13) | (uiRand & 0xF);
    if (!m_uiHighWord)
        m_uiHighWord = 1;
    if (!m_uiLowWord)
        m_uiLowWord = 1;
}

usnd::CUUID::CUUID(void)
{
}

usnd::CUUID::CUUID(const CUUID &ro_Id) : m_uiHighWord(ro_Id.m_uiHighWord), m_uiLowWord(ro_Id.m_uiLowWord)
{
}

void usnd::CUUID::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ro_Flow.fv_uiRead(&m_uiHighWord, 4, 1);
    ro_Flow.fv_uiRead(&m_uiLowWord, 4, 1);
}

void usnd::CUUID::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_uiHighWord);
    WriteToFlow(ro_Flow, m_uiLowWord);
}

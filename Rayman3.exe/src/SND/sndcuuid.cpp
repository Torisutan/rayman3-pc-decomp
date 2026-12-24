#include "SND/sndresdata.hpp"

using namespace usnd;

CUUID DAT_005d07fc(0, 0);

usnd::CUUID::CUUID(void)
{
}

usnd::CUUID::CUUID(const CUUID &ro_Id) : m_uiHighWord(ro_Id.m_uiHighWord), m_uiLowWord(ro_Id.m_uiLowWord)
{
}

void usnd::CUUID::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ReadFromFlow(ro_Flow, m_uiHighWord);
    ReadFromFlow(ro_Flow, m_uiLowWord);
}

void usnd::CUUID::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_uiHighWord);
    WriteToFlow(ro_Flow, m_uiLowWord);
}

bool usnd::CUUID::operator<(const CUUID &ro_Id) const
{
    return m_uiHighWord == ro_Id.m_uiHighWord ? m_uiLowWord < ro_Id.m_uiLowWord : m_uiHighWord < ro_Id.m_uiHighWord;
}

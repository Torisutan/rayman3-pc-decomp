#include "SND/sndcprogramhdr.hpp"

usnd::CProgramHdr::CProgramHdr(void)
{
    f_vSetDefaultValues();
}

void usnd::CProgramHdr::f_vSetDefaultValues(void)
{
    m_uiConstHdrSize = 24;
    m_uiSectionNb = 8;
    m_uiMainStackSize = 0;
    m_uiInitStackSize = 0;
    m_uiDestrStackSize = 0;
    m_uiHdlrNb = 0;
    m_uiLocalFnNb = 0;
    m_uiProgVarSize = 0;
    m_uiConstVarPos = -1;
    m_uiConstVarSize = 0;
    m_uiDestrCodePos = -1;
    m_uiDestrCodeSize = 0;
    m_uiInitCodePos = -1;
    m_uiInitCodeSize = 0;
    m_uiMainPos = -1;
    m_uiMainSize = 0;
    m_uiFnDescrPos = -1;
    m_uiFnDescrSize = 0;
    m_uiPrivCodePos = -1;
    m_uiPrivCodeSize = 0;
    m_uiVarDescrPos = -1;
    m_uiVarDescrSize = 0;
    m_uiPreDestrCodePos = -1;
    m_uiPreDestrCodeSize = 0;
    m_uiObjectVarNb = 0;
}

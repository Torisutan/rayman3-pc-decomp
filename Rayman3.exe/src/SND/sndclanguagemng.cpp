#include "SND/sndclanguagemng.hpp"

using namespace usnd;

usnd::CLanguageMng::CLanguageMng(void) : m_uiCurrentLanguage('en  ')
{
}

void usnd::CLanguageMng::f_vSetCurrentLanguage(unsigned int uiLanguage)
{
    m_uiCurrentLanguage = uiLanguage;
}

CLanguageMng &usnd::CLanguageMng::fs_roGetInst(void)
{
    static CLanguageMng o_Inst;

    return o_Inst;
}

#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

static const char *strOnSetVol = "OnSetVol";
static const char *strOnSetPitch = "OnSetPitch";
static const char *strOnSetPan = "OnSetPan";
static const char *strOnSet2DParams = "OnSet2DParams";
static const char *strOnStop = "OnStop";
static const char *strOnPlay = "OnPlay";
static const char *strOnPause = "OnPause";
static const char *strOnResume = "OnResume";
static const char *strOnIsPlaying = "OnIsPlaying";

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

void usnd::CProgramHdr::f_vInitHandlers(unsigned char *p_ucProgram)
{
    unsigned int ui;

    if (m_uiFnDescrPos != -1)
    {
        unsigned int         uiNb = m_uiHdlrNb;
        tdstNamedHandlerHdr *p_stHdrs = (tdstNamedHandlerHdr *)&p_ucProgram[m_uiFnDescrPos];

        for (ui = 0; ui < uiNb; ui++)
        {
            const char *szName = (const char *)&p_ucProgram[m_uiConstVarPos + p_stHdrs[ui].m_uiNamePos];

            m_oHandlerIds.insert(CHandlerMap::V(szName, ui));
        }
        for (ui = 0; ui < sizeof(m_aiStdHandlerIds) / sizeof(m_aiStdHandlerIds[0]); ui++)
        {
            unsigned int uiHandler;

            switch (ui)
            {
            case 0:
                uiHandler = f_uiGetHandlerId(strOnPlay);
                break;
            case 1:
                uiHandler = f_uiGetHandlerId(strOnStop);
                break;
            case 0x16:
                uiHandler = f_uiGetHandlerId(strOnSet2DParams);
                break;
            case 6:
                uiHandler = f_uiGetHandlerId(strOnSetVol);
                break;
            case 0xC:
                uiHandler = f_uiGetHandlerId(strOnSetPitch);
                break;
            case 2:
                uiHandler = f_uiGetHandlerId(strOnPause);
                break;
            case 3:
                uiHandler = f_uiGetHandlerId(strOnResume);
                break;
            case 4:
                uiHandler = f_uiGetHandlerId(strOnIsPlaying);
                break;
            default:
                uiHandler = -1;
                break;
            }
            if (uiHandler == f_uiGetNbHandlers())
                uiHandler = -1;
            m_aiStdHandlerIds[ui] = uiHandler;
        }
    }
}

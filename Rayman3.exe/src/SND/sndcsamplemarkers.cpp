#include "SND/sndsampledata.hpp"
#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CUnknownSmp10::CUnknownSmp10(void)
    : m_poEndTarget(NULL), m_poMarkerTarget(NULL), m_uiPos(0), m_uiNbGiven(0), m_uiMarkerPos(0xFFFFFFFF)
{
}

usnd::CUnknownSmp10::~CUnknownSmp10()
{
}

void usnd::CUnknownSmp10::fv_vUnknown0(CUnknownSmp0 *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown = uiUnknown;
}

void usnd::CUnknownSmp10::FUN_0041c660(unsigned int uiPos)
{
    m_uiPos = uiPos;
}

unsigned int usnd::CUnknownSmp10::FUN_0041c670(void)
{
    return m_uiPos;
}

void usnd::CUnknownSmp10::FUN_0041c690(CNotifTarget *po_Target, void *pv_Param)
{
    m_poEndTarget = po_Target;
    m_pvEndParam = pv_Param;
}

void usnd::CUnknownSmp10::FUN_0041c6b0(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param)
{
    m_uiMarkerPos = uiPos;
    m_poMarkerTarget = po_Target;
    m_pvMarkerParam = pv_Param;
}

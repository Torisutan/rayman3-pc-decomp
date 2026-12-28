#include "SND/sndsampledata.hpp"
#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CSimpleTriggerBox::CSimpleTriggerBox(void)
    : m_poEndTarget(NULL), m_poMarkerTarget(NULL), m_uiPos(0), m_uiNbGiven(0), m_uiMarkerPos(0xFFFFFFFF)
{
}

usnd::CSimpleTriggerBox::~CSimpleTriggerBox()
{
}

void usnd::CSimpleTriggerBox::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2)
{
    m_poSource = po_Source;
    m_uiUnknown = uiUnknown;
}

void usnd::CSimpleTriggerBox::f_vSetCurPos(unsigned int uiPos)
{
    m_uiPos = uiPos;
}

unsigned int usnd::CSimpleTriggerBox::f_uiGetCurPos(void)
{
    return m_uiPos;
}

unsigned int usnd::CSimpleTriggerBox::f_uiGetPulledSamples(void)
{
    return m_uiNbGiven;
}

void usnd::CSimpleTriggerBox::f_vSetEndNotif(CNotifTarget *po_Target, void *pv_Param)
{
    m_poEndTarget = po_Target;
    m_pvEndParam = pv_Param;
}

void usnd::CSimpleTriggerBox::f_vSetNotifPos(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param)
{
    m_uiMarkerPos = uiPos;
    m_poMarkerTarget = po_Target;
    m_pvMarkerParam = pv_Param;
}

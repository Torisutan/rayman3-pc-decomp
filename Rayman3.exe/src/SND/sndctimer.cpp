#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

void usnd::CTimer::fs_vLowLevelCallBack(tdstTimer *p_stTimer, void *pv_Param)
{
    CTimer *po_Timer = (CTimer *)pv_Param;

    if (!po_Timer->m_bRepeat)
    {
        CNotifTarget *po_Target = po_Timer->m_poTarget;

        usnd_vKillTimer(po_Timer->m_p_stTimer);
        po_Timer->m_p_stTimer = 0;
        po_Timer->m_poTarget = 0;
        po_Target->fv_vNotify(po_Timer, po_Timer->m_pvParam);
        po_Target->fv_vRelease();
    }
    else
        po_Timer->m_poTarget->fv_vNotify(po_Timer, po_Timer->m_pvParam);
}

bool usnd::CTimer::f_bSet(unsigned int uiDelay, unsigned int uiResolution, CNotifTarget *po_Target, void *pv_Param, bool bRepeat)
{
    if (m_poTarget)
        return false;
    m_pvParam = pv_Param;
    m_poTarget = po_Target;
    m_bRepeat = bRepeat;
    m_uiDelay = uiDelay;
    m_uiStartTime = usnd_uiGetTime();
    m_p_stTimer = usnd_uiSetTimer(m_uiDelay, uiResolution, fs_vLowLevelCallBack, this);
    return m_poTarget != 0;
}

void usnd::CTimer::f_vKill(void)
{
    if (m_poTarget)
    {
        if (m_p_stTimer)
        {
            usnd_vKillTimer(m_p_stTimer);
            m_p_stTimer = 0;
        }
        m_poTarget->fv_vRelease();
        m_poTarget = 0;
    }
}

void usnd::CTimer::f_vResume(void)
{
    if (m_poTarget && !m_p_stTimer)
        m_p_stTimer = usnd_uiSetTimer(m_uiDelay, 10, fs_vLowLevelCallBack, this);
}

void usnd::CTimer::f_vPause(void)
{
    if (m_poTarget && m_p_stTimer)
    {
        if (!m_bRepeat)
        {
            unsigned int uiTime = usnd_uiGetTime() - m_uiStartTime;

            if (uiTime >= m_uiDelay)
                m_uiDelay = 1;
            else
                m_uiDelay -= uiTime;
            m_uiStartTime += uiTime;
        }
        usnd_vKillTimer(m_p_stTimer);
        m_p_stTimer = 0;
    }
}

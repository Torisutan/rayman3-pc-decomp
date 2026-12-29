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

void usnd::CSimpleTriggerBox::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (m_uiMarkerPos >= m_uiPos && m_uiMarkerPos < m_uiPos + ro_Data.m_uiNbSamples && m_poMarkerTarget)
    {
        unsigned int uiNbBefore = m_uiMarkerPos - m_uiPos;
        CWaveBlock st_Data;
        int          iEnd;

        st_Data.m_pvData = ro_Data.m_pvData;
        st_Data.m_uiNbSamples = uiNbBefore;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        if (!m_poSource)
        {
            st_Data.m_uiNbSamples = 0;
            if (pi_End)
                *pi_End = 1;
        }
        iEnd = 0;
        m_poSource->fv_vPull(st_Data, uiUnknown, &iEnd);
        m_uiPos += st_Data.m_uiNbSamples;
        m_uiNbGiven += st_Data.m_uiNbSamples;
        if (iEnd == 2)
        {
            if (pi_End)
                *pi_End = 2;
            ro_Data.m_uiNbSamples = 0;
            m_uiNbGiven = 0;
            return;
        }
        if (pi_End)
            *pi_End = 0;
        if (uiNbBefore > st_Data.m_uiNbSamples)
        {
            ro_Data.m_uiNbSamples = st_Data.m_uiNbSamples;
            m_uiNbGiven = 0;
            return;
        }
        if (m_poMarkerTarget)
            m_poMarkerTarget->fv_vNotify(this, m_pvMarkerParam);

        CWaveBlock st_Rest;

        st_Rest.m_pvData = (unsigned char *)ro_Data.m_pvData + st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;
        st_Rest.m_uiNbSamples = ro_Data.m_uiNbSamples - st_Data.m_uiNbSamples;
        st_Rest.m_p_stFormat = ro_Data.m_p_stFormat;
        fv_vPull(st_Rest, uiUnknown, pi_End);
        ro_Data.m_uiNbSamples = st_Rest.m_uiNbSamples + st_Data.m_uiNbSamples;
    }
    else
    {
        CWaveBlock st_Data;

        st_Data.m_pvData = ro_Data.m_pvData;
        st_Data.m_uiNbSamples = ro_Data.m_uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        if (m_poSource)
        {
            m_poSource->fv_vPull(st_Data, uiUnknown, pi_End);
            m_uiPos += st_Data.m_uiNbSamples;
            m_uiNbGiven += st_Data.m_uiNbSamples;
        }
        else
        {
            st_Data.m_uiNbSamples = 0;
            if (pi_End)
                *pi_End = 1;
        }
        if (m_poEndTarget && pi_End && *pi_End == 1)
        {
            unsigned int  uiPos = m_uiPos;
            CPulledBox *po_Source = m_poSource;

            m_poEndTarget->fv_vNotify(this, m_pvEndParam);
            if (po_Source == m_poSource && uiPos == m_uiPos)
            {
                ro_Data.m_uiNbSamples = st_Data.m_uiNbSamples;
                m_uiNbGiven = 0;
                return;
            }

            CWaveBlock st_Rest;

            st_Rest.m_pvData = (unsigned char *)ro_Data.m_pvData + st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;
            st_Rest.m_uiNbSamples = ro_Data.m_uiNbSamples - st_Data.m_uiNbSamples;
            st_Rest.m_p_stFormat = ro_Data.m_p_stFormat;
            fv_vPull(st_Rest, uiUnknown, pi_End);
            ro_Data.m_uiNbSamples = st_Rest.m_uiNbSamples + st_Data.m_uiNbSamples;
            m_uiNbGiven = 0;
            return;
        }
        ro_Data.m_uiNbSamples = st_Data.m_uiNbSamples;
        m_uiNbGiven = 0;
    }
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

#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknownSmp14::~CUnknownSmp14()
{
}

void usnd::CUnknownSmp14::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (!m_bDone)
    {
        if (m_uiNbSamples)
        {
            void *pv_Data = usnd_malloc(m_uiNbSamples * ro_Data.f_roGetFormat().m_uwNbBlockBytes);
            CWaveBlock st_Data(pv_Data, ro_Data.f_roGetFormat(), m_uiNbSamples);

            m_poSource->fv_vPull(st_Data, m_uiUnknown8, pi_End);
            usnd_free(pv_Data);
        }
        m_bDone = true;
    }
    m_poSource->fv_vPull(ro_Data, m_uiUnknown8, pi_End);
}

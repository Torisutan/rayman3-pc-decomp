#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknownWav9::CUnknownWav9(void)
{
}

usnd::CUnknownWav9::~CUnknownWav9()
{
    fv_vUnloadWaveData();
}

void usnd::CUnknownWav9::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CEdiWaveFile::fv_vWriteToFlow(ro_Flow);
}

void usnd::CUnknownWav9::fv_vUnloadWaveData(void)
{
    if (m_pvData)
    {
        usnd_free(m_pvData);
        m_pvData = NULL;
    }
}

bool usnd::CUnknownWav9::fv_bReadData(CSrcFlow &ro_Flow)
{
    bool bOk = false;

    m_pvData = usnd_malloc(m_uiSize);

    unsigned int uiPos = ro_Flow.fv_uiGetPos();

    ro_Flow.fv_uiSetPos(m_uiDataPos, CFlow::E_Begin);
    if (ro_Flow.fv_uiRead(m_pvData, m_uiSize, 1) == 1)
        bOk = true;
    ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);
    return bOk;
}

bool usnd::CUnknownWav9::fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad)
{
    bool bOk = CEdiWaveFile::fv_bReadFromFlow(ro_Flow, bLoad);

    if (bLoad)
    {
        if (bOk && fv_bReadData(ro_Flow))
            return true;
        return false;
    }
    return bOk;
}

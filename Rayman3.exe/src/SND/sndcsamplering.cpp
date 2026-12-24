#include "SND/sndsampledata.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

unsigned int  usnd::CUnknownSmp8::ms_uiCritSect;
CUnknownSmp8 *usnd::CUnknownSmp8::ms_poNew = NULL;
CUnknownSmp8 *usnd::CUnknownSmp8::ms_poFirst = NULL;

usnd::CUnknownSmp8::CUnknownSmp8(const sUnknownWav0 &ro_Format, unsigned int uiNbSamples)
    : m_uiUnknown8(0xFFFFFFFF), m_p_ucBuffer((unsigned char *)usnd_malloc(ro_Format.m_uwNbBlockBytes * uiNbSamples)),
      m_p_ucEnd(m_p_ucBuffer + ro_Format.m_uwNbBlockBytes * uiNbSamples), m_p_ucRead(m_p_ucBuffer), m_p_ucWrite(m_p_ucBuffer), m_uiNbBytes(0),
      m_bEnd(false), m_bToDelete(false), m_uiCritSect(usnd_uiCreateCritSect()), m_oFormat(ro_Format), m_poSource(NULL), m_poNext(NULL)
{
}

usnd::CUnknownSmp8::~CUnknownSmp8()
{
    usnd_free(m_p_ucBuffer);
    usnd_vDeleteCritSect(m_uiCritSect);
}

void usnd::CUnknownSmp8::FUN_00419e30(void)
{
    usnd_vEnterCritSect(ms_uiCritSect);
    if (ms_poNew)
    {
        CUnknownSmp8 *po_Last = ms_poNew;

        while (po_Last->m_poNext)
            po_Last = po_Last->m_poNext;
        po_Last->m_poNext = ms_poFirst;
        ms_poFirst = ms_poNew;
        ms_poNew = NULL;
    }
    usnd_vLeaveCritSect(ms_uiCritSect);

    CUnknownSmp8 *po_Prev = NULL;
    CUnknownSmp8 *po_Buffer = ms_poFirst;

    while (po_Buffer)
    {
        if (po_Buffer->FUN_0041a030())
        {
            po_Prev = po_Buffer;
            po_Buffer = po_Buffer->m_poNext;
        }
        else
        {
            if (po_Prev)
                po_Prev->m_poNext = po_Buffer->m_poNext;
            else
                ms_poFirst = po_Buffer->m_poNext;
            delete po_Buffer;
            if (po_Prev)
                po_Buffer = po_Prev->m_poNext;
            else
                po_Buffer = ms_poFirst;
        }
    }
}

void usnd::CUnknownSmp8::FUN_00419ee0(void)
{
    usnd_vEnterCritSect(m_uiCritSect);
    m_bToDelete = true;
    usnd_vLeaveCritSect(m_uiCritSect);
}

void usnd::CUnknownSmp8::fv_vUnknown0(CUnknownSmp0 *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown8 = uiUnknown;
}

void usnd::CUnknownSmp8::fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    usnd_vEnterCritSect(m_uiCritSect);

    unsigned int uiPart = m_uiNbBytes;
    unsigned int uiSize = ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples;

    if (uiSize < uiPart)
        uiPart = uiSize;
    if (uiPart)
        FUN_0041a060((unsigned char *)ro_Data.m_pvData, uiPart);
    ro_Data.m_uiNbSamples = uiPart / m_oFormat.m_uwNbBlockBytes;
    m_uiNbBytes -= uiPart;
    if (pi_End)
        *pi_End = m_bEnd && !m_uiNbBytes ? 1 : 0;
    usnd_vLeaveCritSect(m_uiCritSect);
}

void usnd::CUnknownSmp8::FUN_00419fc0(void)
{
    usnd_vEnterCritSect(ms_uiCritSect);
    if (ms_poNew)
        m_poNext = ms_poNew;
    ms_poNew = this;
    usnd_vLeaveCritSect(ms_uiCritSect);
}

unsigned int usnd::CUnknownSmp8::FUN_0041a000(void)
{
    unsigned int uiNbSamples;

    usnd_vEnterCritSect(m_uiCritSect);
    uiNbSamples = m_uiNbBytes / m_oFormat.m_uwNbBlockBytes;
    usnd_vLeaveCritSect(m_uiCritSect);
    return uiNbSamples;
}

bool usnd::CUnknownSmp8::FUN_0041a030(void)
{
    if (m_bToDelete)
        return false;

    unsigned int uiNbBytes = m_uiNbBytes;

    if (!m_bEnd && uiNbBytes < (unsigned int)(m_p_ucEnd - m_p_ucBuffer))
        FUN_0041a0c0(m_p_ucEnd - m_p_ucBuffer - uiNbBytes);
    return true;
}

void usnd::CUnknownSmp8::FUN_0041a060(unsigned char *p_ucDest, unsigned int uiSize)
{
    unsigned int uiRest = m_p_ucEnd - m_p_ucRead;

    while (uiRest <= uiSize)
    {
        usnd_memcpy(p_ucDest, m_p_ucRead, uiRest);
        uiSize -= uiRest;
        p_ucDest += uiRest;
        m_p_ucRead = m_p_ucBuffer;
        uiRest = m_p_ucEnd - m_p_ucBuffer;
    }
    usnd_memcpy(p_ucDest, m_p_ucRead, uiSize);
    m_p_ucRead += uiSize;
}

void usnd::CUnknownSmp8::FUN_0041a0c0(unsigned int uiSize)
{
    int iEnd = 0;
    unsigned int uiPart = uiSize;
    unsigned int uiRest = m_p_ucEnd - m_p_ucWrite;

    if (uiSize > uiRest)
        uiPart = uiRest;

    sUnknownSmp0 st_Data(m_p_ucWrite, m_oFormat, uiPart / m_oFormat.m_uwNbBlockBytes);

    m_poSource->fv_vGetData(st_Data, m_uiUnknown8, &iEnd);

    unsigned int uiDone = st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;

    m_p_ucWrite += uiDone;
    usnd_vEnterCritSect(m_uiCritSect);
    m_bEnd = iEnd == 1;
    m_uiNbBytes += uiDone;
    usnd_vLeaveCritSect(m_uiCritSect);
    if (!m_bEnd && uiRest <= uiSize && uiPart == uiDone && m_p_ucWrite == m_p_ucEnd)
    {
        m_p_ucWrite = m_p_ucBuffer;
        FUN_0041a0c0(uiSize - uiDone);
    }
}

void usnd::CUnknownSmp8::FUN_0041a1a0(void)
{
    ms_uiCritSect = usnd_uiCreateCritSect();
}

void usnd::CUnknownSmp8::FUN_0041a1b0(void)
{
    if (ms_uiCritSect)
        usnd_vDeleteCritSect(ms_uiCritSect);
}

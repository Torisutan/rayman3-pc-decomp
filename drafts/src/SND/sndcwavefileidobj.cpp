#include "SND/sndcwavresdata.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndpath.hpp"

#include <string.h>

using namespace usnd;

CClassInfo usnd::CWaveFileIdObj::ms_oClassInfo("CWaveFileIdObj", sizeof(CWaveFileIdObj), 3, &CRefIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CWaveFileIdObj::fs_poCreateObj(void)
{
    return new CWaveFileIdObj;
}

usnd::CWaveFileIdObj::CWaveFileIdObj(void) : m_fUnknown10(0.0f), m_uiUnknown14(0), m_uiUnknown18(0), m_poEdiWaveFile(NULL)
{
    m_ucUnknown2C = 1;
}

const CClassInfo &usnd::CWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CWaveFileIdObj::~CWaveFileIdObj()
{
    delete m_poEdiWaveFile;
    m_poEdiWaveFile = NULL;
}

CEdiWaveFile *usnd::CWaveFileIdObj::f_poGetEdiWaveFile(void)
{
    return m_poEdiWaveFile;
}

void usnd::CWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CRefIdObj::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiUnknown28);
    ReadFromFlow(ro_Flow, m_fUnknown10);
    if (m_fUnknown10 > 0.0f)
        m_fUnknown10 = 0.0f;
    if (m_uiUnknown28 < 3)
    {
        bool bValue;

        ReadFromFlow(ro_Flow, bValue);
        f_vSetFlag(1, bValue);
        ReadFromFlow(ro_Flow, bValue);
        f_vSetFlag(2, bValue);
    }
    else
        ro_Flow.fv_uiRead(&m_ucUnknown2C, 1, 1);

    CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

    if (f_bGetFlag(1))
    {
        char cz_Path[256];

        ReadFromFlow(ro_Flow, m_oUnknown24);
        if (m_uiUnknown28 < 2)
            ReadFromFlow(ro_Flow, m_uiUnknown14);
        usnd_uiComputeAbsolutePath(po_Context->m_oName.c_str(), m_oUnknown24.c_str(), cz_Path, 0xFF);
        m_oUnknown20 = cz_Path;
        m_uiUnknown14 = 0;
        if (po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bRead(m_oUnknown20, false);
        else
        {
            const char *cz_Name = po_Context->m_oName.c_str();
            char        cz_Extension[4];

            if (f_bGetFlag(2))
            {
                strcpy(cz_Extension, cz_Name + strlen(cz_Name) - 3);
                _strupr(cz_Extension);
                if (strcmp("HXB", cz_Extension) == 0)
                {
                    m_poEdiWaveFile->fv_bRead(m_oUnknown20, f_bGetFlag(4));
                    return;
                }

                unsigned int     uiUnknown = po_Context->m_uiUnknown14;
                unsigned int     uiPos = ro_Flow.fv_uiGetPos();
                unsigned int     uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

                ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);

                CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
                CFlowContext     o_Context(po_Context->f_bInEditor(), po_Context->m_oName.c_str(), o_Flow, uiUnknown);

                if (m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false) && f_bGetFlag(4) && f_bGetFlag(1))
                {
                    CStdFileSrcFlow o_File;

                    if (o_File.f_bOpen(m_oUnknown20.c_str()))
                    {
                        m_poEdiWaveFile->fv_bReadData(o_File);
                        o_File.f_vClose();
                    }
                }
            }
            else
            {
                strcpy(cz_Extension, cz_Name + strlen(cz_Name) - 3);
                _strupr(cz_Extension);
                if (strcmp("HXB", cz_Extension) == 0)
                {
                    m_poEdiWaveFile->fv_bRead(m_oUnknown20, true);
                    return;
                }

                CStdFileSrcFlow  o_File;
                unsigned int     uiUnknown = po_Context->m_uiUnknown14;
                unsigned int     uiPos = ro_Flow.fv_uiGetPos();
                unsigned int     uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

                ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);

                CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
                CFlowContext     o_Context(false, po_Context->m_oName.c_str(), o_Flow, uiUnknown);

                m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
                o_File.f_bOpen(m_oUnknown20.c_str());
                m_poEdiWaveFile->fv_bReadData(o_File);
                o_File.f_vClose();
            }
        }
    }
    else
    {
        unsigned int uiUnknown = po_Context->m_uiUnknown14;
        unsigned int uiPos = ro_Flow.fv_uiGetPos();
        unsigned int uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

        ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);
        m_oUnknown20 = po_Context->m_oName.c_str();
        m_uiUnknown14 = uiPos + uiUnknown;

        CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
        CFlowContext     o_Context(po_Context->f_bInEditor(), m_oUnknown20.c_str(), o_Flow, m_uiUnknown14);

        if (po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
        else if (f_bGetFlag(2))
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, f_bGetFlag(4));
        else
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, true);
    }
}

void usnd::CWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CRefIdObj::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, fs_roGetPrivateClassInfo().m_uiVersion);
    WriteToFlow(ro_Flow, m_fUnknown10);
    WriteToFlow(ro_Flow, (char)m_ucUnknown2C);
    if (m_ucUnknown2C & 1)
    {
        char cz_Path[256];
        CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

        if (!usnd_uiComputeRelativePath(po_Context->m_oName.c_str(), m_oUnknown20.c_str(), cz_Path, 0xFF))
            m_oUnknown24.assign(cz_Path, strlen(cz_Path));

        unsigned int uiSize = m_oUnknown24.size();

        WriteToFlow(ro_Flow, uiSize);
        if (uiSize)
            ro_Flow.fv_uiWrite(m_oUnknown24.c_str(), uiSize, 1);
    }
    else
    {
        unsigned int uiUnknown = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_uiUnknown14;

        m_oUnknown20 = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_oName.c_str();

        unsigned int uiPos = ro_Flow.fv_uiGetPos();

        m_uiUnknown14 = uiPos + uiUnknown;
        m_poEdiWaveFile->fv_vWriteToFlow(ro_Flow);
        m_uiUnknown18 = ro_Flow.fv_uiGetPos() - uiPos;
    }
}

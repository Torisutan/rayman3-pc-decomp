#include "SND/sndcidobjloader.hpp"

using namespace usnd;

unsigned int usnd::CIdObjInfo::ms_uiLoadedVersion;

usnd::CUnknownRef0::CUnknownRef0(const CUnknownRef0 &ro_Refs)
    : m_uiNbCommonIds(ro_Refs.m_uiNbCommonIds), m_uiNbGroups(ro_Refs.m_uiNbGroups), m_d_stGroups(NULL), m_d_oIds(NULL)
{
    if (m_uiNbGroups)
    {
        m_d_stGroups = (sUnknownRef1 *)usnd_malloc(m_uiNbGroups * sizeof(sUnknownRef1));
        usnd_memcpy(m_d_stGroups, ro_Refs.m_d_stGroups, m_uiNbGroups * sizeof(sUnknownRef1));
    }

    unsigned int uiNbIds = m_uiNbCommonIds;

    for (unsigned int ui = 0; ui < m_uiNbGroups; ui++)
        uiNbIds += m_d_stGroups[ui].m_uiNbIds;
    if (uiNbIds)
    {
        m_d_oIds = (CUUID *)usnd_malloc(uiNbIds * sizeof(CUUID));
        usnd_memcpy(m_d_oIds, ro_Refs.m_d_oIds, uiNbIds * sizeof(CUUID));
    }
}

usnd::CUnknownRef0::CUnknownRef0(void)
    : m_uiNbCommonIds(0), m_uiNbGroups(0), m_d_stGroups(NULL), m_d_oIds(NULL)
{
}

usnd::CUnknownRef0::~CUnknownRef0()
{
    FUN_00419000();
}

void usnd::CUnknownRef0::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    static CUUID s_a500_oIds[500];
    if (CIdObjInfo::ms_uiLoadedVersion < 3)
    {
        unsigned int uiNbIds = 0;

        ReadFromFlow(ro_Flow, m_uiNbCommonIds);
        while (uiNbIds < m_uiNbCommonIds)
            s_a500_oIds[uiNbIds++].f_vReadFromFlow(ro_Flow);
        ReadFromFlow(ro_Flow, m_uiNbGroups);
        if (m_uiNbGroups > 0)
        {
            m_d_stGroups = (sUnknownRef1 *)usnd_malloc(m_uiNbGroups * sizeof(sUnknownRef1));
            for (unsigned int ui = 0; ui < m_uiNbGroups; ui++)
            {
                sUnknownRef1 &rst_Group = m_d_stGroups[ui];

                ReadFromFlow(ro_Flow, rst_Group.m_uiUnknown0);
                ReadFromFlow(ro_Flow, rst_Group.m_uiNbIds);
                rst_Group.m_uiFirstId = uiNbIds;
                for (unsigned int uiId = 0; uiId < rst_Group.m_uiNbIds; uiId++)
                    s_a500_oIds[uiNbIds++].f_vReadFromFlow(ro_Flow);
            }
        }
        if (uiNbIds > 0)
        {
            m_d_oIds = (CUUID *)usnd_malloc(uiNbIds * sizeof(CUUID));
            usnd_memcpy(m_d_oIds, s_a500_oIds, uiNbIds * sizeof(CUUID));
        }
    }
    else
    {
        unsigned int uiNbIds = 0;

        ReadFromFlow(ro_Flow, uiNbIds);
        if (uiNbIds)
        {
            m_d_oIds = (CUUID *)usnd_malloc(uiNbIds * sizeof(CUUID));
            for (unsigned int ui = 0; ui < uiNbIds; ui++)
                m_d_oIds[ui].f_vReadFromFlow(ro_Flow);
            ReadFromFlow(ro_Flow, m_uiNbCommonIds);
            if (m_uiNbCommonIds != uiNbIds)
            {
                ReadFromFlow(ro_Flow, m_uiNbGroups);
                m_d_stGroups = (sUnknownRef1 *)usnd_malloc(m_uiNbGroups * sizeof(sUnknownRef1));

                unsigned int uiFirst = m_uiNbCommonIds;

                for (unsigned int ui = 0; ui < m_uiNbGroups; ui++)
                {
                    sUnknownRef1 &rst_Group = m_d_stGroups[ui];

                    ReadFromFlow(ro_Flow, rst_Group.m_uiUnknown0);
                    ReadFromFlow(ro_Flow, rst_Group.m_uiNbIds);
                    rst_Group.m_uiFirstId = uiFirst;
                    uiFirst += rst_Group.m_uiNbIds;
                }
            }
        }
    }
}

void usnd::CUnknownRef0::FUN_00419000(void)
{
    if (m_d_stGroups)
    {
        usnd_free(m_d_stGroups);
        m_d_stGroups = NULL;
    }
    if (m_d_oIds)
    {
        usnd_free(m_d_oIds);
        m_d_oIds = NULL;
    }
    m_uiNbGroups = 0;
    m_uiNbCommonIds = 0;
}

usnd::CIdObjInfo::CIdObjInfo(const CIdObjInfo &ro_Info)
    : m_oId(ro_Info.m_oId), m_uiOffset(ro_Info.m_uiOffset), m_bPreload(ro_Info.m_bPreload), m_bUnknownD(ro_Info.m_bUnknownD),
      m_uiSize(ro_Info.m_uiSize), m_oRefs(ro_Info.m_oRefs), m_strClassName(ro_Info.m_strClassName), m_strFileName(ro_Info.m_strFileName)
{
}

usnd::CIdObjInfo::CIdObjInfo(void)
    : m_oId(CUUID::ms_NULL), m_uiOffset(0), m_bPreload(false), m_bUnknownD(false), m_uiSize(0)
{
}

void usnd::CIdObjInfo::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ReadFromFlow(ro_Flow, m_strClassName);
    m_oId.f_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiOffset);
    ReadFromFlow(ro_Flow, m_uiSize);
    ReadFromFlow(ro_Flow, m_bPreload);
    if (CIdObjInfo::ms_uiLoadedVersion > 1)
        m_oRefs.f_vReadFromFlow(ro_Flow);
}

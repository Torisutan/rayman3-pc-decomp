#include "SND/sndcidobjloader.hpp"

#include <string.h>

using namespace usnd;

usnd::CIdObjLoader::CIdObjLoader(void)
{
    m_poFlow = NULL;
}

usnd::CIdObjLoader::~CIdObjLoader()
{
}

CIdObj *usnd::CIdObjLoader::f_poLoadIdObj(const CUUID &ro_Id)
{
    CIdObjCache::iterator o_Cached = m_oIdObjsCache.find(ro_Id);

    if (o_Cached != m_oIdObjsCache.end())
    {
        CIdObj *po_Obj = (*o_Cached).second;

        m_oIdObjsCache.erase(o_Cached);
        return po_Obj;
    }

    CIdObjIndex::iterator it = m_oIndex.find(ro_Id);

    if (it == m_oIndex.end())
        return NULL;

    CIdObjInfo     &ro_Info = (*it).second;
    CStdFileSrcFlow o_File;
    CSrcFlow       *po_Flow = m_poFlow;

    if (!po_Flow)
    {
        if (!o_File.f_bOpen(ro_Info.f_czGetFilename()))
            return NULL;
        po_Flow = &o_File;
    }
    po_Flow->fv_uiSetPos(ro_Info.m_uiOffset, CFlow::E_Begin);

    CConfinedSrcFlow o_ObjFlow(*po_Flow, ro_Info.m_uiSize);
    CFlowContext     o_Context(false, ro_Info.f_czGetFilename(), o_ObjFlow, po_Flow->fv_uiGetPos());
    sstring          strClassName;

    ReadFromFlow(o_ObjFlow, strClassName);

    CIdObj *po_Obj = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(ro_Info.m_strClassName.c_str());

    po_Obj->fv_vReadFromFlow(o_ObjFlow);
    return po_Obj;
}

bool usnd::CIdObjLoader::f_bLoadBank(const char *cz_FileName)
{
    CStdFileSrcFlow o_File;
    CSrcFlow       *po_Flow = m_poFlow;

    if (!po_Flow)
    {
        if (!o_File.f_bOpen(cz_FileName))
            return false;
        po_Flow = &o_File;
    }

    unsigned int uiIndexSize;
    unsigned int uiUnknown;
    unsigned int uiNbObjs;

    ReadFromFlow(*po_Flow, uiIndexSize);
    po_Flow->fv_uiSetPos(uiIndexSize - 4, CFlow::E_Current);
    ReadFromFlow(*po_Flow, uiUnknown);
    ReadFromFlow(*po_Flow, CIdObjInfo::ms_uiLoadedVersion);
    ReadFromFlow(*po_Flow, uiNbObjs);
    if (uiNbObjs)
        m_oIndex.get_allocator().f_vSetNewBlock(uiNbObjs);

    slist<CIdObjInfo> o_ToLoad;

    for (unsigned int ui = 0; ui < uiNbObjs; ui++)
    {
        CIdObjInfo o_Info;

        o_Info.f_vReadFromFlow(*po_Flow);
        o_Info.f_vSetFileName(cz_FileName);
        m_oIndex.insert(CIdObjIndex::V(o_Info.m_oId, o_Info));
        if (o_Info.m_bPreload)
            o_ToLoad.push_front(o_Info);
    }
    for (slist<CIdObjInfo>::iterator it = o_ToLoad.begin(); it != o_ToLoad.end(); ++it)
    {
        CIdObjInfo &ro_Info = *it;

        po_Flow->fv_uiSetPos(ro_Info.m_uiOffset, CFlow::E_Begin);

        CConfinedSrcFlow o_ObjFlow(*po_Flow, ro_Info.m_uiSize);
        CFlowContext     o_Context(false, cz_FileName, o_ObjFlow, po_Flow->fv_uiGetPos());
        sstring          strClassName;

        ReadFromFlow(o_ObjFlow, strClassName);

        CIdObj *po_Obj = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(ro_Info.m_strClassName.c_str());

        po_Obj->fv_vReadFromFlow(o_ObjFlow);
        m_oIdObjsCache.insert(CIdObjCache::V(po_Obj->m_oId, po_Obj));
    }
    return true;
}

void usnd::CIdObjLoader::fv_FlushCache(void)
{
    m_oIdObjsCache.clear();
}

CIdObjInfo *usnd::CIdObjLoader::f_poUnknownGetInfo(const CUUID &ro_Id)
{
    CIdObjIndex::iterator it = m_oIndex.find(ro_Id);

    if (it == m_oIndex.end())
        return NULL;
    return &(*it).second;
}

void usnd::CIdObjLoader::f_vClearIndex(void)
{
    m_oIndex.clear();
    m_oIndex.get_allocator().f_vClearAllBlocks();
}

void usnd::CIdObjLoader::f_vPreloadObjects(CUUID *d_oIds, unsigned int ui_Count)
{
    typedef smultimap<const char *, CIdObjInfo, CStringIsLess, sallocator<CIdObjInfo> > CFileMap;
    CFileMap o_Files;

    CUUID *po_Id = d_oIds;

    for (unsigned int ui = 0; ui < ui_Count; ui++)
    {
        CIdObjCache::iterator o_Cached = m_oIdObjsCache.find(*po_Id);

        if (o_Cached == m_oIdObjsCache.end())
        {
            CIdObjIndex::iterator it = m_oIndex.find(*po_Id);

            if (it != m_oIndex.end())
            {
                CIdObjInfo &ro_Info = (*it).second;

                o_Files.insert(CFileMap::V(ro_Info.f_czGetFilename(), CIdObjInfo(ro_Info)));
                po_Id++;
            }
        }
    }

    const char     *cz_FileName = NULL;
    CStdFileSrcFlow o_File;
    CSrcFlow       *po_Flow = m_poFlow;

    CFileMap::iterator it;

    for (it = o_Files.begin(); it != o_Files.end(); ++it)
    {
        CIdObjInfo &ro_Info = (*it).second;

        if (!m_poFlow)
        {
            if (cz_FileName)
            {
                if (strcmp(cz_FileName, ro_Info.f_czGetFilename()))
                {
                    cz_FileName = ro_Info.f_czGetFilename();
                    o_File.f_vClose();
                    if (!o_File.f_bOpen(cz_FileName))
                        return;
                }
            }
            else
            {
                cz_FileName = ro_Info.f_czGetFilename();
                if (!o_File.f_bOpen(cz_FileName))
                    return;
            }
            po_Flow = &o_File;
        }
        else if (!cz_FileName)
            cz_FileName = ro_Info.f_czGetFilename();
        po_Flow->fv_uiSetPos(ro_Info.m_uiOffset, CFlow::E_Begin);

        CConfinedSrcFlow o_ObjFlow(*po_Flow, ro_Info.m_uiSize);
        CFlowContext     o_Context(false, cz_FileName, o_ObjFlow, po_Flow->fv_uiGetPos());
        sstring          strClassName;

        ReadFromFlow(o_ObjFlow, strClassName);

        CIdObj *po_Obj = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(ro_Info.m_strClassName.c_str());

        po_Obj->fv_vReadFromFlow(o_ObjFlow);
        m_oIdObjsCache.insert(CIdObjCache::V(po_Obj->m_oId, po_Obj));
    }
}

#include "SND/sndrestype.hpp"
#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

CClassInfo usnd::CProgramResData::ms_oClassInfo("CProgramResData", sizeof(CProgramResData), 9, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CProgramResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CProgramResData::fs_poCreateObj(void)
{
    return new CProgramResData;
}

const CClassInfo &usnd::CProgramResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

CResType &usnd::CProgramResData::fv_roGetResType(void)
{
    return CProgramResType::fs_roGetInst();
}

CResObj *usnd::CProgramResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj = new CProgramResObj(*this);

    if (DAT_005d214c)
        DAT_005d214c->fv_vUnknown8(*this, po_Obj);
    return po_Obj;
}

usnd::CProgramResData::CProgramResData(void) : m_bUnknown18(false), m_p_uwObjectVars(0), m_p_ucData(0), m_uiFlags(0)
{
}

unsigned char *usnd::CProgramResData::f_pcGetDataPtr(void)
{
    return m_p_ucData;
}

unsigned int usnd::CProgramResData::FUN_004206f0(void) const
{
    if (m_oHdr.m_uiFnDescrPos == -1)
        return 0;
    return m_oHdr.m_uiFnDescrPos + m_oHdr.m_uiFnDescrSize;
}

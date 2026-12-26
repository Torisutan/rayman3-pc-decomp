#include "SND/sndresdata.hpp"

using namespace usnd;

CClassInfo usnd::CRefIdObj::ms_oClassInfo("CRefIdObj", sizeof(CRefIdObj), 1, &CIdObj::ms_oClassInfo, 0, 0);

const CClassInfo &usnd::CRefIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

usnd::CRefIdObj::CRefIdObj(void) : m_bUnknownC(false)
{
    CIdObjPtrMgr::fs_roGetInst().f_vAddIdObj(*this);
}

const CClassInfo &usnd::CRefIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CRefIdObj::~CRefIdObj()
{
    CIdObjPtrMgr::fs_roGetInst().f_vRemoveIdObj(*this);
}

void usnd::CRefIdObj::fv_vSetId(const CUUID &ro_Id)
{
    CIdObjPtrMgr::fs_roGetInst().f_vRemoveIdObj(*this);
    CIdObj::fv_vSetId(ro_Id);
    CIdObjPtrMgr::fs_roGetInst().f_vAddIdObj(*this);
}

void usnd::CRefIdObj::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
}

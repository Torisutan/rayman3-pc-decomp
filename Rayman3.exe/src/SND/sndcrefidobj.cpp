#include "SND/sndresdata.hpp"

using namespace usnd;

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

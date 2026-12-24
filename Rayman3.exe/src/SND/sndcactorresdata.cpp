#include "SND/sndclink.hpp"

using namespace usnd;

const CClassInfo &usnd::CActorResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

CResType &usnd::CActorResData::fv_roGetResType(void)
{
    return CActorResType::fs_roGetInst();
}

usnd::CActorResData::CActorResData(void) : m_b3D(true), m_oRolloff(CRolloffParam::ms_DefaultParams), m_poVarAccess(NULL)
{
    FUN_0041e7f0(&CGlobalVarAccess::fs_roGetInst());
}

void usnd::CActorResData::FUN_0041e8a0(const CUUID &ro_Id)
{
    m_oPrograms.insert(CIdObjPtr<CProgramResData>(ro_Id));
}

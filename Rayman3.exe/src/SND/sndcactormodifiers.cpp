#include "SND/sndcactormodifiers.hpp"

using namespace usnd;

usnd::CActorModifiers::CActorModifiers(CActorResObj *po_Actor, float fValue) : m_pActor(po_Actor), m_fDirectValue(fValue), m_fResultValue(fValue), m_bResultChanged(false)
{
}

void usnd::CActorModifiers::fv_vAddModifier(TTypedVar<float> &ro_Var, float fCoeff)
{
    ro_Var.f_vAddNotifTarget(*this);
    m_oVariables.insert(CModifierMap::V(&ro_Var, CVarModifier(&ro_Var, fCoeff)));
    fv_vRecomputeResult();
}

void usnd::CActorModifiers::fv_vVarChanged(CVar &ro_Var)
{
    fv_vRecomputeResult();
}

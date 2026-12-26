#include "SND/sndcactormodifiers.hpp"

using namespace usnd;

usnd::CActorModifiers::CActorModifiers(CActorResObj *po_Actor, float fValue) : m_pActor(po_Actor), m_fDirectValue(fValue), m_fResultValue(fValue), m_bResultChanged(false)
{
}

usnd::CActorModifiers::~CActorModifiers()
{
    for (CModifierMap::iterator it = m_oVariables.begin(); it != m_oVariables.end(); it++)
        (*it).second.m_poVar->f_vRemoveNotifTarget(*this);
}

void usnd::CActorModifiers::fv_vAddModifier(TTypedVar<float> &ro_Var, float fCoeff)
{
    ro_Var.f_vAddNotifTarget(*this);
    m_oVariables.insert(CModifierMap::V(&ro_Var, CVarModifier(&ro_Var, fCoeff)));
    fv_vRecomputeResult();
}

void usnd::CActorModifiers::fv_vRemoveModifier(TTypedVar<float> &ro_Var)
{
    ro_Var.f_vRemoveNotifTarget(*this);
    m_oVariables.erase(&ro_Var);
    fv_vRecomputeResult();
}

void usnd::CActorModifiers::fv_vVarChanged(CVar &ro_Var)
{
    fv_vRecomputeResult();
}

void usnd::CActorModifiers::fv_vVarDestroyed(CVar &ro_Var)
{
    m_oVariables.erase((TTypedVar<float> *)&ro_Var);
    fv_vRecomputeResult();
}

void usnd::CActorModifiers::f_vSetDirectValue(float fValue)
{
    m_fDirectValue = fValue;
    fv_vRecomputeResult();
}

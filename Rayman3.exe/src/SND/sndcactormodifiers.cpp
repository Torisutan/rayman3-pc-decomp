#include "SND/sndcactormodifiers.hpp"

using namespace usnd;

usnd::CActorModifiers::CActorModifiers(CActorObj *po_Actor, float fValue) : m_poActor(po_Actor), m_fDirectValue(fValue), m_fValue(fValue), m_bChanged(false)
{
}

void usnd::CActorModifiers::fv_vVarChanged(CVar &ro_Var)
{
    fv_vRecomputeResult();
}

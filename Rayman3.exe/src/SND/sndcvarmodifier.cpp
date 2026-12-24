#include "SND/sndcactormodifiers.hpp"

usnd::CActorModifiers::CVarModifier::CVarModifier(TTypedVar<float> *poVar, float fCoeff) : m_fCoeff(fCoeff), m_poVar(poVar)
{
}

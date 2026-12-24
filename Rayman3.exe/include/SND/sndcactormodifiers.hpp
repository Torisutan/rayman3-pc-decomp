#ifndef SND_SNDCACTORMODIFIERS_HPP
#define SND_SNDCACTORMODIFIERS_HPP

#include "SND/sndvar.hpp"

class CActorObj;

namespace usnd
{
class CActorModifiers : public CVarNotifTarget
{
public:
    struct CVarModifier
    {
        CVarModifier(TTypedVar<float> *poVar, float fCoeff);
        float             m_fCoeff;
        TTypedVar<float> *m_poVar;
    };

    struct CModifierMap : public smap<TTypedVar<float> *, CVarModifier, less<TTypedVar<float> *> >
    {
    };
    CActorModifiers(CActorObj *po_Actor, float fValue);
    ~CActorModifiers();
    virtual void fv_vVarChanged(CVar &ro_Var);
    virtual void fv_vVarDestroyed(CVar &ro_Var);
    virtual void fv_vVarAccessed(CVar &ro_Var);
    virtual void fv_vAddModifier(TTypedVar<float> &ro_Var, float fCoeff);
    virtual void fv_vRemoveModifier(TTypedVar<float> &ro_Var);
    virtual void fv_vRecomputeResult(void) = 0;
    void f_vSetDirectValue(float fValue);

    float f_fGetValue(void) const { return m_fValue; }
    float f_fTakeValue(void) { m_bChanged = false; return m_fValue; }
    CActorObj   *m_poActor;
    CModifierMap m_oModifiers;
    float        m_fDirectValue;
    float        m_fValue;
    bool         m_bChanged;
};

class CVolumeActorModifier : public CActorModifiers
{
public:
    CVolumeActorModifier(CActorObj *po_Actor);
    virtual void fv_vRecomputeResult(void);
};

class CPitchActorModifier : public CActorModifiers
{
public:
    CPitchActorModifier(CActorObj *po_Actor);
    virtual void fv_vRecomputeResult(void);
};
}

#endif

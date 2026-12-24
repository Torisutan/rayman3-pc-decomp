#ifndef SND_SNDCACTORMODIFIERS_HPP
#define SND_SNDCACTORMODIFIERS_HPP

#include "SND/sndvar.hpp"

class CActorResObj;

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
    CActorModifiers(CActorResObj *po_Actor, float fValue);
    ~CActorModifiers();
    virtual void fv_vVarChanged(CVar &ro_Var);
    virtual void fv_vVarDestroyed(CVar &ro_Var);
    virtual void fv_vVarAccessed(CVar &ro_Var);
    virtual void fv_vAddModifier(TTypedVar<float> &ro_Var, float fCoeff);
    virtual void fv_vRemoveModifier(TTypedVar<float> &ro_Var);
    virtual void fv_vRecomputeResult(void) = 0;
    void f_vSetDirectValue(float fValue);

    float f_fGetValue(void) const { return m_fResultValue; }
    float f_fTakeValue(void) { m_bResultChanged = false; return m_fResultValue; }
    CActorResObj   *m_pActor;
    CModifierMap m_oVariables;
    float        m_fDirectValue;
    float        m_fResultValue;
    bool         m_bResultChanged;
};

class CVolumeActorModifier : public CActorModifiers
{
public:
    CVolumeActorModifier(CActorResObj *po_Actor);
    virtual void fv_vRecomputeResult(void);
};

class CPitchActorModifier : public CActorModifiers
{
public:
    CPitchActorModifier(CActorResObj *po_Actor);
    virtual void fv_vRecomputeResult(void);
};
}

#endif

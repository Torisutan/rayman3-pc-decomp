#ifndef SND_SNDCROLLOFFPARAM_HPP
#define SND_SNDCROLLOFFPARAM_HPP

#include "SND/sndflow.hpp"

namespace usnd
{
class CRolloffParam
{
public:
    CRolloffParam(void) {}
    CRolloffParam(float f_Saturation, float f_Stabilisation, float f_Volume);
    float f_fUnknownGetStabilisationVolume(void) const { return m_fStabilisationVolume; }
    float f_fGetVolumeFromDistance(float fDistance);
    void f_vReadFromFlow(CSrcFlow &ro_Flow);
    void f_vWriteToFlow(CDestFlow &ro_Flow) const;
    static CRolloffParam ms_DefaultParams;
    float m_fStabilisationDistance;
    float m_fSaturationDistance;
    float m_fStabilisationVolume;
};
}

#endif

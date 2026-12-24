#include "SND/sndcrolloffparam.hpp"

usnd::CRolloffParam::CRolloffParam(float f_Saturation, float f_Stabilisation, float f_Volume)
    : m_fStabilisationDistance(f_Stabilisation), m_fSaturationDistance(f_Saturation), m_fStabilisationVolume(f_Volume)
{
}

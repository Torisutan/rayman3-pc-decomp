#include "SND/sndcrolloffparam.hpp"

using namespace usnd;

static float gs_afStepToDb[128] =
{
    -100.0f, -42.16f, -36.32f, -32.84f, -30.35f, -28.41f, -26.82f, -25.47f,
    -24.31f, -23.27f, -22.35f, -21.52f, -20.75f, -20.05f, -19.4f, -18.8f,
    -18.23f, -17.7f, -17.2f, -16.72f, -16.27f, -15.84f, -15.43f, -15.04f,
    -14.67f, -14.31f, -13.96f, -13.63f, -13.31f, -13.0f, -12.71f, -12.42f,
    -12.14f, -11.87f, -11.6f, -11.35f, -11.1f, -10.86f, -10.63f, -10.4f,
    -10.17f, -9.96f, -9.74f, -9.54f, -9.34f, -9.14f, -8.94f, -8.75f,
    -8.57f, -8.39f, -8.21f, -8.04f, -7.86f, -7.7f, -7.53f, -7.37f,
    -7.21f, -7.06f, -6.9f, -6.75f, -6.6f, -6.46f, -6.32f, -6.18f,
    -6.04f, -5.9f, -5.77f, -5.63f, -5.5f, -5.37f, -5.25f, -5.12f,
    -5.0f, -4.88f, -4.76f, -4.64f, -4.52f, -4.41f, -4.29f, -4.18f,
    -4.07f, -3.96f, -3.85f, -3.75f, -3.64f, -3.54f, -3.43f, -3.33f,
    -3.23f, -3.13f, -3.03f, -2.94f, -2.84f, -2.74f, -2.65f, -2.56f,
    -2.47f, -2.37f, -2.28f, -2.19f, -2.11f, -2.02f, -1.93f, -1.85f,
    -1.76f, -1.68f, -1.59f, -1.51f, -1.43f, -1.35f, -1.27f, -1.19f,
    -1.11f, -1.03f, -0.95f, -0.87f, -0.8f, -0.72f, -0.65f, -0.57f,
    -0.5f, -0.43f, -0.35f, -0.28f, -0.21f, -0.14f, -0.07f, 0.0f
};

float FUN_0040dc20(int i_Step)
{
    return gs_afStepToDb[i_Step];
}

int FUN_0040dc30(float f_Volume)
{
    int i_Step = 127;

    for (int i = 0; i < 127; i++)
    {
        if (f_Volume < gs_afStepToDb[i + 1])
        {
            i_Step = i;
            break;
        }
    }
    return i_Step;
}

float usnd::CRolloffParam::f_fGetVolumeFromDistance(float f_Distance)
{
    if (m_fSaturationDistance >= f_Distance)
        return 0.0f;
    if (m_fStabilisationDistance <= f_Distance)
        return f_fUnknownGetStabilisationVolume();

    int i_Step = FUN_0040dc30(f_fUnknownGetStabilisationVolume());

    return FUN_0040dc20((int)((m_fStabilisationDistance - f_Distance) / (m_fStabilisationDistance - m_fSaturationDistance) * (127 - i_Step)) + i_Step);
}

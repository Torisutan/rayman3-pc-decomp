#undef _DLL
#include <stdio.h>
#include <math.h>
#include "SND/sndclink.hpp"
#include "SND/sndclanguagemng.hpp"
#include "SND/sndldbin.hpp"

extern "C"
{
#include "GAM/STRUCTUR/Engmode.h"
}

float dB[128] =
{
    -100.0f, -42.16f, -36.32f, -32.84f, -30.35f, -28.41f, -26.82f, -25.47f, -24.31f, -23.27f,
    -22.35f, -21.52f, -20.75f, -20.05f, -19.4f, -18.8f, -18.23f, -17.7f, -17.2f, -16.72f,
    -16.27f, -15.84f, -15.43f, -15.04f, -14.67f, -14.31f, -13.96f, -13.63f, -13.31f, -13.0f,
    -12.71f, -12.42f, -12.14f, -11.87f, -11.6f, -11.35f, -11.1f, -10.86f, -10.63f, -10.4f,
    -10.17f, -9.96f, -9.74f, -9.54f, -9.34f, -9.14f, -8.94f, -8.75f, -8.57f, -8.39f,
    -8.21f, -8.04f, -7.86f, -7.7f, -7.53f, -7.37f, -7.21f, -7.06f, -6.9f, -6.75f,
    -6.6f, -6.46f, -6.32f, -6.18f, -6.04f, -5.9f, -5.77f, -5.63f, -5.5f, -5.37f,
    -5.25f, -5.12f, -5.0f, -4.88f, -4.76f, -4.64f, -4.52f, -4.41f, -4.29f, -4.18f,
    -4.07f, -3.96f, -3.85f, -3.75f, -3.64f, -3.54f, -3.43f, -3.33f, -3.23f, -3.13f,
    -3.03f, -2.94f, -2.84f, -2.74f, -2.65f, -2.56f, -2.47f, -2.37f, -2.28f, -2.19f,
    -2.11f, -2.02f, -1.93f, -1.85f, -1.76f, -1.68f, -1.59f, -1.51f, -1.43f, -1.35f,
    -1.27f, -1.19f, -1.11f, -1.03f, -0.95f, -0.87f, -0.8f, -0.72f, -0.65f, -0.57f,
    -0.5f, -0.43f, -0.35f, -0.28f, -0.21f, -0.14f, -0.07f, 0.0f
};

void FUN_0046CD60(char *sz_Buffer, int s32_Value)
{
    if (s32_Value == 0)
    {
        sz_Buffer[0] = '0';
        sz_Buffer[1] = 0;
    }
    else
    {
        do
        {
            *sz_Buffer = (s32_Value & 15) + '0';
            s32_Value >>= 4;
            sz_Buffer++;
        }
        while (s32_Value);
        *sz_Buffer = 0;
    }
}

float int2dB(int s32_volume)
{
    if (s32_volume < 0)
        s32_volume = 0;
    if (s32_volume > 127)
        s32_volume = 127;
    return dB[s32_volume];
}

int s32FindIndexOfDbValue(float x_Value)
{
    int s32_Index = 0;
    float *pDb = dB;

    while (pDb < &dB[128])
    {
        if (x_Value < pDb[1])
        {
            s32_Index = pDb - dB;
            break;
        }
        pDb++;
    }
    return s32_Index;
}

unsigned char fn_bCreateVolumeModifier(const char *sz_Name, float f32x_Volume)
{
    unsigned char b_Answer = 0;
    TTypedVar<float> *po_FloatVar;

    po_FloatVar = (TTypedVar<float> *)CGlobalVarAccess::fs_roGetInst().fv_poCreateVar(sz_Name, CFloatVarType::fs_roGetInst(), 0);
    if (po_FloatVar)
    {
        b_Answer = 1;
        po_FloatVar->f_vSetValue(f32x_Volume);
    }
    return b_Answer;
}

int fn_s32GetVolumeModifier(const char *sz_Name)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    TTypedVar<float> *po_FloatVar;
    int s32_Answer = -1;

    po_FloatVar = (TTypedVar<float> *)ro_GlobVar.fv_poGetVar(sz_Name);
    if (po_FloatVar)
        s32_Answer = s32FindIndexOfDbValue(po_FloatVar->f_oGetValue());
    return s32_Answer;
}

unsigned char fn_bSetVolumeModifier(const char *sz_Name, int s32_Value)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    TTypedVar<float> *po_FloatVar;
    unsigned char b_Answer = 0;

    po_FloatVar = (TTypedVar<float> *)ro_GlobVar.fv_poGetVar(sz_Name);
    if (po_FloatVar)
    {
        po_FloatVar->f_vSetValue(int2dB(s32_Value));
        b_Answer = 1;
    }
    return b_Answer;
}

unsigned char FUN_00411f50(const char *sz_Name)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    unsigned char b_Answer = ro_GlobVar.fv_poGetVar(sz_Name) != NULL;

    if (b_Answer)
        ro_GlobVar.FUN_00411b20(sz_Name);
    return b_Answer;
}

unsigned int c_uiLanguages[6] = { 'en  ', 'fr  ', 'es  ', 'it  ', 'de  ' };

unsigned char fn_bSetLanguage(void)
{
    unsigned char bRet = 0;

    if (g_stEngineStructure.ucCurrentLanguage < 6)
    {
        usnd::CLanguageMng::fs_roGetInst().f_vSetCurrentLanguage(c_uiLanguages[g_stEngineStructure.ucCurrentLanguage]);
        bRet = 1;
    }
    return bRet;
}

unsigned char fn_bGetVolumeLineModifierString(int s32_LineId, char *sz_Buffer, int s32_Size)
{
    char ch_String[26] = "volume line modifier = %d";
    unsigned char bRet;

    bRet = s32_Size >= 46;
    if (bRet)
        sprintf(sz_Buffer, ch_String, s32_LineId);
    return bRet;
}

unsigned char FUN_0046D0B0(int s32_Value, usnd::sstring &ro_Name, const usnd::sstring &ro_Prefix)
{
    char ch_Buffer[256];

    FUN_0046CD60(ch_Buffer, s32_Value);
    ro_Name = ro_Prefix + usnd::sstring(ch_Buffer);
    return 1;
}

unsigned char FUN_0046D310(int s32_Value, usnd::sstring &ro_Name)
{
    static usnd::sstring o_Prefix("sound  modifier = ");

    return FUN_0046D0B0(s32_Value, ro_Name, o_Prefix);
}

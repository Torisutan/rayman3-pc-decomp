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

extern float dB[128];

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

#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"
#include <math.h>
#include <stdlib.h>

using namespace usnd;

tdpfn_vLibFn usnd::CProgExecLib::fs_poGetFn(unsigned int uiFn)
{
    switch (uiFn)
    {
        case 1:
            return fs_vRandom;
        case 2:
            return fs_vfRandom;
        case 3:
            return fs_vOutputDebugString;
        case 4:
            return fs_vCreateRes;
        case 5:
            return fs_vfAbs;
        case 6:
            return fs_viAbs;
        case 7:
            return fs_vfMod;
        case 8:
            return fs_viMod;
        case 9:
            return fs_vfInt2Float;
        case 10:
            return fs_vfPitchFromHalfTone;
        case 11:
            return fs_viSetTimer;
        case 12:
            return fs_vKillTimer;
        case 13:
            return fs_vfFloor;
        case 14:
            return fs_viFloor;
        case 15:
            return fs_vfCos;
        case 16:
            return fs_vfSin;
        case 17:
            return fs_vfLog10;
        case 18:
            return fs_vfLog;
        case 19:
            return fs_vfExp;
        case 20:
            return fs_vroGetThis;
        case 21:
            return fs_vfPow;
        case 22:
            return fs_viGetTime;
        case 23:
            return fs_vatoi;
        case 24:
            return fs_vsLeft;
        case 25:
            return fs_vsRight;
        case 26:
            return fs_vsMid;
    }
    return 0;
}

void usnd::CProgExecLib::fs_vRandom(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);
    bool    bAccess = o_Dest.f_bWriteAccess();
    int     iMax = *(int *)p_ucParams;
    int     iValue = (int)((float)rand() * iMax * (1.0f / 32767.0f));

    if (bAccess)
        o_Dest.f_vWrite(iValue);
}

void usnd::CProgExecLib::fs_vfRandom(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fMin = ((float *)p_ucParams)[0];
        float fMax = ((float *)p_ucParams)[1];

        float fValue = rand() * (fMax - fMin) * (1.0f / 32767.0f) + fMin;

        o_Dest.f_vWrite(fValue);
    }
}

void usnd::CProgExecLib::fs_vOutputDebugString(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    sstring *poString = *(sstring **)p_ucParams;

    if (poString)
        CPrgDbgCtrl::fs_roGetInst().f_roGetInterf().fv_vOutput(ro_Context, poString->c_str());
    else
        CPrgDbgCtrl::fs_roGetInst().f_roGetInterf().fv_vOutput(ro_Context, "<NULL>");
}

void usnd::CProgExecLib::fs_vCreateRes(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    if (!p_ucParams)
        return;

    unsigned int uiHighWord = fn_oUnknownInlinedRead<unsigned int>(p_ucParams, 0);
    unsigned int uiLowWord = fn_oUnknownInlinedRead<unsigned int>(p_ucParams, 4);

    CUUID     o_Id(uiHighWord, uiLowWord);
    CResData *poResData = (CResData *)CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(o_Id);
    CObjPtr   o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        if (poResData)
        {
            CResObj *poObj = poResData->fv_poCreateResObj();

            ro_Context.m_poContext->fv_bAddRunningObj(*poObj, *ro_Context.m_poResObj, true);
            o_Dest.f_vWrite(poObj);
            ro_Context.m_poContext->fv_vReleaseRunningObjRef(*poObj);
        }
        else
            o_Dest.f_vWrite(0);
    }
}

void usnd::CProgExecLib::fs_vfAbs(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fSrc = *(float *)p_ucParams;
        float fValue = fSrc < 0.0f ? -fSrc : fSrc;

        o_Dest.f_vWrite(fValue);
    }
}

void usnd::CProgExecLib::fs_viAbs(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        int iValue = *(int *)p_ucParams;

        if (iValue < 0)
            iValue = -iValue;
        o_Dest.f_vWrite(iValue);
    }
}

void usnd::CProgExecLib::fs_vfMod(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = ((float *)p_ucParams)[0];
        float fDiv = ((float *)p_ucParams)[1];

        if (fDiv == 0.0f)
            o_Dest.f_vWrite(0.0f);
        else
            o_Dest.f_vWrite((float)fmod(fValue, fDiv));
    }
}

void usnd::CProgExecLib::fs_viMod(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        int iValue = ((int *)p_ucParams)[0];
        int iDiv = ((int *)p_ucParams)[1];

        if (iDiv == 0)
            o_Dest.f_vWrite(0);
        else
            o_Dest.f_vWrite(iValue % iDiv);
    }
}

void usnd::CProgExecLib::fs_vfInt2Float(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)*(int *)p_ucParams);
}

static float gs_afHalfTones[12] =
{
    1.0f, 1.05946314f, 1.12246203f, 1.18920708f, 1.25992107f, 1.33483982f,
    1.41421354f, 1.49830711f, 1.58740103f, 1.68179286f, 1.78179741f, 1.88774860f
};

void usnd::CProgExecLib::fs_vfPitchFromHalfTone(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fHalfTone = *(float *)p_ucParams;

        if (fHalfTone >= 0.0f)
        {
            double dRest = fmod(fHalfTone, 12.0);
            double dTone = floor(dRest);
            unsigned int uiOctave = (unsigned int)floor(fHalfTone * (1.0 / 12.0));
            float  fPitch = gs_afHalfTones[(int)dTone];
            float  fDelta = (float)((dRest - dTone) * 0.05776226504666211) * fPitch;

            fHalfTone = fPitch + fDelta * (1.0f + 0.5f * fDelta);
            while (uiOctave > 0)
            {
                fHalfTone *= 2.0f;
                uiOctave--;
            }
        }
        else
        {
            fHalfTone = -fHalfTone;

            double dRest = fmod(fHalfTone, 12.0);
            double dTone = floor(dRest);
            unsigned int uiOctave = (unsigned int)floor(fHalfTone * (1.0 / 12.0));
            float  fPitch = gs_afHalfTones[(int)dTone];
            float  fDelta = (float)((dRest - dTone) * 0.05776226504666211) * fPitch;

            fHalfTone = 1.0f / (fPitch + fDelta * (1.0f + 0.5f * fDelta));
            while (uiOctave > 0)
            {
                fHalfTone *= 0.5f;
                uiOctave--;
            }
        }
        o_Dest.f_vWrite(fHalfTone);
    }
}

void usnd::CProgExecLib::fs_vfFloor(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = (float)floor(*(float *)p_ucParams);

        o_Dest.f_vWrite(fValue);
    }
}

void usnd::CProgExecLib::fs_viFloor(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((int)floor(*(float *)p_ucParams));
}

void usnd::CProgExecLib::fs_vfCos(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)cos(*(float *)p_ucParams));
}

void usnd::CProgExecLib::fs_vfSin(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)sin(*(float *)p_ucParams));
}

void usnd::CProgExecLib::fs_vfLog10(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = *(float *)p_ucParams;

        if (fValue <= 0.0f)
            fValue = 0.0f;
        else
            fValue = (float)log10(fValue);
        o_Dest.f_vWrite(fValue);
    }
}

void usnd::CProgExecLib::fs_vfLog(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = *(float *)p_ucParams;

        if (fValue <= 0.0f)
            fValue = 0.0f;
        else
            fValue = (float)log(fValue);
        o_Dest.f_vWrite(fValue);
    }
}

void usnd::CProgExecLib::fs_vfExp(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)exp(*(float *)p_ucParams));
}

void usnd::CProgExecLib::fs_vroGetThis(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CObjPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite(ro_Context.m_poResObj);
}

void usnd::CProgExecLib::fs_vfPow(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)pow(((float *)p_ucParams)[0], ((float *)p_ucParams)[1]));
}

void usnd::CProgExecLib::fs_viGetTime(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    o_Dest.f_bWriteAccess();
    o_Dest.f_vWrite(usnd_uiGetTime());
}

void usnd::CProgExecLib::fs_vatoi(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    sstring *poString = *(sstring **)p_ucParams;
    CIntPtr  o_Dest(ro_Context);

    o_Dest.f_bWriteAccess();
    o_Dest.f_vWrite(atoi(poString->c_str()));
}

void usnd::CProgExecLib::fs_vsLeft(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    sstring     &ro_String = **(sstring **)p_ucParams;
    unsigned int uiNb = ((unsigned int *)p_ucParams)[1];
    unsigned int uiSize = ro_String.length();

    if (uiNb > uiSize)
        uiNb = uiSize;

    sstring    o_Result = ro_String.f_oUnknownSubString(0, uiNb);
    CStringPtr o_Dest(ro_Context);

    o_Dest.f_bWriteAccess();
    o_Dest.f_vWrite(o_Result.c_str());
}

void usnd::CProgExecLib::fs_vsRight(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    sstring     &ro_String = **(sstring **)p_ucParams;
    unsigned int uiNb = ((unsigned int *)p_ucParams)[1];
    unsigned int uiSize = ro_String.length();

    if (uiNb > uiSize)
        uiNb = uiSize;

    sstring    o_Result = ro_String.f_oUnknownSubString(uiSize - uiNb, uiNb);
    CStringPtr o_Dest(ro_Context);

    o_Dest.f_bWriteAccess();
    o_Dest.f_vWrite(o_Result.c_str());
}

void usnd::CProgExecLib::fs_vsMid(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    sstring     &ro_String = **(sstring **)p_ucParams;
    unsigned int uiFirst = ((unsigned int *)p_ucParams)[1];
    unsigned int uiNb = ((unsigned int *)p_ucParams)[2];
    unsigned int uiSize = ro_String.length();

    if (uiFirst > uiSize)
        uiFirst = uiSize;
    if (uiNb > uiSize - uiFirst)
        uiNb = uiSize - uiFirst;

    sstring    o_Result = ro_String.f_oUnknownSubString(uiFirst, uiNb);
    CStringPtr o_Dest(ro_Context);

    o_Dest.f_bWriteAccess();
    o_Dest.f_vWrite(o_Result.c_str());
}

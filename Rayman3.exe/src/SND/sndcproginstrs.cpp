#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"
#include <stdio.h>

using namespace usnd;

const tdpfn_vProgInstr usnd::CProgInstrs::m_saFnLUT[151] =
{
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vJmp, fs_vJmpTrue, fs_vJmpFalse, fs_vNegInt, fs_vNegFloat, fs_vNegChar,
    fs_vNotInt, fs_vNotChar, fs_vLogNotBool, fs_vLogNotInt, fs_vLogNotFloat, fs_vLogNotChar, fs_vErrorFn,
    fs_vAssignInt, fs_vAssignChar, fs_vAssignFloat, fs_vAssignString, fs_vAddInt, fs_vAddFloat, fs_vAddChar,
    fs_vAddString, fs_vMulInt, fs_vMulFloat, fs_vMulChar, fs_vSubInt, fs_vSubFloat, fs_vSubChar, fs_vDivInt,
    fs_vDivFloat, fs_vDivChar, fs_vEqInt, fs_vEqEnum, fs_vEqFloat, fs_vEqChar, fs_vEqString, fs_vNeInt, fs_vNeEnum,
    fs_vNeFloat, fs_vNeChar, fs_vNeString, fs_vLtInt, fs_vLtEnum, fs_vLtFloat, fs_vLtChar, fs_vLtString, fs_vLeInt,
    fs_vLeEnum, fs_vLeFloat, fs_vLeChar, fs_vLeString, fs_vGtInt, fs_vGtEnum, fs_vGtFloat, fs_vGtChar, fs_vGtString,
    fs_vGeInt, fs_vGeEnum, fs_vGeFloat, fs_vGeChar, fs_vGeString, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, CProgInstrs2::fs_vPushResIdImm, CProgInstrs2::fs_vPushResId, CProgInstrs2::fs_vPushInt,
    CProgInstrs2::fs_vPushEnum, CProgInstrs2::fs_vPushFloat, CProgInstrs2::fs_vPushChar, CProgInstrs2::fs_vPushBool,
    CProgInstrs2::fs_vPushString, CProgInstrs2::fs_vPushHdlr, CProgInstrs2::fs_vPushObj, fs_vErrorFn, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, CProgInstrs2::fs_vLogOr, CProgInstrs2::fs_vLogAnd,
    CProgInstrs2::fs_vLogXor, CProgInstrs2::fs_vOrInt, CProgInstrs2::fs_vOrChar, CProgInstrs2::fs_vAndInt,
    CProgInstrs2::fs_vAndChar, CProgInstrs2::fs_vXorInt, CProgInstrs2::fs_vXorChar, fs_vAssignEnum, fs_vAssignObj,
    fs_vAddSP, fs_vSubSP, fs_vAssignBool, fs_vProgHandlerCall, fs_vAssignNullObj, fs_vConstrString, fs_vDestrString,
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vProcCall, fs_vProcCall, fs_vHandlerCall, fs_vMethodCall,
    fs_vStoreBP, fs_vInt2Float, fs_vInt2String, fs_vChar2String, fs_vChar2Int, fs_vChar2Float, fs_vFloat2String,
    fs_vLibFnCall, fs_vLibProcCall, fs_vIncChar, fs_vIncInt, fs_vIncFloat, fs_vIncString, fs_vDecChar, fs_vDecInt,
    fs_vDecFloat, fs_vAllHandlerCall, fs_vRetHdlr, fs_vAddSPImm, fs_vSubSPImm, fs_vStoreBPImm, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vRetHdlr, fs_vAssignIntImm, fs_vAssignFloatImm, fs_vAssignBoolImm,
    fs_vAssignResIdImm, fs_vAssignHdlrPtr, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vBool2String, fs_vEqBool,
    fs_vNeBool, fs_vEqNULLObj, fs_vNeNULLObj, fs_vAssignResId, CProgInstrs2::fs_vPushRef
};

tdpfn_vProgInstr usnd::CProgInstrs::fs_poGetFn(unsigned short uwInstr)
{
    return m_saFnLUT[uwInstr];
}

void usnd::CProgInstrs::fs_vAddChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 + ucValue2);
}

void usnd::CProgInstrs::fs_vAddFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 + fValue2);
}

void usnd::CProgInstrs::fs_vAddInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 + iValue2);
}

void usnd::CProgInstrs::fs_vAddString(CProgExecContext &ro_Context)
{
    sstring     oValue3;
    CStringPtr  o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
    {
        oValue3 = czValue1;
        oValue3 += czValue2;
        o_Dest.f_vWrite(oValue3.c_str());
    }
}

void usnd::CProgInstrs::fs_vAddSP(CProgExecContext &ro_Context)
{
    int iSize;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iSize);
    usnd_memset(&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos], 0, iSize);
    ro_Context.m_uiStackPos += iSize;
}

void usnd::CProgInstrs::fs_vAddSPImm(CProgExecContext &ro_Context)
{
    int iSize = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;
    usnd_memset(&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos], 0, iSize);
    ro_Context.m_uiStackPos += iSize;
}

void usnd::CProgInstrs::fs_vAllHandlerCall(CProgExecContext &ro_Context)
{
    sstring oName;
    int iOffset = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;

    const char *czName = ro_Context.m_czStrings + iOffset;
    void       *pv_Params = ro_Context.f_p_ucGetParams();

    if (ro_Context.m_poContext)
        ro_Context.m_poContext->fv_vCallHandler(czName, pv_Params);
}

void usnd::CProgInstrs::fs_vAssignBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    if (bAccess)
        o_Dest.f_vWrite(bValue1);
}

void usnd::CProgInstrs::fs_vAssignBoolImm(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    bool bValue = ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2] != 0;
    ro_Context.m_uiCodePos += 1;
    if (bAccess)
        o_Dest.f_vWrite(bValue);
}

void usnd::CProgInstrs::fs_vAssignChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1);
}

void usnd::CProgInstrs::fs_vAssignEnum(CProgExecContext &ro_Context)
{
    CEnumPtr o_Dest(ro_Context);
    unsigned short uwValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1);
}

void usnd::CProgInstrs::fs_vAssignFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    if (bAccess)
        o_Dest.f_vWrite(fValue1);
}

void usnd::CProgInstrs::fs_vAssignFloatImm(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    float fValue = *(float *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
    ro_Context.m_uiCodePos += 4;
    if (bAccess)
        o_Dest.f_vWrite(fValue);
}

void usnd::CProgInstrs::fs_vAssignHdlrPtr(CProgExecContext &ro_Context)
{
    unsigned char *p_ucBase;
    unsigned int   uiOffset;

    ro_Context.m_uiCodePos += 2;
    switch (*(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos])
    {
    case eOperandLocal:
        uiOffset = ro_Context.m_uiStackPos - ro_Context.f_iGetOperand();
        p_ucBase = ro_Context.m_p_ucStack;
        break;
    case eOperandProgGlobal:
        uiOffset = ro_Context.f_iGetOperand();
        p_ucBase = ro_Context.m_p_ucGlobals;
        break;
    default:
        fs_vError(ro_Context, "Internal error: invalid Hdlr var pointer!");
        ro_Context.m_uiCodePos += 12;
        return;
    }
    ro_Context.m_uiCodePos += 6;
    switch (*(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos])
    {
    case eOperandHdlr:
    {
        int iOffset = ro_Context.f_iGetOperand();

        ro_Context.m_uiCodePos += 6;

        const char *czName = ro_Context.m_czStrings + iOffset;

        *(CHandler **)&p_ucBase[uiOffset] = ro_Context.m_poHdlrMgr->fv_poGetHdlr(czName);
        break;
    }
    case eOperandLocal:
    case 14:
        *(CHandler **)&p_ucBase[uiOffset] = *(CHandler **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - ro_Context.f_iGetOperand()];
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandProgGlobal:
    case 8:
        *(CHandler **)&p_ucBase[uiOffset] = *(CHandler **)&ro_Context.m_p_ucGlobals[ro_Context.f_iGetOperand()];
        ro_Context.m_uiCodePos += 6;
        break;
    default:
        fs_vError(ro_Context, "Internal error: Hdlr pointer expected!");
        ro_Context.m_uiCodePos += 6;
        break;
    }
}

void usnd::CProgInstrs::fs_vAssignInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(iValue1);
}

void usnd::CProgInstrs::fs_vAssignIntImm(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    int iValue = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
    ro_Context.m_uiCodePos += 4;
    if (bAccess)
        o_Dest.f_vWrite(iValue);
}

void usnd::CProgInstrs::fs_vAssignNullObj(CProgExecContext &ro_Context)
{
    CObjPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite(0);
    else
        fs_vWarning(ro_Context, "Unable to assign ResObj* to NULL!");
}

void usnd::CProgInstrs::fs_vAssignObj(CProgExecContext &ro_Context)
{
    CResObj *poValue = 0;
    CObjPtr  o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    if (o_Dest.f_bWriteAccess())
    {
        fs_vReadObj(ro_Context, poValue);
        o_Dest.f_vWrite(poValue);
    }
    else
    {
        fs_vWarning(ro_Context, "Unable to assign ResObj* !");
        fs_vReadObj(ro_Context, poValue);
    }
}

void usnd::CProgInstrs::fs_vAssignString(CProgExecContext &ro_Context)
{
    CStringPtr  o_Dest(ro_Context);
    const char *czValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue);
    if (bAccess)
        o_Dest.f_vWrite(czValue);
}

void usnd::CProgInstrs::fs_vAssignResId(CProgExecContext &ro_Context)
{
    CResIdPtr o_Dest(ro_Context);
    CUUID     o_Id;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadResId(ro_Context, o_Id);
    if (bAccess)
        o_Dest.f_vWrite(o_Id);
}

void usnd::CProgInstrs::fs_vAssignResIdImm(CProgExecContext &ro_Context)
{
    CResIdPtr o_Dest(ro_Context);
    CUUID     o_Id;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    o_Id.m_uiHighWord = *(unsigned int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
    o_Id.m_uiLowWord = *(unsigned int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 4];
    ro_Context.m_uiCodePos += 8;
    if (bAccess)
        o_Dest.f_vWrite(o_Id);
}

void usnd::CProgInstrs::fs_vBool2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    bool       bValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue);
    if (bAccess)
    {
        if (bValue)
            o_Dest.f_vWrite("true");
        else
            o_Dest.f_vWrite("false");
    }
}

void usnd::CProgInstrs::fs_vChar2Float(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1);
}

void usnd::CProgInstrs::fs_vChar2Int(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1);
}

void usnd::CProgInstrs::fs_vChar2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    char       szText[2];

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, (unsigned char &)szText[0]);
    if (bAccess)
    {
        if (szText[0] == 0)
            o_Dest.f_vWrite(" ");
        else
        {
            szText[1] = 0;
            o_Dest.f_vWrite(szText);
        }
    }
}

void usnd::CProgInstrs::fs_vConstrString(CProgExecContext &ro_Context)
{
    unsigned char *p_ucBase;
    unsigned int   uiOffset;

    ro_Context.m_uiCodePos += 2;
    fs_vWriteString(ro_Context, p_ucBase, uiOffset);
    if (p_ucBase)
    {
        void *pv_String = salloc::allocate(sizeof(sstring));

        *(sstring **)&p_ucBase[uiOffset] = new (pv_String) sstring;
    }
    else
        fs_vWarning(ro_Context, "String constr: Write to NULL Ptr!");
}

void usnd::CProgInstrs::fs_vDecChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 - ucValue2);
}

void usnd::CProgInstrs::fs_vDecFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 - fValue2);
}

void usnd::CProgInstrs::fs_vDecInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 - iValue2);
}

void usnd::CProgInstrs::fs_vDestrString(CProgExecContext &ro_Context)
{
    unsigned char *p_ucBase;
    unsigned int   uiOffset;

    ro_Context.m_uiCodePos += 2;
    fs_vWriteString(ro_Context, p_ucBase, uiOffset);
    if (p_ucBase)
    {
        sstring *poString = *(sstring **)&p_ucBase[uiOffset];

        if (poString)
        {
            poString->~sstring();
            salloc::deallocate(poString, sizeof(sstring));
            *(sstring **)&p_ucBase[uiOffset] = 0;
        }
    }
}

void usnd::CProgInstrs::fs_vDivChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
    {
        if (ucValue2)
        o_Dest.f_vWrite(ucValue1 / ucValue2);
        else
        o_Dest.f_vWrite(0xFF);
    }
}

void usnd::CProgInstrs::fs_vDivFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
    {
        if (fValue2 != 0.0f)
        o_Dest.f_vWrite(fValue1 / fValue2);
        else
        o_Dest.f_vWrite(1e30f);
    }
}

void usnd::CProgInstrs::fs_vDivInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
    {
        if (iValue2)
        o_Dest.f_vWrite(iValue1 / iValue2);
        else
        o_Dest.f_vWrite(0x7FFF7FFF);
    }
}

void usnd::CProgInstrs::fs_vEqBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 == bValue2);
}

void usnd::CProgInstrs::fs_vEqChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 == ucValue2);
}

void usnd::CProgInstrs::fs_vEqEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 == uwValue2);
}

void usnd::CProgInstrs::fs_vEqFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 == fValue2);
}

void usnd::CProgInstrs::fs_vEqInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 == iValue2);
}

void usnd::CProgInstrs::fs_vEqNULLObj(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    CResObj *poValue = 0;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadObj(ro_Context, poValue);
    if (bAccess)
        o_Dest.f_vWrite(poValue == 0);
    else
        fs_vWarning(ro_Context, "Illegal bool for test (ResObj!=NULL)");
}

void usnd::CProgInstrs::fs_vEqString(CProgExecContext &ro_Context)
{
    CBoolPtr    o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
        o_Dest.f_vWrite(strcmp(czValue1, czValue2) == 0);
}

void usnd::CProgInstrs::fs_vFloat2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    float      fValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue);
    if (bAccess)
    {
        char szText[10];

        sprintf(szText, "%.3f", fValue);
        o_Dest.f_vWrite(szText);
    }
}

void usnd::CProgInstrs::fs_vGeChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 >= ucValue2);
}

void usnd::CProgInstrs::fs_vGeEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 >= uwValue2);
}

void usnd::CProgInstrs::fs_vGeFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 >= fValue2);
}

void usnd::CProgInstrs::fs_vGeInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 >= iValue2);
}

void usnd::CProgInstrs::fs_vGeString(CProgExecContext &ro_Context)
{
    CBoolPtr    o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
        o_Dest.f_vWrite(strcmp(czValue1, czValue2) >= 0);
}

void usnd::CProgInstrs::fs_vGtChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 > ucValue2);
}

void usnd::CProgInstrs::fs_vGtEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 > uwValue2);
}

void usnd::CProgInstrs::fs_vGtFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 > fValue2);
}

void usnd::CProgInstrs::fs_vGtInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 > iValue2);
}

void usnd::CProgInstrs::fs_vGtString(CProgExecContext &ro_Context)
{
    CBoolPtr    o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
        o_Dest.f_vWrite(strcmp(czValue1, czValue2) > 0);
}

void usnd::CProgInstrs::fs_vHandlerCall(CProgExecContext &ro_Context)
{
    tdstNamedHandlerCall stCall;
    int iOffset = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;

    const char *szName = ro_Context.m_czStrings + iOffset;
    void *pvParams = ro_Context.f_p_ucGetParams();

    stCall.m_szName = szName;
    stCall.m_pvParams = pvParams;
    ro_Context.m_poResObj->fv_vExecCmd(0x3E9, &stCall);
}

void usnd::CProgInstrs::fs_vIncChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 + ucValue2);
}

void usnd::CProgInstrs::fs_vIncFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 + fValue2);
}

void usnd::CProgInstrs::fs_vIncInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 + iValue2);
}

void usnd::CProgInstrs::fs_vIncString(CProgExecContext &ro_Context)
{
    CStringPtr  o_Dest(ro_Context);
    sstring     oValue;
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
    {
        sstring oValue3(czValue1);

        oValue3 += czValue2;
        o_Dest.f_vWrite(oValue3.c_str());
    }
}

void usnd::CProgInstrs::fs_vInt2Float(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite((float)iValue1);
}

void usnd::CProgInstrs::fs_vInt2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    int        iValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue);
    if (bAccess)
    {
        char szText[10];

        sprintf(szText, "%d", iValue);
        o_Dest.f_vWrite(szText);
    }
}

void usnd::CProgInstrs::fs_vJmp(CProgExecContext &ro_Context)
{
    unsigned int uiPos = ro_Context.m_uiCodePos;
    int          iOffset;

    ro_Context.m_uiCodePos = uiPos + 2;
    fs_vReadInt(ro_Context, iOffset);
    ro_Context.m_uiCodePos = uiPos + iOffset;
}

void usnd::CProgInstrs::fs_vJmpFalse(CProgExecContext &ro_Context)
{
    unsigned int uiPos = ro_Context.m_uiCodePos;
    int          iOffset;
    bool         bValue;

    ro_Context.m_uiCodePos = uiPos + 2;
    fs_vReadInt(ro_Context, iOffset);
    fs_vReadBool(ro_Context, bValue);
    if (!bValue)
        ro_Context.m_uiCodePos = uiPos + iOffset;
}

void usnd::CProgInstrs::fs_vJmpTrue(CProgExecContext &ro_Context)
{
    unsigned int uiPos = ro_Context.m_uiCodePos;
    int          iOffset;
    bool         bValue;

    ro_Context.m_uiCodePos = uiPos + 2;
    fs_vReadInt(ro_Context, iOffset);
    fs_vReadBool(ro_Context, bValue);
    if (bValue)
        ro_Context.m_uiCodePos = uiPos + iOffset;
}

void usnd::CProgInstrs::fs_vLeChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 <= ucValue2);
}

void usnd::CProgInstrs::fs_vLeEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 <= uwValue2);
}

void usnd::CProgInstrs::fs_vLeFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 <= fValue2);
}

void usnd::CProgInstrs::fs_vLeInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 <= iValue2);
}

void usnd::CProgInstrs::fs_vLeString(CProgExecContext &ro_Context)
{
    CBoolPtr    o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
        o_Dest.f_vWrite(strcmp(czValue1, czValue2) <= 0);
}

void usnd::CProgInstrs::fs_vLibFnCall(CProgExecContext &ro_Context)
{
    int iFn;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iFn);

    tdpfn_vLibFn pfn_vFn = CProgExecLib::fs_poGetFn(iFn);

    if (!pfn_vFn)
        fs_vError(ro_Context, "Unable to get Lib function!");
    else
        pfn_vFn(ro_Context, ro_Context.f_p_ucGetParams());
}

void usnd::CProgInstrs::fs_vLibProcCall(CProgExecContext &ro_Context)
{
    int iFn;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iFn);

    tdpfn_vLibFn pfn_vFn = CProgExecLib::fs_poGetFn(iFn);

    if (!pfn_vFn)
        fs_vError(ro_Context, "Unable to get Lib procedure!");
    else
        pfn_vFn(ro_Context, ro_Context.f_p_ucGetParams());
}

void usnd::CProgInstrs::fs_vLogNotInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 == 0);
}

void usnd::CProgInstrs::fs_vLogNotBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    if (bAccess)
        o_Dest.f_vWrite(!bValue1);
}

void usnd::CProgInstrs::fs_vLogNotChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 != 0);
}

void usnd::CProgInstrs::fs_vLogNotFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 < -1e-38f || fValue1 > 1e-38f);
}

void usnd::CProgInstrs::fs_vLtEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 < uwValue2);
}

void usnd::CProgInstrs::fs_vLtChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 < ucValue2);
}

void usnd::CProgInstrs::fs_vLtFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 < fValue2);
}

void usnd::CProgInstrs::fs_vLtInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 < iValue2);
}

void usnd::CProgInstrs::fs_vLtString(CProgExecContext &ro_Context)
{
    CBoolPtr    o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
        o_Dest.f_vWrite(strcmp(czValue1, czValue2) < 0);
}

void usnd::CProgInstrs::fs_vMethodCall(CProgExecContext &ro_Context)
{
    CResObj *poObj = 0;
    int      iCmd;

    ro_Context.m_uiCodePos += 2;
    fs_vReadObj(ro_Context, poObj);
    fs_vReadInt(ro_Context, iCmd);
    if (poObj)
        poObj->fv_vExecCmd(iCmd, &ro_Context.m_p_ucStack[ro_Context.m_uiBasePos]);
    else
        fs_vWarning(ro_Context, "Method call on NULL ResObj Ptr!!!");
}

void usnd::CProgInstrs::fs_vMulChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 * ucValue2);
}

void usnd::CProgInstrs::fs_vMulFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 * fValue2);
}

void usnd::CProgInstrs::fs_vMulInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 * iValue2);
}

void usnd::CProgInstrs::fs_vNeBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 != bValue2);
}

void usnd::CProgInstrs::fs_vNeChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 != ucValue2);
}

void usnd::CProgInstrs::fs_vNeEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 != uwValue2);
}

void usnd::CProgInstrs::fs_vNeFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 != fValue2);
}

void usnd::CProgInstrs::fs_vNeInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    o_Dest.f_vWrite(iValue1 != iValue2);
}

void usnd::CProgInstrs::fs_vNeNULLObj(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    CResObj *poValue = 0;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadObj(ro_Context, poValue);
    if (bAccess)
        o_Dest.f_vWrite(poValue != 0);
}

void usnd::CProgInstrs::fs_vNeString(CProgExecContext &ro_Context)
{
    CBoolPtr    o_Dest(ro_Context);
    const char *czValue1;
    const char *czValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, czValue1);
    fs_vReadString(ro_Context, czValue2);
    if (bAccess)
        o_Dest.f_vWrite(strcmp(czValue1, czValue2) != 0);
}

void usnd::CProgInstrs::fs_vNegChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(-ucValue1);
}

void usnd::CProgInstrs::fs_vNegFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    if (bAccess)
        o_Dest.f_vWrite(-fValue1);
}

void usnd::CProgInstrs::fs_vNegInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(-iValue1);
}

void usnd::CProgInstrs::fs_vNotChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(~ucValue1);
}

void usnd::CProgInstrs::fs_vNotInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(~iValue1);
}

void usnd::CProgInstrs::fs_vProcCall(CProgExecContext &ro_Context)
{
    CProgExecContext oContext(*ro_Context.m_poResObj, ro_Context.m_ro_pfnGetFn, ro_Context.m_poVarAccess4C, ro_Context.m_poVarAccess50);
    unsigned int uiFn = *(unsigned int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

    ro_Context.m_uiCodePos += 6;
    if (oContext.FUN_004331d0(ro_Context, uiFn))
    {
        while (true)
        {
            if (oContext.m_uiCodePos >= oContext.m_uiCodeSize)
                break;

            unsigned short uwInstr = *(unsigned short *)&oContext.m_p_ucCode[oContext.m_uiCodePos];
            tdpfn_vProgInstr pfn_vInstr = oContext.m_ro_pfnGetFn(uwInstr);

            pfn_vInstr(oContext);
        }
    }
}

void usnd::CProgInstrs::fs_vProgHandlerCall(CProgExecContext &ro_Context)
{
    CResObj *poObj = 0;

    ro_Context.m_uiCodePos += 2;
    fs_vReadObj(ro_Context, poObj);

    int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    ro_Context.m_uiCodePos += 4;
    if (poObj)
    {
        const char *czName = ro_Context.m_czStrings + iOffset;
        tdstProgHandlerCall stCall;

        stCall.m_pvParams = ro_Context.f_p_ucGetParams();
        stCall.m_szName = czName;
        stCall.m_bUnknown08 = false;
        if (poObj != ro_Context.m_poResObj)
            poObj->fv_vExecCmd(0x3EF, &stCall);
        else
            poObj->fv_vExecCmd(0x3E9, &stCall);
    }
    else
        fs_vWarning(ro_Context, "Handler call on NULL ResObj Ptr!!!");
}

void usnd::CProgInstrs::fs_vRetHdlr(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos = ro_Context.m_uiCodeSize + 0x100;
}

void usnd::CProgInstrs::fs_vSubChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 - ucValue2);
}

void usnd::CProgInstrs::fs_vSubFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 - fValue2);
}

void usnd::CProgInstrs::fs_vSubInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 - iValue2);
}

void usnd::CProgInstrs::fs_vSubSP(CProgExecContext &ro_Context)
{
    int iSize;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iSize);
    ro_Context.m_uiStackPos -= iSize;
}

void usnd::CProgInstrs::fs_vSubSPImm(CProgExecContext &ro_Context)
{
    int iSize = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;
    ro_Context.m_uiStackPos -= iSize;
}

void usnd::CProgInstrs::fs_vStoreBP(CProgExecContext &ro_Context)
{
    int iSize;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iSize);
    ro_Context.m_uiBasePos = ro_Context.m_uiStackPos - iSize;
}

void usnd::CProgInstrs::fs_vStoreBPImm(CProgExecContext &ro_Context)
{
    int iSize = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;
    ro_Context.m_uiBasePos = ro_Context.m_uiStackPos - iSize;
}

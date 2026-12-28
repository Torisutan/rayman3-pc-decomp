#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

void usnd::CProgInstrs2::fs_vAndChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 & ucValue2);
}

void usnd::CProgInstrs2::fs_vAndInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 & iValue2);
}

void usnd::CProgInstrs2::fs_vLogOr(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 || bValue2);
}

void usnd::CProgInstrs2::fs_vLogAnd(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 && bValue2);
}

void usnd::CProgInstrs2::fs_vLogXor(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 && bValue2 ? 0 : (bValue1 || bValue2 ? 1 : 0));
}

void usnd::CProgInstrs2::fs_vOrChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 | ucValue2);
}

void usnd::CProgInstrs2::fs_vOrInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 | iValue2);
}

void usnd::CProgInstrs2::fs_vXorInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 ^ iValue2);
}

void usnd::CProgInstrs2::fs_vXorChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 ^ ucValue2);
}

void usnd::CProgInstrs2::fs_vPushBool(CProgExecContext &ro_Context)
{
    bool bValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadBool(ro_Context, bValue1);
    *(bool *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = bValue1;
    ro_Context.m_uiStackPos += 1;
}

void usnd::CProgInstrs2::fs_vPushChar(CProgExecContext &ro_Context)
{
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadChar(ro_Context, ucValue1);
    *(unsigned char *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = ucValue1;
    ro_Context.m_uiStackPos += 1;
}

void usnd::CProgInstrs2::fs_vPushEnum(CProgExecContext &ro_Context)
{
    unsigned short uwValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadEnum(ro_Context, uwValue1);
    *(unsigned short *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = uwValue1;
    ro_Context.m_uiStackPos += 2;
}

void usnd::CProgInstrs2::fs_vPushFloat(CProgExecContext &ro_Context)
{
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadFloat(ro_Context, fValue1);

    float fValue = fValue1;

    *(float *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = fValue;
    ro_Context.m_uiStackPos += 4;
}

void usnd::CProgInstrs2::fs_vPushObj(CProgExecContext &ro_Context)
{
    CResObj *poValue = 0;

    ro_Context.m_uiCodePos += 2;
    fs_vReadObj(ro_Context, poValue);
    *(CResObj **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = poValue;
    ro_Context.m_uiStackPos += 4;
}

void usnd::CProgInstrs2::fs_vPushHdlr(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos += 2;
    if (*(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos] == eOperandHdlr)
    {
        int iOffset = ro_Context.f_iGetOperand();

        ro_Context.m_uiCodePos += 6;

        const char *szName = ro_Context.m_czStrings + iOffset;
        CHandler *poHdlr = ro_Context.m_poHdlrMgr->fv_poGetHdlr(szName);

        ro_Context.m_poContext->fv_vAddRunningObjRef(*ro_Context.m_poResObj);
        *(CHandler **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = poHdlr;
        ro_Context.m_uiStackPos += 8;
    }
    else
    {
        fs_vWarning(ro_Context, "Internal error: Hdlr pointer expected!");
        ro_Context.m_uiCodePos += 6;
    }
}

void usnd::CProgInstrs2::fs_vPushInt(CProgExecContext &ro_Context)
{
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iValue1);
    *(int *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = iValue1;
    ro_Context.m_uiStackPos += 4;
}

void usnd::CProgInstrs2::fs_vPushRef(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos += 2;
    switch (*(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos])
    {
    case eOperandLocal:
    {
        unsigned char *p_ucValue = &ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - ro_Context.f_iGetOperand()];

        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, p_ucValue);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        break;
    }
    case eOperandProgGlobal:
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, &ro_Context.m_p_ucGlobals[ro_Context.f_iGetOperand()]);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandOutParam:
    {
        int iOffset = ro_Context.f_iGetOperand();

        int   iType;
        void *pvValue;

        iType = fn_oUnknownInlinedRead<int>(ro_Context.m_p_ucParams, iOffset);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, iType);
        pvValue = fn_oUnknownInlinedRead<void *>(ro_Context.m_p_ucParams, iOffset + 4);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, pvValue);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        break;
    }
    case 9:
    {
        CVarAccess *poAccess = ro_Context.m_poVarAccess4C;
        int         iOffset = ro_Context.f_iGetOperand();
        CVar       *poVar = NULL;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;

            poVar = poAccess->fv_poGetVar(czName);
        }
        if (poVar)
        {
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 2);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, poVar);
            ro_Context.m_uiStackPos += 8;
        }
        else
        {
            fs_vError(ro_Context, "formal param: illegal global reference");
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, (void *)NULL);
            ro_Context.m_uiStackPos += 8;
        }
        break;
    }
    case 11:
    {
        CVarAccess *poAccess = ro_Context.m_poVarAccess50;
        int         iOffset = ro_Context.f_iGetOperand();
        CVar       *poVar = NULL;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;

            poVar = poAccess->fv_poGetVar(czName);
        }
        if (poVar)
        {
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 2);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, poVar);
            ro_Context.m_uiStackPos += 8;
        }
        else
        {
            fs_vError(ro_Context, "illegal owner reference");
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, (void *)NULL);
            ro_Context.m_uiStackPos += 8;
        }
        break;
    }
    default:
        fs_vError(ro_Context, "formal parameter: illegal reference");
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, (void *)NULL);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        break;
    }
}

void usnd::CProgInstrs2::fs_vPushResId(CProgExecContext &ro_Context)
{
    CUUID o_Id;

    ro_Context.m_uiCodePos += 2;
    fs_vReadResId(ro_Context, o_Id);
    fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, o_Id.m_uiHighWord);
    fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, o_Id.m_uiLowWord);
    ro_Context.m_uiStackPos += sizeof(CUUID);
}

void usnd::CProgInstrs2::fs_vPushResIdImm(CProgExecContext &ro_Context)
{
    CUUID o_Id;

    o_Id.m_uiHighWord = *(unsigned int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
    o_Id.m_uiLowWord = *(unsigned int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 6];
    ro_Context.m_uiCodePos += 10;
    *(unsigned int *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = o_Id.m_uiHighWord;
    *(unsigned int *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos + 4] = o_Id.m_uiLowWord;
    ro_Context.m_uiStackPos += sizeof(CUUID);
}

void usnd::CProgInstrs2::fs_vPushString(CProgExecContext &ro_Context)
{
    sstring *poValue;

    ro_Context.m_uiCodePos += 2;
    fs_vReadStringRef(ro_Context, poValue);
    *(sstring **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = poValue;
    ro_Context.m_uiStackPos += 4;
}

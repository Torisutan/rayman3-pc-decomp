#ifndef CDAPFN_H
#define CDAPFN_H

typedef struct CDAPFN_tdstRecord_
{
    unsigned long  ulSignature;
    unsigned long  ulState;
    unsigned long  ulSize;
    void         (*pfn)(void);
    unsigned long  ulOverhead;
    unsigned long  ulConstraint;
    unsigned long  a2_ulUnknown18[2];
    unsigned long  ulUnknown20;
    unsigned long  a25_ulUnknown24[25];
} CDAPFN_tdstRecord;

#define CDAPFN_M_stRecord(Function, ulConstraint) \
    { 0xD4F70933, 4, 0x84, (void (*)(void))Function, 4, ulConstraint, { 0, 0 }, 1 }

#define CDAPFN_DECLARE_GLOBAL(Function)                                                             \
    void CDAPFN0506_X_##Function(void);                                                             \
    extern CDAPFN_tdstRecord CDAPFN0506_##Function;                                                 \
    extern CDAPFN_tdstRecord CDAPFN0506_CDAPFN0506_X_##Function

#define CDAPFN_DEFINE_RECORDS(Function)                                                             \
    CDAPFN_tdstRecord CDAPFN0506_##Function = CDAPFN_M_stRecord(Function, 0);                       \
    CDAPFN_tdstRecord CDAPFN0506_CDAPFN0506_X_##Function = CDAPFN_M_stRecord(CDAPFN0506_X_##Function, 2)

#define CDAPFN_ENDMARK(Function) \
    if (CDAPFN0506_##Function.ulState == 0) CDAPFN0506_##Function.pfn()

#define CDAPFN_ENDMARK_X(Function)                                              \
    if (CDAPFN0506_##Function.ulState == 0) CDAPFN0506_X_##Function();          \
    CDAPFN_ENDMARK(CDAPFN0506_X_##Function)

#endif

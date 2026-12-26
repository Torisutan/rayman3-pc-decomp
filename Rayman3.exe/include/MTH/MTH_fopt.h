#ifndef __MTH_MTH_FOPT_H__
#define __MTH_MTH_FOPT_H__

extern unsigned long MTH_g_a2048_fSquareRootTable[1024*2];

#define MTH_M_xSqrtLow( A )             \
 ( MTH_fn_fSquareRootOpt( A ) )
#define MTH_M_xQuickSqrt MTH_M_xSqrtLow

__inline float MTH_fn_fSquareRootOpt(float f)
{
    float res_sqrt;

    _asm
    {
        mov  ebx,f
        mov  eax,f
        and  ebx,0x7F800000
        and  eax,0x00FFE000
        add  ebx,0x3F800000
        shr  ebx,1
        shr  eax,11
        and  ebx,0x7F800000
        add  ebx,dword ptr[MTH_g_a2048_fSquareRootTable+eax]
        mov  dword ptr[res_sqrt],ebx
    }
    return (res_sqrt);
}

extern unsigned long MTH_g_a1024_fInverse[1024];

#define MTH_M_xInvLow( A )              \
 ( MTH_fn_fInverseOpt( A ) )

__inline float MTH_fn_fInverseOpt(float f)
{
    float res_inv;

    _asm
    {
        mov  ebx,f
        mov  ecx,0x7E800000
        mov  eax,ebx
        and  eax,0x007FE000
        and  ebx,0xFF800000
        shr  eax,11
        sub  ecx,ebx
        add  ecx,dword ptr[MTH_g_a1024_fInverse + eax]
        mov  dword ptr[res_inv],ecx
    }
    return (res_inv);
}

extern unsigned long MTH_g_a2048_fInvSquareRootTable[1024*2];

#define MTH_M_xInvSqrtLow( A )          \
 ( MTH_fn_fInvSquareRootOpt( A ) )
#define MTH_M_xQuickInvSqrt MTH_M_xInvSqrtLow

__inline float MTH_fn_fInvSquareRootOpt(float f)
{
    float res_invsqrt;

    _asm
    {
        mov  ecx,f
        mov  eax,f
        and  ecx,0x7F800000
        mov  ebx,0xBD800000
        and  eax,0x00FFE000
        sub  ebx,ecx
        shr  ebx,1
        shr  eax,11
        and  ebx,0x7F800000
        add  ebx,dword ptr[MTH_g_a2048_fInvSquareRootTable + eax]
        mov  dword ptr[res_invsqrt],ebx
    }
    return (res_invsqrt);
}

#define MTH_M_xDivOpt MTH_M_xDivLow
#define MTH_M_xInvMedium( A )           \
                (  MTH_C_ONE / (A) )
#define MTH_M_xInvOpt MTH_M_xInvMedium
#define MTH_M_xInvSqrtMedium( A )           \
                ( MTH_C_ONE / (float) sqrt((double) (A)) )
#define MTH_M_xInvSqrtOpt MTH_M_xInvSqrtMedium
#define MTH_M_xSqrtMedium( A )           \
                ( (float) sqrt((double) (A)) )
#define MTH_M_xSqrtOpt MTH_M_xSqrtMedium

#endif

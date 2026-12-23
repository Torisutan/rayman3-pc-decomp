#ifndef __MTH_MTH_FOPT_H__
#define __MTH_MTH_FOPT_H__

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

#define MTH_M_xDivOpt MTH_M_xDivLow

#endif

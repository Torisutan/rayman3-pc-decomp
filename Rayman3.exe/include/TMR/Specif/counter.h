#ifndef __TMR_SPECIF_COUNTER_H__
#define __TMR_SPECIF_COUNTER_H__

unsigned int TMR_fn_ulFastGetInternalCounter(void);

#pragma warning(disable:4035)
static __inline unsigned long TMR_fn_ulFastGetInternalCounter(void)
{
    __asm
    {
        push edx
        _emit 0x0F
        _emit 0x31
        pop edx
    }
}
#pragma warning(default:4035)

#endif

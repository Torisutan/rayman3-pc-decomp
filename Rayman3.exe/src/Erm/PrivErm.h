#ifndef __ERM_PRIVERM_H__
#define __ERM_PRIVERM_H__

#include <stdlib.h>

void exit(int);

#define Erm_M_AnErrorWasRaised() \
{ \
    __asm \
    { \
        int 3h \
    } \
}
#define Erm_M_Error_Exit() \
{ \
    Erm_M_AnErrorWasRaised(); \
    if (p_fn_ExitAppliCallBack) \
        p_fn_ExitAppliCallBack(); \
}

#endif

#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "IPT.h"
#include "MEC.h"

struct SYSTEMTIME_ {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

unsigned char fn_ucSetFieldSystemDate(void)
{
    return 1;
}

unsigned char fn_ucSetFieldSystemTime(void)
{
    return 1;
}

#include <string.h>
#include "MEC.h"
#include "SCT.h"
#include "LDR/Specif/u_memory.h"

struct DNM_stReport* DNM_p_stReportDefaultInit(struct DNM_stReport* _p_stReport)
{
    memset(_p_stReport, 0, 0x16C);
    return _p_stReport;
}

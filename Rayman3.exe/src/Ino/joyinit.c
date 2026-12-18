#include "AI.h"
#include "HMU.h"
#include "INO.h"
#include "IPT.h"
#include "SVG.h"

struct stDevice {
    unsigned short m_uwType;
    short m_wPort;
    int m_p_stCaps;
    struct anon_0* m_p_stState;
    unsigned long m_ulLastTimeCount;
    short m_wHistoricSize;
    short m_wHistoricHead;
    short m_wRecordNumber;
    void* m_pvHistoric;
    short (*m_pfnRead)(struct stDevice*);
};

struct anon_0 {
    unsigned char m_ucStatus;
};

void HMU_fn_vCreateCriticalSection(void)
{
    if (HMU_g_bHMU_CS_Created == 0)
    {
        InitializeCriticalSection(&g_stHMU_CS);
        HMU_g_bHMU_CS_Created = 1;
    }
}

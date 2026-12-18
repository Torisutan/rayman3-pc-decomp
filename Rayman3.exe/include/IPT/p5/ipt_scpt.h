#ifndef __IPT_P5_IPT_SCPT_H__
#define __IPT_P5_IPT_SCPT_H__

struct IPT_tdstKeyWordElement_;

extern unsigned char g_ucIPTModuleId;

void IPT_fn_vFirstInitInput(void);
struct IPT_tdstKeyWordElement_* IPT_fn_hAllocKeyWord(void);

char* IPT_fn_p_szGetNameOfKeyName(unsigned short uwKeyCode, unsigned char ucFrenchOrAmerican);

#endif

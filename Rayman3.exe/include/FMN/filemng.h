#ifndef __FMN_FILEMNG_H__
#define __FMN_FILEMNG_H__

struct FIL_tdstInternalGeneral_ {
    unsigned char ucDisplayInformation;
};

extern struct FIL_tdstInternalGeneral_ g_stInternalGeneral;
extern unsigned char g_ucFILModuleId;

void FIL_fn_vFirstInit(void);
char* FMN_SCE_AddBaseDirectory(char* buffer);
char* FMN_SCE_ConvertPath2DVD(char* buffer);

#endif

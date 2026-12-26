#ifndef __FIL_SPECIF_PC_DIRECTORY_H__
#define __FIL_SPECIF_PC_DIRECTORY_H__

struct FIL_tdstPictureFile_;

void FUN_0055e1c0(struct FIL_tdstPictureFile_ *p_stFile, char *p_szName, char *p_szMode, unsigned char bInMemory);
void FUN_0055e200(struct FIL_tdstPictureFile_ *p_stFile);
unsigned long FUN_0055e220(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile);

#endif

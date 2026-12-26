#ifndef __FIL_SPECIF_PC_FILE_H__
#define __FIL_SPECIF_PC_FILE_H__

struct FIL_tdstFileNameListElement_;
struct FIL_tdstFileNameList_;
struct FIL_tdstGF_;

void FIL_fn_vDestroyOnElementInFileNameList(struct FIL_tdstFileNameListElement_* hFileNameListElement);
struct FIL_tdstFileNameList_* FIL_fn_hSearchFile(char *_szFileName, unsigned long ulAttrib);
unsigned char FIL_fn_bIsFileExist(char *_szFileName);
unsigned long FUN_0055aec0(struct FIL_tdstGF_ *p_stGF);
void FUN_0055af10(struct FIL_tdstGF_ *p_stGF);
void FUN_0055af40(struct FIL_tdstGF_ *p_stGF);
void FUN_0055b0a0(struct FIL_tdstGF_ *p_stGF);
void FUN_0055b8c0(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat);

#endif

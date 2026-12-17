#ifndef __FIL_FIL_PUB_H__
#define __FIL_FIL_PUB_H__

#include "FIL/FIL_Pub.h"

struct FIL_tdstFileNameList_ {
    struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn hFileNameListAnchor;
};

int Erm_fn_iMessageBox(char* _szText, char* _szTitle);
unsigned int FIL_fn_ulGetNumberOfFiles(struct FIL_tdstFileNameList_* hHandleToFileNameList);

#endif

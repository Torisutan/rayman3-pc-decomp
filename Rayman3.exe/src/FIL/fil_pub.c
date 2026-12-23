#include <stdio.h>
#include "AI.h"
#include "ERM.h"
#include "FIL.h"
#include "ago.h"

unsigned int FIL_fn_ulGetNumberOfFiles(struct FIL_tdstFileNameList_* hHandleToFileNameList)
{
    return hHandleToFileNameList->hFileNameListAnchor.lNumberOfElementsDyn;
}

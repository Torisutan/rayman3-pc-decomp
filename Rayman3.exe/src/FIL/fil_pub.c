#include <stdio.h>
#include "Ago.h"
#include "FIL.h"
#include "IPT.h"

unsigned int FIL_fn_ulGetNumberOfFiles(struct FIL_tdstFileNameList_* hHandleToFileNameList)
{
    return hHandleToFileNameList->hFileNameListAnchor.lNumberOfElementsDyn;
}

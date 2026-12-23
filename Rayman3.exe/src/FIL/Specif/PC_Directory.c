#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include <io.h>
#include "SVG.h"

void __cdecl FIL_PC_fn_vAddMatchToFileNameList(struct FIL_tdstFileNameList_* hFileNameList,
                                                char *szBase,
                                                struct _finddata_t *p_stFindData,
                                                unsigned long ulAttribMask)
{
    struct FIL_tdstFileNameListElement_* p_stElem;

    if ((p_stFindData->attrib & ulAttribMask) && strcmp(p_stFindData->name, ".") && strcmp(p_stFindData->name, ".."))
    {
        p_stElem = (struct FIL_tdstFileNameListElement_*)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameListElement_), 1);
        LST2_M_DynamicInitElement(p_stElem);
        if (*szBase != '\0')
        {
            p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(szBase) + strlen(p_stFindData->name) + 2, 1);
            sprintf(p_stElem->szFileName, "%s\\%s", szBase, p_stFindData->name);
        }
        else
        {
            p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(p_stFindData->name) + 1, 1);
            sprintf(p_stElem->szFileName, "%s", p_stFindData->name);
        }
        LST2_M_DynamicAddTail(&hFileNameList->hFileNameListAnchor, p_stElem);
    }
}

#ifndef __FIL_FIL_PUB_H__
#define __FIL_FIL_PUB_H__

struct FIL_tdstFileNameListElement_ {
    struct FIL_tdstFileNameListElement_* hNextBrotherDyn;
    struct FIL_tdstFileNameListElement_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn* hFatherDyn;
    int szFileName;
};

struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn {
    struct FIL_tdstFileNameListElement_* hFirstElementDyn;
    struct FIL_tdstFileNameListElement_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct FIL_tdstFileNameList_ {
    struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn hFileNameListAnchor;
};

int Erm_fn_iMessageBox(char* _szText, char* _szTitle);
unsigned int FIL_fn_ulGetNumberOfFiles(struct FIL_tdstFileNameList_* hHandleToFileNameList);

#endif

#include <stdio.h>
#include <io.h>
#include "GAM.h"
#include "MMG.h"

void SAV2_fn_vDeletePipelineElement(char* p_szElementName);

void* SAV2_fn_p_vMalloc(unsigned int ulSize)
{
    void* p_vPtr;

    Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
    p_vPtr = fn_p_vGenAlloc(ulSize, 0);
    if (p_vPtr != NULL)
        memset(p_vPtr, 0, ulSize);
    return p_vPtr;
}

void FUN_00449780(void *p_vData)
{
    if (p_vData != NULL)
    {
        Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
        fn_vGenFree(p_vData, 0);
    }
}

void SAV2_fn_vFindGoodTypeAndOptionsFromString(char* p_szElementOptions, enum SAV2_tdeDataType_* p_ucType, unsigned char* p_bStatic, unsigned char* p_bSave)
{
    *p_ucType = SAV2_eU8;
    *p_bStatic = 0;
    *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'S') != NULL) || (strchr(p_szElementOptions, 's') != NULL))
        *p_bStatic = 1;
    else if ((strchr(p_szElementOptions, 'D') != NULL) || (strchr(p_szElementOptions, 'd') != NULL))
        *p_bStatic = 0;

    if ((strchr(p_szElementOptions, 'O') != NULL) || (strchr(p_szElementOptions, 'o') != NULL))
        *p_bSave = 1;
    else if ((strchr(p_szElementOptions, 'N') != NULL) || (strchr(p_szElementOptions, 'n') != NULL))
        *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'C') != NULL) || (strchr(p_szElementOptions, 'c') != NULL))
        *p_ucType = SAV2_eU8;
    else if ((strchr(p_szElementOptions, 'W') != NULL) || (strchr(p_szElementOptions, 'w') != NULL))
        *p_ucType = SAV2_eU16;
    else if ((strchr(p_szElementOptions, 'L') != NULL) || (strchr(p_szElementOptions, 'l') != NULL))
        *p_ucType = SAV2_eU32;
    else if ((strchr(p_szElementOptions, 'F') != NULL) || (strchr(p_szElementOptions, 'f') != NULL))
        *p_ucType = SAV2_eFloat;
    else if ((strchr(p_szElementOptions, 'V') != NULL) || (strchr(p_szElementOptions, 'v') != NULL))
        *p_ucType = SAV2_eVector;
    else if ((strchr(p_szElementOptions, 'T') != NULL) || (strchr(p_szElementOptions, 't') != NULL))
        *p_ucType = SAV2_eString;
}

void FUN_00449970(struct SAV2_tdstElement_ *p_stElement, unsigned char bStatic, unsigned char bSave, unsigned char ucType)
{
    p_stElement->ucDataInformation = (unsigned char)((bStatic * 0x10) | (bSave * 0x30) | ucType);
}

unsigned char FUN_00449990(struct SAV2_tdstElement_ *p_stElement)
{
    return (unsigned char)(p_stElement->ucDataInformation & 0x20);
}

enum SAV2_tdeDataType_ SAV2_fn_eGiveElementTypeFromAIType(enum tdeVariableType_ _eIAType)
{
    enum SAV2_tdeDataType_ eDataType = 0;

    if ((_eIAType == E_vt_Boolean) || (_eIAType == E_vt__128To127) || (_eIAType == E_vt_0To255))
        eDataType = SAV2_eU8;
    else if ((_eIAType == E_vt__32768To32767) || (_eIAType == E_vt_0To65535))
        eDataType = SAV2_eU16;
    else if ((_eIAType == E_vt_Integer) || (_eIAType == 7))
        eDataType = SAV2_eU32;
    else if (_eIAType == E_vt_Float)
        eDataType = SAV2_eFloat;
    else if (_eIAType == E_vt_Vector)
        eDataType = SAV2_eVector;
    else if ((_eIAType == 9) || (_eIAType == E_vt_Text))
        eDataType = SAV2_eString;

    return eDataType;
}

unsigned char FUN_00449a10(enum SAV2_tdeDataType_ eType, enum tdeVariableType_ _eIAType)
{
    unsigned char bOk = 0;

    if (eType == SAV2_fn_eGiveElementTypeFromAIType(_eIAType))
        bOk = 1;
    return bOk;
}

struct SAV2_tdstElement_ *FUN_00449a30(char *p_szElementName, unsigned char bStatic, unsigned char bSave, unsigned char ucType)
{
    struct SAV2_tdstElement_ *p_stElement;

    p_stElement = (struct SAV2_tdstElement_ *)SAV2_fn_p_vMalloc(sizeof(struct SAV2_tdstElement_));
    p_stElement->p_szElementName = (long)SAV2_fn_p_vMalloc(strlen(p_szElementName) + 1);
    strcpy((char *)p_stElement->p_szElementName, p_szElementName);
    p_stElement->uData.p_vArray = 0;
    FUN_00449970(p_stElement, bStatic, bSave, ucType);
    return p_stElement;
}

struct SAV2_tdstElement_* SAV2_fn_p_stFindElementByName(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;

    for (p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherDyn)
    {
        if (_stricmp((char*)p_stElement->p_szElementName, p_szElementName) == 0)
            return p_stElement;
    }

    return NULL;
}

void SAV2_fn_vDeclareAField(char* p_szElementName, int ucType, unsigned int ulNumberOfElement, unsigned char bStatic, unsigned char bSave)
{
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);

    p_stElement = FUN_00449a30(p_szElementName, bStatic, bSave, ucType);
    p_stElement->ucNumberOfData = (unsigned char)ulNumberOfElement;
    if (ulNumberOfElement != 1)
        p_stElement->uData.p_vArray = (long)SAV2_fn_p_vMalloc(SAV2_g_ulSizeByType[ucType] * ulNumberOfElement);

    if (p_stElement->hNextBrotherDyn != NULL)
        p_stElement->hNextBrotherDyn->hPrevBrotherDyn = p_stElement->hPrevBrotherDyn;
    if (p_stElement->hPrevBrotherDyn != NULL)
        p_stElement->hPrevBrotherDyn->hNextBrotherDyn = p_stElement->hNextBrotherDyn;
    if (p_stElement->hFatherDyn != NULL)
    {
        p_stElement->hFatherDyn->lNumberOfElementsDyn--;
        if (p_stElement->hFatherDyn->hFirstElementDyn == p_stElement)
            p_stElement->hFatherDyn->hFirstElementDyn = p_stElement->hNextBrotherDyn;
        if (p_stElement->hFatherDyn->hLastElementDyn == p_stElement)
            p_stElement->hFatherDyn->hLastElementDyn = p_stElement->hPrevBrotherDyn;
    }
    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = NULL;
    p_stElement->hFatherDyn = NULL;

    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn;
    p_stElement->hFatherDyn = &SAV2_g_stList.SAV2_ListAnchor;
    if (SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn == NULL)
        SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn = p_stElement;
    else
        SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn->hNextBrotherDyn = p_stElement;
    SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn = p_stElement;
    SAV2_g_stList.SAV2_ListAnchor.lNumberOfElementsDyn++;
}

void SAV2_fn_vDeleteAField(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vDeleteAllPipeline(void)
{
    struct SAV2_tdstElement_* p_stNextElement;
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        SAV2_fn_vDeletePipelineElement((char*)p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

void SAV2_fn_vDeletePipelineElement(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if ((p_stElement != NULL) && ((p_stElement->ucDataInformation & 0x10) == 0))
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vSetAValueAtIndex(p_szElementName, 0, p_stParam);
}

void SAV2_fn_vSetValueInPipeline(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((struct tdstGetSetParam_*)p_stParam)->eType), 1, 1, 0);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

void SAV2_fn_vSetValueForSave(char* p_szElementName, void* p_stParam)
{

    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((struct tdstGetSetParam_*)p_stParam)->eType), 1, 1, 1);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

unsigned char SAV2_fn_bRemoveSaveFromDisk(char* p_szSaveName)
{
    char szPath[260];

    sprintf(szPath, "%s\\%s.sav", FUN_0055a930(), p_szSaveName);
    if (_unlink(szPath) == 0)
    {
        SAV2_ExitCode = 1;
        return 1;
    }

    SAV2_ExitCode = 0;
    return 0;
}

void FUN_0044b150(void)
{
    if (SAV2_g_hExistSaveOnDisk != NULL)
        FIL_fn_vDestroySearchedFile(SAV2_g_hExistSaveOnDisk);
    SAV2_g_hExistSaveOnDisk = NULL;
}

unsigned char SAV2_fn_ucGetNumberOfExistingSave(void)
{
    if (SAV2_g_hExistSaveOnDisk)
    {
        return FIL_fn_ulGetNumberOfFiles((struct FIL_tdstFileNameList_*)SAV2_g_hExistSaveOnDisk);
    }
    return 0;
}

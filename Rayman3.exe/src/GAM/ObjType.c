#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "LST.h"
#include "MOR.h"

struct tdstObjectType_ g_stObjectTypes;

unsigned char fn_ucFindFamilyIdOfFamilyType(int otType)
{
    struct tdstObjectTypeElement_* hHandleToObjectTypeElement;
    unsigned int i;
    LST2_M_DynamicGetElementNumber(&g_stObjectTypes.hFamilyType, hHandleToObjectTypeElement, (unsigned int)otType, i);
    return hHandleToObjectTypeElement->ucPermanentId;
}

int fn_otFindFamilyTypeOfFamilyTypeName(char* szType)
{
    int otType = -1;
    unsigned int i = 0;
    struct tdstObjectTypeElement_* hHandleToObjectTypeElement = g_stObjectTypes.hFamilyType.hFirstElementDyn;

    while (hHandleToObjectTypeElement) {
        if (!strcasecmp(szType, (char*)hHandleToObjectTypeElement->szName))
            otType = i;
        hHandleToObjectTypeElement = hHandleToObjectTypeElement->hNextBrotherDyn;
        i++;
    }
    return otType;
}

unsigned char fn_ucFindPersonalIdOfPersonalType(int otType)
{
    struct tdstObjectTypeElement_* hHandleToObjectTypeElement;
    unsigned int i;
    LST2_M_DynamicGetElementNumber(&g_stObjectTypes.hPersonalType, hHandleToObjectTypeElement, (unsigned int)otType, i);
    return hHandleToObjectTypeElement->ucPermanentId;
}

char* fn_szFindPersonalTypeNameOfPersonalType(int otType)
{
    struct tdstObjectTypeElement_* hHandleToObjectTypeElement;
    unsigned int i;
    LST2_M_DynamicGetElementNumber(&g_stObjectTypes.hPersonalType, hHandleToObjectTypeElement, (unsigned int)otType, i);
    if (hHandleToObjectTypeElement)
        return (char*)hHandleToObjectTypeElement->szName;
    return NULL;
}

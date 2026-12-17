#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MOR.h"

char* fn_szFindModelTypeNameOfModelType(int otType)
{
    struct tdstObjectTypeElement_* hHandleToObjectTypeElement;
    unsigned int i;
    for (i = 0, hHandleToObjectTypeElement = g_stObjectTypes.hModelType.hFirstElementDyn; i < (unsigned int)otType; i++, hHandleToObjectTypeElement = hHandleToObjectTypeElement->hNextBrotherDyn) ;
    if (hHandleToObjectTypeElement)
        return (char*)hHandleToObjectTypeElement->szName;
    return NULL;
}

char* fn_szFindPersonalTypeNameOfPersonalType(int otType)
{
    struct tdstObjectTypeElement_* hHandleToObjectTypeElement;
    unsigned int i;
    for (i = 0, hHandleToObjectTypeElement = g_stObjectTypes.hPersonalType.hFirstElementDyn; i < (unsigned int)otType; i++, hHandleToObjectTypeElement = hHandleToObjectTypeElement->hNextBrotherDyn) ;
    if (hHandleToObjectTypeElement)
        return (char*)hHandleToObjectTypeElement->szName;
    return NULL;
}

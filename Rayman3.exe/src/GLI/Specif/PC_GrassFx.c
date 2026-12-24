#include <string.h>
#include "GLI.h"
#include "GEO.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"

long FUN_00497ac0(struct GEO_tdstElementIndexedTriangles_* p_stElement)
{
    struct GLI_tdstMaterial_* p_stMaterial = p_stElement->hVisualMaterial;
    long bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "grassfx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}

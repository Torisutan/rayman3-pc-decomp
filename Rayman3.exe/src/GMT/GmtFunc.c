#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "MTH.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "GmtMacro.h"
#include "GmtVProt.h"

unsigned char g_ucGmtModuleId = 255;

struct GMT_tdstGameMaterial_* (*GMT_p_fn_hVirtualCreate)(void);

void (*GMT_p_fn_vVirtualDestroy)(struct GMT_tdstGameMaterial_*);

void (*GMT_p_fn_vVirtualCopy)(struct GMT_tdstGameMaterial_*, struct GMT_tdstGameMaterial_*);

unsigned short GMT_fn_hGetCollideMaterialIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial)
{
    return hCollideMaterial->xIdentifier;
}

struct MTH3D_tdstVector_* GMT_fn_p_stGetCollideMaterialDirectionHandle(struct GMT_tdstCollideMaterial_* hCollideMaterial)
{
    return &hCollideMaterial->stDirection;
}

float GMT_fn_xGetCollideMaterialCoeff(struct GMT_tdstCollideMaterial_* hCollideMaterial)
{
    return hCollideMaterial->xCoeff;
}

unsigned short GMT_fn_wGetCollideMaterialTypeForAi(struct GMT_tdstCollideMaterial_* hCollideMaterial)
{
    return hCollideMaterial->wTypeForAi;
}

unsigned char GMT_fn_xMultipleTestCollideIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial, unsigned short xMask)
{
    unsigned short xIdentifier;

    xIdentifier = GMT_fn_hGetCollideMaterialIdentifier(hCollideMaterial);
    xIdentifier = (unsigned short)(xIdentifier & xMask);

    if (xIdentifier == xMask)
        return 1;
    else
        return 0;
}

void GMT_fn_vResetEntireMask(unsigned short* p_xMask)
{
    *p_xMask = 0;
}

void GMT_fn_vInitFor3DOS(void)
{
    GMT_p_fn_hVirtualCreate = GMT_fn_hCreateFor3DOS;
    GMT_p_fn_vVirtualCopy = GMT_fn_vCopyFor3DOS;
    GMT_p_fn_vVirtualDestroy = GMT_fn_vDestroyFor3DOS;
    GMT_fn_vInitGameMaterialErrorAndMemory();
}

struct GMT_tdstGameMaterial_* GMT_fn_hCreateFor3DOS(void)
{
    struct GMT_tdstGameMaterial_* hGameMat;

    hGameMat = (struct GMT_tdstGameMaterial_*)HMU_fn_p_vMalloc(sizeof(struct GMT_tdstGameMaterial_), 0);
    if (hGameMat != NULL) {
        hGameMat->hSoundMaterial = -1;
        hGameMat->hCollideMaterial = GMT_C_InvalidCollideMaterial;
        return hGameMat;
    }
    return NULL;
}

void GMT_fn_vCopyFor3DOS(struct GMT_tdstGameMaterial_* hDst, struct GMT_tdstGameMaterial_* hSrc)
{
    hDst->hSoundMaterial = hSrc->hSoundMaterial;
    hDst->hCollideMaterial = hSrc->hCollideMaterial;
}

void GMT_fn_vDestroyFor3DOS(struct GMT_tdstGameMaterial_* hGameMat)
{
    HMU_fn_vFree((void**)&hGameMat, 0);
}

void GMT_fn_vInitGameMaterialErrorAndMemory(void)
{
    if (g_ucGmtModuleId == 255)
        g_ucGmtModuleId = Erm_fn_ucInitErrMsg();
}

int GMT_fn_b_ulIsValid(struct GMT_tdstGameMaterial_* hGameMat)
{
    return hGameMat != (struct GMT_tdstGameMaterial_*)0xCDCDCDCD && hGameMat != NULL;
}

int GMT_fn_hGetSoundMaterial(struct GMT_tdstGameMaterial_* hGameMat)
{
    return hGameMat->hSoundMaterial;
}

struct GMT_tdstCollideMaterial_* GMT_fn_hGetCollideMaterial(struct GMT_tdstGameMaterial_* hGameMat)
{
    return hGameMat->hCollideMaterial;
}

unsigned char GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, short wType)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial;

    hCollideMaterial = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollideMaterial == GMT_C_InvalidCollideMaterial)
        return 0;
    return GMT_fn_xTestCollideMaterialTypeOfIdentifier(hCollideMaterial, wType);
}

unsigned char GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, unsigned short xMask)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial;

    if (xMask == 0)
        return 1;
    hCollideMaterial = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollideMaterial == NULL || hCollideMaterial == GMT_C_InvalidCollideMaterial)
        return 0;
    return GMT_fn_xMultipleTestCollideIdentifier(hCollideMaterial, xMask);
}

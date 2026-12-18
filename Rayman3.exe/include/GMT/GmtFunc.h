#ifndef __GMT_GMTFUNC_H__
#define __GMT_GMTFUNC_H__

#include "MTH/MTH3d.h"
#include "acp_base.h"

struct MTH3D_tdstVector_;

struct GMT_tdstCollideMaterial_ {
    short wTypeOfZone;
    unsigned short xIdentifier;
    struct MTH3D_tdstVector_ stDirection;
    float xCoeff;
    unsigned short wTypeForAi;
};

struct GMT_tdstGameMaterial_ {
    int hSoundMaterial;
    struct GMT_tdstCollideMaterial_* hCollideMaterial;
};

#define GMT_C_InvalidCollideMaterial ((struct GMT_tdstCollideMaterial_*)-1)

extern unsigned char g_ucGmtModuleId;

int GMT_fn_b_ulIsValid(struct GMT_tdstGameMaterial_* hGameMat);
unsigned short GMT_fn_hGetCollideMaterialIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial);
struct MTH3D_tdstVector_* GMT_fn_p_stGetCollideMaterialDirectionHandle(struct GMT_tdstCollideMaterial_* hCollideMaterial);
void GMT_fn_vInitFor3DOS(void);
void GMT_fn_vInitGameMaterialErrorAndMemory(void);
void GMT_fn_vResetEntireMask(unsigned short* p_xMask);
unsigned short GMT_fn_wGetCollideMaterialTypeForAi(struct GMT_tdstCollideMaterial_* hCollideMaterial);
float GMT_fn_xGetCollideMaterialCoeff(struct GMT_tdstCollideMaterial_* hCollideMaterial);
ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial, unsigned short xMask);
ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, unsigned short xMask);
ACP_tdxBool GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, short wType);
ACP_tdxBool GMT_fn_xTestCollideMaterialTypeOfIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial, short wType);

#endif

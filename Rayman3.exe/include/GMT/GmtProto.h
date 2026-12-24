#ifndef __GMT_GMTPROTO_H__
#define __GMT_GMTPROTO_H__

#include "MTH/MTH3d.h"
#include "acp_base.h"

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

int GMT_fn_b_ulIsValid(struct GMT_tdstGameMaterial_* hGameMat);
void GMT_fn_vInitFor3DOS(void);
void GMT_fn_vInitGameMaterialErrorAndMemory(void);
void GMT_fn_vResetEntireMask(unsigned short* p_xMask);
ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial, unsigned short xMask);
ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, unsigned short xMask);
ACP_tdxBool GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, short wType);
ACP_tdxBool GMT_fn_xTestCollideMaterialTypeOfIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial, short wType);

#define GMT_C_ulInvalidHandle (struct GMT_tdstGameMaterial_*)(0xcdcdcdcd)

#endif

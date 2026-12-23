#ifndef __GMT_GMTFUNCT_H__
#define __GMT_GMTFUNCT_H__

struct GMT_tdstCollideMaterial_;
struct GMT_tdstGameMaterial_;

struct GMT_tdstCollideMaterial_* GMT_fn_hGetCollideMaterial(struct GMT_tdstGameMaterial_* hGameMat);
unsigned short GMT_fn_hGetCollideMaterialIdentifier(struct GMT_tdstCollideMaterial_* hCollideMaterial);
int GMT_fn_hGetSoundMaterial(struct GMT_tdstGameMaterial_* hGameMat);

#endif

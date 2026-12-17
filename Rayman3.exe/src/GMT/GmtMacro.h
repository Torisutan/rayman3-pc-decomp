#ifndef __GMT_GMTMACRO_H__
#define __GMT_GMTMACRO_H__

struct GMT_tdstCollideMaterial_;
struct GMT_tdstGameMaterial_;

struct GMT_tdstCollideMaterial_* GMT_fn_hGetCollideMaterial(struct GMT_tdstGameMaterial_* hGameMat);
int GMT_fn_hGetSoundMaterial(struct GMT_tdstGameMaterial_* hGameMat);

#endif

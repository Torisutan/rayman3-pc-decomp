#ifndef __GAM_GAMEMENU2D_PS2MENU2D_H__
#define __GAM_GAMEMENU2D_PS2MENU2D_H__

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;

extern struct GLI_tdstMaterial_* g_hFixMaterialForArcadeAndFilms;
extern struct GLI_tdstMaterial_* g_hFixMaterialForSelectedFilms;
extern char g_BackgroundPalette[1024];
extern unsigned int gs_ulTextureCacheFrameNumber;

void GLI_vProcessRegisteredTextures(void);
void CheckMenu2DTextures(void);
void ClearScreenAndWait2Frames(void);
void FreeMenu2DTextures(void);
int GLI_iGetOneMenuTextureNames(void);
int GLI_iLoadMenuTexture(struct GLI_tdstTexture_** pp_stTexture, char* TxrName, int TextureSpace, int MaxSize);
void GLI_vReloadMenuTextureData(struct GLI_tdstMaterial_* pMaterial, void* pWhereToLoad, int TextureName, unsigned int MaxSize);
void InitPS2Menu2DTextures(void);
void M2D_StartBGLoading(void);
void M2D_StartFixLoading(void);
void M2D_StartTitlesLoading(void);
void M2D_iLoadMenuTexture(struct GLI_tdstTexture_** pp_stTexture, char* TxrName);
void* PS2GL_fn_pvEndOfDMABuffer(int BufferNb);
int PS2M2D_vCheckMaterialInCache(struct GLI_tdstMaterial_* pMaterial);
void PS2M2D_vReinitMenuTextures(void);

#endif

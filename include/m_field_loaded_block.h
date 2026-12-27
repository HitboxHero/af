#ifndef M_FIELD_LOADED_BLOCK_H
#define M_FIELD_LOADED_BLOCK_H

#include "ultra64.h"

/* Loaded field block descriptor shared by the loader and draw actor. */
typedef struct FieldLoadedBlock {
    s32 blockX;
    s32 blockZ;
    void* loadedData;
} FieldLoadedBlock;

FieldLoadedBlock* func_80088CBC_jp(void);
f32 func_80089114_jp(s32 bx, s32 bz);

#endif

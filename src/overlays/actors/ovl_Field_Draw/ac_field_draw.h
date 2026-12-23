#ifndef AC_FIELD_DRAW_H
#define AC_FIELD_DRAW_H

#include "ultra64.h"
#include "m_actor.h"
#include "color.h"
#include "unk.h"

struct Game_Play;
struct Field_Draw;

typedef void (*Field_DrawActionFunc)(struct Field_Draw*, struct Game_Play*);

typedef struct FieldDrawBlock {
    xyz_t pos;
    s32 blockX, blockZ;
    void* loadedData;
} FieldDrawBlock;
typedef struct Field_Draw {
    /* 0x000 */ Actor actor;
    /* 0x174 */ FieldDrawBlock blocks[4];
    /* 0x1D4 */ s32 scrollY, scrollY2;
    /* 0x1DC */ Color_RGBA8 envColor;
    u8 unk_1E0[4];
} Field_Draw; // size = 0x1E4

#endif

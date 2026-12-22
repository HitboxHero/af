#ifndef AC_SHOP_INDOOR_H
#define AC_SHOP_INDOOR_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "m_clip.h"

struct Game_Play;
struct Shop_Indoor;

typedef void (*Shop_IndoorActionFunc)(struct Shop_Indoor*, struct Game_Play*);

typedef struct Shop_Indoor {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s16 floor_idx, wall_idx, floor_data_idx, wall_data_idx;
    void* indoor_data;
    void* floor_data[2];
    void* wall_data[2];
    s16 shop_idx;
    u8 unk_192[2];
    Clip_unk_070 clip;
    s32 fukubiki_active;
} Shop_Indoor; // size = 0x1AC

#endif

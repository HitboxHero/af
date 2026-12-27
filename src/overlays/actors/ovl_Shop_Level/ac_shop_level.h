#ifndef AC_SHOP_LEVEL_H
#define AC_SHOP_LEVEL_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Shop_Level;

typedef void (*Shop_LevelActionFunc)(struct Shop_Level*, struct Game_Play*);

typedef struct Shop_Level {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 bx;
    s32 bz;
} Shop_Level; // size = 0x17C

#endif

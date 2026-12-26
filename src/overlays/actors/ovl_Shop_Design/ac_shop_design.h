#ifndef AC_SHOP_DESIGN_H
#define AC_SHOP_DESIGN_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "m_shop_design_clip.h"

struct Game_Play;
struct Shop_Design;

typedef void (*Shop_DesignActionFunc)(struct Shop_Design*, struct Game_Play*);

typedef struct Shop_Design {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u16* goods_list;
    /* 0x178 */ s32 goods_list_count;
    /* 0x17C */ s32 goods_list_max;
    /* 0x180 */ ShopDesignClip clip;
} Shop_Design; // size = 0x18C

#endif

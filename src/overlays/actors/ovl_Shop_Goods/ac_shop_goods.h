#ifndef AC_SHOP_GOODS_H
#define AC_SHOP_GOODS_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_clip.h"
#include "unk.h"

struct Game_Play;
struct Shop_Goods;

typedef void (*Shop_GoodsActionFunc)(struct Shop_Goods*, struct Game_Play*);

typedef struct ShopGoodsDrop {
    /* 0x00 */ u16 item;
    /* 0x02 */ s16 layer;
    /* 0x04 */ xyz_t targetPos;
    /* 0x10 */ xyz_t currentPos;
    /* 0x1C */ f32 scale;
    /* 0x20 */ u16 counter;
    /* 0x22 */ u8 unk22[0x1A];
} ShopGoodsDrop; // size = 0x3C

typedef struct Shop_Goods {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk174[0x18];
    /* 0x18C */ ShopGoodsDrop drops[3];
} Shop_Goods; // size = 0x240

#endif

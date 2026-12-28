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
    /* 0x22 */ u8 unk22[2];
    /* 0x24 */ s16 angleY;
    /* 0x26 */ u8 unk26[2];
    /* 0x28 */ f32 speedXZ;
    /* 0x2C */ f32 velocityY;
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ f32 accelerationY;
    /* 0x38 */ s16 bounceCount;
    /* 0x3A */ u16 flags;
} ShopGoodsDrop; // size = 0x3C

typedef struct Shop_Goods {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 pictureCount;
    /* 0x178 */ s32 bx;
    /* 0x17C */ s32 bz;
    /* 0x180 */ f32 blockX;
    /* 0x184 */ f32 blockZ;
    /* 0x188 */ s16 mode;
    /* 0x18A */ u8 unk18A[2];
    /* 0x18C */ ShopGoodsDrop drops[3];
} Shop_Goods; // size = 0x240

typedef struct ShopGoodsClip {
    void (*draw)(struct Game_Play*, u16, xyz_t*, f32);
    s32 (*playerDropEntry)(struct Game_Play*, u16, s32, s32, s32);
} ShopGoodsClip;

#endif

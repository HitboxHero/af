#ifndef M_SHOP_DESIGN_CLIP_H
#define M_SHOP_DESIGN_CLIP_H

#include "ultra64.h"

struct Shop_Design;

typedef struct ShopDesignClip {
    struct Shop_Design* designActor;
    u16 (*unitNum2ItemNo)(s32 x, s32 z);
    s32 (*reportGoodsSale)(s32 x, s32 z);
} ShopDesignClip;

/* Native Clip + 0x54, within the still opaque 0x44 region. */
#define SHOP_DESIGN_CLIP ( *(ShopDesignClip**)&common_data.clip.unk_044[0x10] )

#endif

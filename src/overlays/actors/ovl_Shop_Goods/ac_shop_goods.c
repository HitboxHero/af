#include "ac_shop_goods.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Goods_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Goods_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Goods_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Goods_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"
#include "m_malloc.h"
#include "m_std_dma.h"
#include "m_player_lib.h"
#include "m_rcp.h"

typedef struct ShopGoodsPicture {
    u16 start, end;
    u8 unk04[0x10];
} ShopGoodsPicture;
extern ShopGoodsPicture D_809639D0_jp[];
extern void func_8008AA98_jp(u16, xyz_t);
extern void func_809630C8_jp(Game_Play*, u16, xyz_t*, xyz_t*);
extern void func_80962E08_jp(Actor*);
extern void func_80963760_jp(Actor*, Game_Play*);

void func_80962D58_jp(Actor* thisx);
void func_80963320_jp(Game_Play* play, u16 item, xyz_t* pos, f32 scale);
void func_80963358_jp(Actor* thisx, Game_Play* play);
s32 func_809633E4_jp(void);
void Shop_Goods_Actor_dt(Actor* thisx, Game_Play* play);
void Shop_Goods_Actor_move(Actor* thisx, Game_Play* play);
void Shop_Goods_Actor_draw(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Shop_Goods_Profile = {
    /* */ ACTOR_SHOP_GOODS,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_30,
    /* */ sizeof(Shop_Goods),
    /* */ Shop_Goods_Actor_ct,
    /* */ Shop_Goods_Actor_dt,
    /* */ Shop_Goods_Actor_move,
    /* */ Shop_Goods_Actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_80962A20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_80962C10_jp.s")

// Restore pending dropped items to the original foreground layer on teardown.
void func_80962D58_jp(Actor* thisx) {
    Shop_Goods* shop = (Shop_Goods*)thisx;
    ShopGoodsDrop* drop = shop->drops;
    s32 i;
    for (i = 0; i < 3; i++, drop++) {
        if (drop->counter != 0) {
            if (drop->layer == 0) mFI_SetFG_common(drop->item, drop->targetPos, FALSE);
            else func_8008AA98_jp(drop->item, drop->targetPos);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_80962E08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_809630C8_jp.s")

// Expand a uniform display scale into three axes.
void func_80963320_jp(Game_Play* play, u16 item, xyz_t* pos, f32 scale) {
    xyz_t xyzScale;
    xyzScale.x = scale;
    xyzScale.y = scale;
    xyzScale.z = scale;
    func_809630C8_jp(play, item, pos, &xyzScale);
}

// Draw all active dropped shop goods.
void func_80963358_jp(Actor* thisx, Game_Play* play) {
    Shop_Goods* shop = (Shop_Goods*)thisx;
    ShopGoodsDrop* drop = shop->drops;
    s32 i;
    for (i = 0; i < 3; i++, drop++) {
        if (drop->counter != 0) func_80963320_jp(play, drop->item, &drop->currentPos, drop->scale * 0.01f);
    }
}

// Count picture table records until the zero range terminator.
s32 func_809633E4_jp(void) {
    ShopGoodsPicture* pic;
    s32 count = 0;
    for (pic = D_809639D0_jp; pic->start != 0 || pic->end != 0; pic++) count++;
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/Shop_Goods_Actor_ct.s")

void Shop_Goods_Actor_dt(Actor* thisx, Game_Play* play) {
    func_80962D58_jp(thisx);
    if (common_data.clip.shopGoodsClip != NULL) zelda_free(common_data.clip.shopGoodsClip);
}

void Shop_Goods_Actor_move(Actor* thisx, Game_Play* play) {
    func_80962E08_jp(thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_809635A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_80963760_jp.s")

void Shop_Goods_Actor_draw(Actor* thisx, Game_Play* play) {
    _texture_z_light_fog_prim(play->state.gfxCtx);
    func_80963760_jp(thisx, play);
    func_80963358_jp(thisx, play);
}
